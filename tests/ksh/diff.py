# diff.py old new [n]: random ASCII typing must leave the same screen, colours included, in both
import random, sys
from term import run
old, new, n = sys.argv[1], sys.argv[2], int(sys.argv[3])
random.seed(7)
words = ['ls', ' ', '/tmp', ' -l', ' #c', " 'q'", 'nope', ' x', ';', '|', 'echo', ' ~/', 'for', ' i', ' in']
keys = ['\177', '\033[D', '\033[C', '\027']
cmd = ['h', 'l', 'x', '0', '$', 'w', 'b', 'X']
fails = 0
for i in range(n):
	ks, ins = [], True
	for _ in range(random.randint(3, 20)):
		if ins:
			k = random.choice(words * 2 + keys + ['\033'])
			ins = k != '\033'
		else:
			k = random.choice(cmd + ['i', 'a', 'A'])
			ins = k in 'iaA'
		ks.append(k)
	cols = random.choice([20, 40])
	a, b = run(old, ks, cols), run(new, ks, cols)
	ra, rb = (a.attrs(), a.col()), (b.attrs(), b.col())
	if ra != rb:
		fails += 1
		print('FAIL', cols, ks)
		print('   old', a.row(), a.col(), [x for x in ra[0] if x[1]])
		print('   new', b.row(), b.col(), [x for x in rb[0] if x[1]])
print('%d of %d differ' % (fails, n))
