# fuzz.py ksh [n]: random edits; the screen must match a full redraw (Ctrl+L) and the line ksh holds
import os, pty, random, select, sys, time, fcntl, struct, termios
from term import Screen, width
HERE = os.path.dirname(os.path.abspath(__file__)) + "/"

ksh, n = sys.argv[1], int(sys.argv[2]) if len(sys.argv) > 2 else 40
H = HERE + 'fhist'
ESC = '\033'
ins = ['a', 'b', 'x', 'z', 'é', '😀', '👍', '☺\ufe0f', '😶\u200d🌫\ufe0f', 'e\u0301', 'ab', '😀😀😀']
edit = ['\177', '\033[D', '\033[C', '\027', '\033[P']
cmd = ['h', 'l', 'x', '0', '$', 'w', 'b', 'X', 'e']
random.seed(int(os.environ.get('SEED', 1)))

def vis(s):
	# what st shows: no zero-width characters
	return ''.join(c for c in s if width(ord(c)))

def unvis(s):
	# the history file's vis(3) encoding
	out, i = bytearray(), 0
	while i < len(s):
		if s[i] != '\\':
			out.append(ord(s[i])); i += 1
		elif s[i + 1] == 'M':
			c = s[i + 3]
			out.append(0x80 | (ord(c) if s[i + 2] == '-' else 0x7f if c == '?' else ord(c) & 0x1f)); i += 4
		elif s[i + 1] == '^':
			c = s[i + 2]
			out.append(0x7f if c == '?' else ord(c) & 0x1f); i += 3
		elif s[i + 1] in '01234567':
			out.append(int(s[i + 1:i + 4], 8)); i += 4
		else:
			out.append(ord(s[i + 1])); i += 2
	return out.decode('utf-8', 'replace')

def session(keys, cols):
	try: os.unlink(H)
	except FileNotFoundError: pass
	env = {'PATH': '/nonexistent', 'HOME': '/nonexistent', 'PS1': '$ ', 'ENV': '/dev/null', 'HISTFILE': H}
	pid, fd = pty.fork()
	if pid == 0:
		os.execve(ksh, [ksh, '-o', 'vi', '-i'], env)
	fcntl.ioctl(fd, termios.TIOCSWINSZ, struct.pack('HHHH', 10, cols, 0, 0))
	scr = Screen(cols)
	def drain(t):
		end = time.time() + t
		while True:
			r, _, _ = select.select([fd], [], [], max(0, end - time.time()))
			if not r: return
			try: d = os.read(fd, 4096)
			except OSError: return
			if not d: return
			scr.feed(d)
	def send(k, t=0.03):
		os.write(fd, k.encode()); drain(t)
	drain(0.2)
	for k in keys:
		send(k)
	a = (scr.row(), scr.col())
	send('\014', 0.1)
	b = (scr.row(), scr.col())
	send(ESC); send('\r', 0.2)
	os.kill(pid, 9); os.waitpid(pid, 0); os.close(fd)
	try: line = unvis(open(H).read().rstrip('\n').split('\n')[-1])
	except FileNotFoundError: line = ''
	return a, b, line

fails = 0
for i in range(n):
	cols = random.choice([16, 20, 40])
	keys, insert = [], True
	for _ in range(random.randint(3, 25)):
		if insert:
			k = random.choice(ins * 3 + edit + [ESC])
			insert = k != ESC
		else:
			k = random.choice(cmd + ['i', 'a', 'A', 'I'])
			insert = k in 'iaAI'
		keys.append(k)
	a, b, line = session(keys, cols)
	bad = []
	if a != b:
		bad.append('screen %r col %d, but a redraw shows %r col %d' % (a[0], a[1], b[0], b[1]))
	winwidth = cols - 2 - 3
	shown = a[0][2:]
	if sum(width(ord(c)) for c in vis(line)) < winwidth:
		if a[0] != ('$ ' + vis(line)).rstrip():
			bad.append('screen %r, but the line is %r' % (a[0], line))
	elif shown.rstrip(' <>+').strip() not in vis(line):
		bad.append('screen %r is no part of the line %r' % (a[0], line))
	if bad:
		fails += 1
		print('FAIL', cols, keys)
		for m in bad: print('    ', m)
print('%d of %d failed' % (fails, n))
sys.exit(fails != 0)
