# crash.py /bin/ksh: types each key list and reports how ksh ended
import os, pty, select, sys, time, fcntl, struct, termios
def run(ksh, keys):
	env = {'PATH': '/nonexistent', 'HOME': '/nonexistent', 'PS1': '$ ', 'ENV': '/dev/null'}
	pid, fd = pty.fork()
	if pid == 0:
		os.execve(ksh, [ksh, '-o', 'vi', '-i'], env)
	fcntl.ioctl(fd, termios.TIOCSWINSZ, struct.pack('HHHH', 10, 40, 0, 0))
	def drain(t):
		end = time.time() + t
		while select.select([fd], [], [], max(0, end - time.time()))[0]:
			try: os.read(fd, 4096)
			except OSError: return
	drain(0.2)
	for k in keys:
		os.write(fd, k.encode()); drain(0.1)
	p, st = os.waitpid(pid, os.WNOHANG)
	os.close(fd)
	if p:
		return 'exited %s' % (os.WEXITSTATUS(st) if os.WIFEXITED(st) else 'by signal %d' % os.WTERMSIG(st))
	os.kill(pid, 9); os.waitpid(pid, 0)
	return 'alive'
if __name__ == '__main__':
	for keys in (['ab', '\x1b', 'X', 'a'], ['☺\ufe0f', '\x1b', 'X', 'a'], ['😶\u200d🌫\ufe0f', '\x1b', 'X'], ['😶\u200d🌫\ufe0f', '\x1b', 'X', 'a'], ['é', '\x1b', 'X', 'a'], ['xé', '\x1b', 'X', 'a'], ['ab', '\x1b', 'h', 'X', 'a'], ['ab', '\x1b', 'a']):
		print(keys, run(sys.argv[1], keys))
