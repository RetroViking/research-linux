# Runs a ksh in a pty, types keys into it, and replays its output through a model of
# st's screen (st's UTF-8 decoding, the C library's wcwidth, wide and zero-width characters).
import ctypes, os, pty, select, time

libc = ctypes.CDLL("libc.so")

def width(cp):
	w = libc.wcwidth(cp)
	return 1 if w < 0 else w

class Screen:
	def __init__(s, cols, rows=10):
		s.cols, s.rows = cols, rows
		s.cell = [[' '] * cols for _ in range(rows)]	# None: a wide character's right half
		s.attr = [[''] * cols for _ in range(rows)]
		s.sgr = ''
		s.x = s.y = 0
		s.wrapnext = False
		s.pend = b''
		s.esc = None

	def setchar(s, u, x, y):
		l = s.cell[y]
		if x + 1 < s.cols and l[x + 1] is None:
			l[x + 1] = ' '
		if l[x] is None and x > 0:
			l[x - 1] = ' '
		l[x] = u
		s.attr[y][x] = s.sgr

	def putchar(s, cp):
		w = width(cp)
		if s.wrapnext:
			s.newline(); s.x = 0
		if s.x + w > s.cols:
			s.newline(); s.x = 0
		s.setchar(chr(cp), s.x, s.y)
		if w == 2 and s.x + 1 < s.cols:
			l = s.cell[s.y]
			if s.x + 2 < s.cols and l[s.x + 2] is None:
				l[s.x + 2] = ' '
			l[s.x + 1] = None
		if s.x + w < s.cols:
			s.x += w
		else:
			s.wrapnext = w > 0

	def newline(s):
		s.wrapnext = False
		if s.y + 1 < s.rows:
			s.y += 1
		else:
			s.cell = s.cell[1:] + [[' '] * s.cols]

	def control(s, c):
		s.wrapnext = False
		if c == 8: s.x = max(0, s.x - 1)
		elif c == 13: s.x = 0
		elif c == 10: s.newline()
		elif c == 27: s.esc = ''

	def csi(s, seq):
		f, p = seq[-1], seq[1:-1]
		if f == 'm': s.sgr = '' if p in ('', '0') else p
		if f == 'H': s.x = s.y = 0
		elif f == 'J':
			# from the cursor to the end, or all of it (2)
			for y in range(0 if p == '2' else s.y, s.rows):
				x0 = s.x if p != '2' and y == s.y else 0
				s.cell[y][x0:] = [' '] * (s.cols - x0)
				s.attr[y][x0:] = [''] * (s.cols - x0)
		elif f == 'K': s.cell[s.y][s.x:] = [' '] * (s.cols - s.x)

	def feed(s, data):
		b = s.pend + data
		i = 0
		while i < len(b):
			c = b[i]
			if s.esc is not None:
				s.esc += chr(c); i += 1
				if s.esc[0] != '[' or (len(s.esc) > 1 and 0x40 <= c <= 0x7e):
					if s.esc[0] == '[': s.csi(s.esc)
					s.esc = None
				continue
			if c < 0x20 or c == 0x7f:
				s.control(c); i += 1; continue
			# st's utf8decode
			if c < 0x80: n = 1
			elif 0xc0 <= c < 0xe0: n = 2
			elif 0xe0 <= c < 0xf0: n = 3
			elif 0xf0 <= c < 0xf8: n = 4
			else:
				s.putchar(0xfffd); i += 1; continue
			j = 1
			while j < n and i + j < len(b) and b[i + j] & 0xc0 == 0x80:
				j += 1
			if j < n and i + j == len(b):
				break	# incomplete: wait for more
			if j < n:
				s.putchar(0xfffd); i += j; continue
			s.putchar(ord(b[i:i + n].decode('utf-8', 'replace')[0]) if n > 1 else c)
			i += n
		s.pend = b[i:]

	def row(s, y=None):
		return ''.join(c for c in s.cell[s.y if y is None else y] if c is not None and width(ord(c))).rstrip()

	def attrs(s):
		l, a = s.cell[s.y], s.attr[s.y]
		return [(l[x], a[x]) for x in range(s.cols) if l[x] is not None and width(ord(l[x]))]

	def col(s):
		# the cursor's column, as st draws it: on a wide character's left half
		x = s.x
		if x > 0 and s.cell[s.y][x] is None:
			x -= 1
		return x

def run(ksh, keys, cols=40, hist=None):
	env = {'PATH': '/bin', 'HOME': '/nonexistent', 'PS1': '$ ', 'COLUMNS': str(cols),
	    'ENV': '/dev/null', 'TERM': 'st-256color'}
	if hist:
		env['HISTFILE'] = hist
	pid, fd = pty.fork()
	if pid == 0:
		os.execve(ksh, [ksh, '-o', 'vi', '-i'], env)
	import fcntl, struct, termios
	fcntl.ioctl(fd, termios.TIOCSWINSZ, struct.pack('HHHH', 10, cols, 0, 0))
	scr = Screen(cols)
	def drain(t):
		end = time.time() + t
		while True:
			r, _, _ = select.select([fd], [], [], max(0, end - time.time()))
			if not r:
				return
			try:
				d = os.read(fd, 4096)
			except OSError:
				return
			if not d:
				return
			scr.feed(d)
	drain(0.3)
	for k in keys:
		os.write(fd, k if isinstance(k, bytes) else k.encode())
		drain(0.08)
	os.kill(pid, 9)
	os.waitpid(pid, 0)
	os.close(fd)
	return scr
