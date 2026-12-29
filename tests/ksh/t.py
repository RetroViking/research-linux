# t.py ksh: each test types keys and checks the screen's line and cursor column
import os, sys
from term import run, width
HERE = os.path.dirname(os.path.abspath(__file__)) + "/"

ksh = sys.argv[1]
ESC, BS = '\033', '\177'
E1, E2 = '😀', '👍'
VS = '☺\ufe0f'			# a narrow character and a variation selector
ZWJ = '😶\u200d🌫\ufe0f'	# st draws it as 😶 then 🌫
fail = 0

def t(name, keys, line, col, cols=40, hist=None):
	global fail
	line = ''.join(c for c in line if width(ord(c)))
	s = run(ksh, keys, cols, hist)
	got = (s.row(), s.col())
	ok = got[0] == ('$ ' + line).rstrip() and got[1] == 2 + col
	if not ok:
		fail += 1
	print('ok  ' if ok else 'FAIL', name, repr(got[0]), got[1], '' if ok else '(want %r %d)' % (('$ ' + line).rstrip(), 2 + col))

t('two emoji, backspace once', [E1, E2, BS], E1, 2)
t('two emoji, backspace twice', [E1, E2, BS, BS], '', 0)
t('emoji pasted whole', [E1 + E2, BS, BS], '', 0)
t('a emoji b', ['a', E1, 'b'], 'a' + E1 + 'b', 4)
t('command mode on an emoji', ['a', E1, 'b', ESC, 'h'], 'a' + E1 + 'b', 1)
t('x deletes an emoji', ['a', E1, 'b', ESC, 'h', 'x'], 'ab', 1)
t('insert before an emoji', [E1, ESC, '0', 'i', 'z'], 'z' + E1, 1)
t('variation selector', [VS, 'a'], VS + 'a', 2)
t('variation selector, backspace', [VS, 'a', BS, BS, BS], '', 0)
t('zwj sequence', [ZWJ, 'a'], ZWJ + 'a', 4)
t('zwj sequence, backspace', [ZWJ, 'a', BS, BS, BS, BS, BS], '', 0)
t('emoji since 2019', ['🫠', '🥲', 'a'], '🫠🥲a', 5)
t('emoji since 2019, x', ['a', '🫠', 'b', ESC, 'h', 'x'], 'ab', 1)
t('flag of England', ['🏴\U000e0067\U000e0062\U000e0065\U000e006e\U000e0067\U000e007f', 'a'], '🏴a', 3)
t('accents', ['é', 'x', ESC, '0', 'x'], 'x', 0)
t('ascii', ['echo hi', ESC, 'b', 'x'], 'echo i', 5)
open(HERE + 'hist', 'w').write(': \xe9x\n')
t('history recall, accents (upstream)', [': abx', ESC, 'k'], ': \xe9x', 0, hist=HERE + 'hist')
open(HERE + 'hist', 'w').write(': ' + E1 + 'x\n')
t('history recall, emoji', [': abcx', ESC, 'k'], ': ' + E1 + 'x', 0, hist=HERE + 'hist')
t('arrow left in insert mode', [E1 + E2 + 'a', '\033[D', '\033[D', 'z'], E1 + 'z' + E2 + 'a', 3)
t('arrow keys over emoji', ['a' + E1 + 'b', ESC, '0', '\033[C', '\033[C', 'x'], 'a' + E1, 1)
t('delete key', ['a' + E1 + 'b', '\033[D', '\033[D', '\033[P'], 'ab', 1)
t('replace char', ['abc', ESC, 'h', 'r', 'z'], 'azc', 1)
t('ctrl-u', ['abc' + E1, '\025'], '', 0)
t('ctrl-w', ['ab cd' + E1, '\027'], 'ab ', 3)
sys.exit(fail != 0)
