-- the list of files, pictures as a grid and songs as lines, and marks on them
-- a file is the one that you see, or the one in the frame of the list
local utils = require 'mp.utils'
local S, L, G = 160, 20, 8      -- a small picture, a line, the room around them
local marks, doomed, queue, busy, keys = {}, {}, {}, 0, {}
local kind, open, at, pos, first, cols, rows, W, H, out, timer
local osd = mp.create_osd_overlay('ass-events')
local raw = os.getenv('XDG_RUNTIME_DIR') .. '/mpv.' .. utils.getpid()
-- mpv wants each colour times its alpha
local small = ('scale=%d:%d:force_original_aspect_ratio=decrease,' ..
	'pad=%d:%d:-1:-1:black@0,format=gbrap,premultiply=inplace=1,' ..
	'format=bgra'):format(S, S, S, S)

local function path(i)
	return utils.join_path(mp.get_property('working-directory'),
		mp.get_property('playlist/' .. i - 1 .. '/filename'))
end

local function file()
	return path(open and at or pos)
end

local function find(list, f)
	for i, m in ipairs(list) do
		if m == f then return i end
	end
end

local function place(i)
	i = i - first
	return G + i % cols * (W + G), G + math.floor(i / cols) * (H + G)
end

-- two at a time; mpv takes a picture from a file alone, and then keeps it
local function work()
	local i, f = table.remove(queue, 1), first
	if not i then return end
	busy = busy + 1
	mp.command_native_async({name = 'subprocess', playback_only = false,
		capture_stdout = true, args = {'ffmpeg', '-nostdin',
		'-v', 'quiet', '-i', path(i), '-frames:v', '1',
		'-vf', small, '-f', 'rawvideo', '-'}}, function(_, r)
		if first == f and #r.stdout == S * S * 4 then
			local x, y = place(i)
			local o = io.open(raw, 'w')
			o:write(r.stdout)
			o:close()
			mp.commandv('overlay-add', i - f, x, y, raw, 0,
				'bgra', S, S, S * 4)
			os.remove(raw)
		end
		busy = busy - 1
		work()
	end)
end

local function clear()
	for i = 0, 63 do mp.commandv('overlay-remove', i) end
	first, queue = nil, {}
end

local function wipe()
	clear()
	osd:remove()
end

local function box(x, y, w, h, colour)
	out[#out + 1] = ('{\\an7\\pos(%d,%d)\\bord0\\shad0\\1c&H%s&\\p1}' ..
		'm 0 0 l %d 0 %d %d 0 %d'):format(x, y, colour, w, w, h, h)
end

local function text(x, y, colour, s)
	out[#out + 1] = ('{\\an1\\pos(%d,%d)\\fs20\\bord0\\q2\\1c&H%s&}%s')
		:format(x, y, colour, mp.command_native{'escape-ass', s})
end

local function draw()
	local song, w, h = kind == 'song', mp.get_osd_size()
	local count = mp.get_property_number('playlist-count')
	osd.res_x, osd.res_y, W, H = w, h, S, S
	if song then
		-- beside the cover, and over the bar: mpv.conf leaves the room
		w = w * mp.get_property_number('video-margin-ratio-left')
		h = h - h * mp.get_property_number('video-margin-ratio-bottom')
		W, H = w - 2 * G, L
	end
	cols = math.max(math.floor((w - G) / (W + G)), 1)
	-- mpv has room for 64
	rows = math.max(math.min(math.floor((h - 32) / (H + G)),
		math.floor(64 / cols)), 1)
	at = math.max(math.min(at, count), 1)
	local n = cols * rows
	local f = math.floor((at - 1) / n) * n + 1
	if song then
		f = math.max(math.min(at - math.floor(n / 2), count - n + 1), 1)
	elseif f ~= first then
		clear()
		for i = f, math.min(f + n - 1, count) do
			queue[#queue + 1] = i
		end
	end
	first, out = f, {}
	for _ = busy, 1 do work() end
	box(0, 0, w, h, '000000')
	for i = f, math.min(f + n - 1, count) do
		local x, y = place(i)
		local p = path(i)
		if i == at then
			box(x - 3, y - 3, W + 6, H + 6, 'FFFFFF')
			box(x, y, W, H, '000000')
		end
		if song then
			text(x, y + H, i == pos and '00D7FF' or 'FFFFFF',
				p:match('[^/]*$'))
		end
		if find(marks, p) then box(x, y + H, W, 5, '00D7FF') end
		if find(doomed, p) then box(x, y + H, W, 5, '2020FF') end
	end
	if not song then
		text(G, h - 6, 'FFFFFF', ('%d/%d  %s%s'):format(at, count,
			file():match('[^/]*$'),
			marks[1] and '  ' .. #marks .. ' marked' or ''))
	end
	osd.data = table.concat(out, '\n')
	osd:update()
end

-- with a song these do what they do elsewhere
local aside = {h = 1, LEFT = 1, l = 1, RIGHT = 1, MBTN_RIGHT = 1, ESC = 1}

local function close()
	open = false
	for k in pairs(keys) do mp.remove_key_binding('list-' .. k) end
end

-- shows the list, or opens what is in its frame; that of the songs stays
local function enter()
	if not open then
		open, at = true, mp.get_property_number('playlist-pos-1')
		for k, f in pairs(keys) do
			if kind ~= 'song' or not aside[k] then
				mp.add_forced_key_binding(k, 'list-' .. k, f,
					'repeatable')
			end
		end
		return draw()
	end
	if kind ~= 'song' then
		close()
		if at == pos then return wipe() end
	end
	mp.commandv('playlist-play-index', at - 1)
end
mp.add_key_binding(nil, 'list', enter)

-- by so many files, rows and pages
for k, v in pairs{
	h = {-1, 0, 0}, LEFT = {-1, 0, 0}, l = {1, 0, 0}, RIGHT = {1, 0, 0},
	k = {0, -1, 0}, UP = {0, -1, 0}, j = {0, 1, 0}, DOWN = {0, 1, 0},
	WHEEL_UP = {0, -1, 0}, WHEEL_DOWN = {0, 1, 0},
	u = {0, 0, -1}, PGUP = {0, 0, -1}, d = {0, 0, 1}, PGDWN = {0, 0, 1},
	g = {-1e9, 0, 0}, G = {1e9, 0, 0},
} do
	keys[k] = function()
		at = at + v[1] + (v[2] + v[3] * rows) * cols
		draw()
	end
end

function keys.o()
	at = pos
	draw()
end

function keys.ESC()
	at = pos
	enter()
end

local function under()
	local m = mp.get_property_native('mouse-pos')
	local c, r = math.floor(m.x / (W + G)), math.floor(m.y / (H + G))
	return c < cols and r < rows and first + r * cols + c
end

function keys.MBTN_LEFT()
	local i, old = under(), at
	if not i then return end
	at = i
	if i == old or kind == 'song' then enter() else draw() end
end

-- the grid goes once the other picture is there
mp.register_event('playback-restart', function()
	if first and not open then wipe() end
end)

local function renew()
	if open then
		first = nil
		draw()
	end
end
mp.observe_property('osd-dimensions', nil, renew)
mp.observe_property('playlist', nil, renew)

-- the frame goes along with the music, unless you have moved it
mp.observe_property('playlist-pos-1', 'number', function(_, p)
	if at == pos then at = p end
	pos = p
	if open then draw() end
end)

-- a song and a picture have looks and keys of their own, in mpv.conf and
-- input.conf, which stay until there is a file of another kind: between two
-- files there is none, and the last picture would be seen without them
mp.add_hook('on_loaded', 50, function()
	local t = mp.get_property_native('current-tracks/video')
	local k, name = nil, mp.get_property('filename'):lower()
	if not t or t.albumart then
		k = 'song'
	elseif t.image or find(mp.get_property_native('image-exts'),
			name:match('[^.]*$')) then
		-- a GIF that moves too; and a zoom is of one picture alone
		k = 'picture'
		for _, o in ipairs{'zoom', 'align-x', 'align-y'} do
			mp.set_property('file-local-options/video-' .. o, 0)
		end
	end
	if k == kind then return end
	if kind then
		if open then close() end
		mp.commandv('disable-section', kind)
		mp.commandv('apply-profile', kind, 'restore')
	end
	kind = k
	if k then
		mp.commandv('enable-section', k)
		mp.commandv('apply-profile', k)
	end
	if k == 'song' then enter() end
end)

local function flip(list, on, off)
	local f = file()
	local i = find(list, f)
	if i then table.remove(list, i) else list[#list + 1] = f end
	mp.osd_message(i and off or on)
	if open then draw() end
end

local function mark()
	flip(marks, 'marked', 'unmarked')
end
mp.add_key_binding(nil, 'mark', mark)

function keys.MBTN_RIGHT()
	at = under() or at
	mark()
end

mp.add_key_binding('DEL', 'delete_file', function()
	flip(doomed, 'deleting current file', 'undeleting current file')
end)

-- to ~~/marked go those marked, or this one
local function give(letter)
	local l = marks[1] and marks or {file()}
	mp.command_native_async({name = 'subprocess', playback_only = false,
		args = {mp.command_native{'expand-path', '~~/marked'}, letter},
		stdin_data = table.concat(l, '\n') .. '\n'}, function()
		-- what it moved or deleted leaves the list
		for i = mp.get_property_number('playlist-count'), 1, -1 do
			local m = find(l, path(i))
			if m and not utils.file_info(l[m]) then
				table.remove(l, m)
				mp.commandv('playlist-remove', i - 1)
			end
		end
		renew()
		if not open and ('lrf'):find(letter) then
			mp.commandv('playlist-play-index', 'current', 'yes')
		end
	end)
end
for k in ('wsdylrfmc'):gmatch('.') do
	mp.add_key_binding('ctrl+x-' .. k, 'marked-' .. k, function()
		give(k)
	end)
end

local function show()
	local s = 'Delete Marks:\n'
	for _, f in ipairs(doomed) do s = s .. f:match('[^/]*$') .. '; ' end
	if not doomed[1] then return timer:kill() end
	mp.osd_message(s)
	return s
end

-- each second, as other messages take its place
timer = mp.add_periodic_timer(1, show)
timer:kill()
mp.add_key_binding('alt+DEL', 'list_marks', function()
	if timer:is_enabled() then
		timer:kill()
		mp.osd_message('', 0)
	else
		timer:resume()
		local s = show()
		if s then print(s) end
	end
end)

mp.add_key_binding('ctrl+shift+DEL', 'clear_list', function()
	doomed = {}
	mp.osd_message('Undelete all')
end)

mp.register_event('shutdown', function()
	for _, f in ipairs(doomed) do
		print('deleting: ' .. f)
		os.remove(f)
	end
end)
