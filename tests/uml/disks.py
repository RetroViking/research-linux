# a copy of this system, as disk images without root, for ask and ../vm
import os, shutil, subprocess

here = os.path.dirname(os.path.abspath(__file__)) + '/'
user = os.environ['USER']
# of the password ask
hash = '$6$ask$XI.rpFit5MeUsGNYfjvNAbFzBzIx0GYmJItVPl1c56wfitgYKeB8AWJyL09ifHoun3Ej8dmgTFHm4Uwjf4uVP0'

# in a namespace where you are root, so your copies are root's in the image
def root():
	ids = os.getuid(), os.getgid()
	os.unshare(os.CLONE_NEWUSER)
	for f, s in ('setgroups', 'deny'), ('uid_map', '0 %d 1' % ids[0]), \
			('gid_map', '0 %d 1' % ids[1]):
		with open('/proc/self/' + f, 'w') as m:
			m.write(s)

# not lazy, or ubd fills the console with what it cannot do later
def mkfs(image, size, *a, **how):
	subprocess.check_call([here + 'mke2fs', '-qtext4', *a,
		'-E', 'lazy_itable_init=0,lazy_journal_init=0',
		image, size], **how)

def write(f, s, mode='w'):
	with open(f, mode) as f:
		f.write(s)

# d/root, by fill and then by each directory of new, '' for our own
def tree(d, new, fill):
	r = d + 'root/'
	for p in 'bin', 'lib', 'usr/lib', 'usr/man', 'usr/spool/mail', \
			'usr/' + user, 'boot', 'dev', 'mnt', 'proc', 'sys', \
			'tmp':
		os.makedirs(r + p)
	os.chmod(r + 'tmp', 0o1777)
	os.symlink('../bin', r + 'usr/bin')
	fill(r)
	for n in new:
		# what is each computer's own comes from /etc alone
		skip = ['shadow', 'btkeys', 'wpa_supplicant.conf']
		dirs = ['etc']
		if n:
			skip += ['passwd', 'group', 'fstab']
			dirs = ['bin', 'etc', 'lib', 'usr/lib']
		# tar, as copytree stops at a link that is there already
		for p in dirs:
			if os.path.isdir(n + '/' + p):
				os.makedirs(r + p, exist_ok=True)
				subprocess.check_call(['sh', '-c',
					'tar -cf - %s -C "$1" . | '
					'tar -xpf - -C "$2"' %
					' '.join('--exclude ' + s
						for s in skip),
					'sh', n + '/' + p, r + p])
	# a script or a setting of ours is a link to its source
	for p, _, fs in [*os.walk(r + 'bin'), *os.walk(r + 'etc'),
			*os.walk(r + 'usr/lib')]:
		for f in fs:
			t = os.path.join(p, f)
			t = os.path.islink(t) and os.readlink(t)
			if t and t.startswith('/usr/src/'):
				os.makedirs(r + os.path.dirname(t),
					exist_ok=True)
				shutil.copy2(os.environ.get('R', '') + t, r + t)
	write(r + 'etc/shadow',
		'root:%s:::::::\n%s:%s:::::::\n' % (hash, user, hash))
	os.chmod(r + 'etc/shadow', 0o600)
	write(r + 'etc/wpa_supplicant.conf',
		'ctrl_interface=DIR=/tmp/wpa_supplicant GROUP=wheel\n')
	# 2047 pages after the first; x, as mke2fs makes a hole of zeros
	write(r + 'swapfile', b'x' * 1024 + b'\1\0\0\0\xff\7' + bytes(6) +
		b'x' * 3050 + b'SWAPSPACE2' + b'x' * (2047 << 12), 'wb')
	# all is root's in the image, and the home with it
	write(r + 'etc/rc', 'chown -R %s:wheel /usr/%s\n' % (user, user), 'a')

# d/a.img the root, then fstab's disks, empty: dev + a, dev + b ... in the copy
# answers with their names, and with those that are ext4
def images(d, dev, size):
	disks, ext4 = ['a.img'], ['a.img']
	tab = open(d + 'root/etc/fstab').read()
	# all at once, as /dev/sda2 can become /dev/sdc
	for l in tab.split('\n'):
		if l.startswith('/dev/') and l.split()[1] != '/':
			old, _, fs = l.split()[:3]
			c = chr(ord('a') + len(disks))
			tab = tab.replace(old, '\0' + c)
			disks.append(c + '.img')
			if fs == 'ext4':
				ext4.append(c + '.img')
				mkfs(d + c + '.img', '40M')
			else:
				write(d + c + '.img', b'\0' * (40 << 20), 'wb')
				subprocess.check_output(['/etc/mkfs.fat',
					'-F32', d + c + '.img'])
	write(d + 'root/etc/fstab', tab.replace('\0', dev))
	mkfs(d + 'a.img', size, '-d', d + 'root', preexec_fn=root)
	return disks, ext4
