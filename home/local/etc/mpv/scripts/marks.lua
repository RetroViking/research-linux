-- a grid of the pictures, and marks on any file
-- a file is the one that you see, or the one in the frame of the grid
local utils = require 'mp.utils'
local S, G = 160, 8     -- a small picture, the room around it
local marks, doomed, queue, busy, keys = {}, {}, {}, 0, {}
local page, have = {}, {}       -- the files in the grid, their small pictures
local cols, rows = 1, 1
local kind, open, at, pos, first, out, timer
local start = mp.get_opt('marks-grid')
local osd = mp.create_osd_overlay('ass-events')
local raw = os.getenv('XDG_RUNTIME_DIR') .. '/mpv.' .. utils.getpid()
-- mpv wants each colour times its alpha
local small = ('scale=%d:%d:force_original_aspect_ratio=decrease,' ..
	'pad=%d:%d:-1:-1:black@0,format=gbrap,premultiply=inplace=1,' ..
	'format=bgra'):format(S, S, S, S)

local function num(what)
	return mp.get_property_number('playlist-' .. what)
end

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

local function place(n)
	n = n - 1
	return G + n % cols * (S + G), G + math.floor(n / cols) * (S + G)
end

-- mpv takes a picture from a file alone, and then keeps it
local function show(n)
	local x, y = place(n)
	local o = io.open(raw, 'w')
	o:write(have[page[n]])
	o:close()
	mp.commandv('overlay-add', n - 1, x, y, raw, 0, 'bgra', S, S, S * 4)
	os.remove(raw)
end

-- two at a time
local function work()
	local p = table.remove(queue, 1)
	if not p then return end
	busy = busy + 1
	mp.command_native_async({name = 'subprocess', playback_only = false,
		capture_stdout = true, args = {'ffmpeg', '-nostdin',
		'-v', 'quiet', '-i', p, '-frames:v', '1',
		'-vf', small, '-f', 'rawvideo', '-'}}, function(_, r)
		if #r.stdout == S * S * 4 then
			have[p] = r.stdout
			local n = first and find(page, p)
			if n then show(n) end
		end
		busy = busy - 1
		work()
	end)
end

local function wipe()
	for i = 0, 63 do mp.commandv('overlay-remove', i) end
	first, queue = nil, {}
	osd:remove()
end

local function box(x, y, w, h, colour)
	out[#out + 1] = ('{\\an7\\pos(%d,%d)\\bord0\\shad0\\1c&H%s&\\p1}' ..
		'm 0 0 l %d 0 %d %d 0 %d'):format(x, y, colour, w, w, h, h)
end

local function draw()
	local w, h = mp.get_osd_size()
	local count = num('count')
	osd.res_x, osd.res_y = math.max(w, 1), math.max(h, 1)
	out = {}
	box(0, 0, osd.res_x, osd.res_y, '000000')
	if w == 0 then
		-- no window yet: black, or the picture would be seen first
		osd.data = out[1]
		return osd:update()
	end
	cols = math.max(math.floor((w - G) / (S + G)), 1)
	-- mpv has room for 64
	rows = math.max(math.min(math.floor((h - 32) / (S + G)),
		math.floor(64 / cols)), 1)
	at = math.max(math.min(at, count), 1)
	local n = cols * rows
	local f = math.floor((at - 1) / n) * n + 1
	if f ~= first then
		local old = have
		first, page, have, queue = f, {}, {}, {}
		for i = f, math.min(f + n - 1, count) do
			page[#page + 1] = path(i)
		end
		for i = 1, 64 do
			local p = page[i]
			if p and old[p] then
				have[p] = old[p]
				show(i)
			else
				mp.commandv('overlay-remove', i - 1)
				queue[#queue + 1] = p
			end
		end
	end
	for _ = busy, 1 do work() end
	for i, p in ipairs(page) do
		local x, y = place(i)
		if f + i - 1 == at then
			box(x - 3, y - 3, S + 6, S + 6, 'FFFFFF')
			box(x, y, S, S, '000000')
		end
		if find(marks, p) then box(x, y + S, S, 5, '00D7FF') end
		if find(doomed, p) then box(x, y + S, S, 5, '2020FF') end
	end
	out[#out + 1] = ('{\\an1\\pos(%d,%d)\\fs20\\bord0\\q2}%d/%d  %s%s')
		:format(G, h - 6, at, count, mp.command_native{'escape-ass',
		file():match('[^/]*$')},
		marks[1] and '  ' .. #marks .. ' marked' or '')
	osd.data = table.concat(out, '\n')
	osd:update()
end

local function close()
	open = false
	for k in pairs(keys) do mp.remove_key_binding('grid-' .. k) end
end

-- shows the grid, or opens what is in its frame
local function enter()
	if open then
		close()
		if at == pos then return wipe() end
		return mp.commandv('playlist-play-index', at - 1)
	end
	open, at = true, num('pos-1')
	for k, f in pairs(keys) do
		mp.add_forced_key_binding(k, 'grid-' .. k, f, 'repeatable')
	end
	draw()
end
mp.add_key_binding(nil, 'grid', enter)

-- by so many files, rows and pages
for k, v in pairs{
	h = {-1, 0, 0}, LEFT = {-1, 0, 0}, l = {1, 0, 0}, RIGHT = {1, 0, 0},
	p = {-1, 0, 0}, BS = {-1, 0, 0}, n = {1, 0, 0}, SPACE = {1, 0, 0},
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
	local c, r = math.floor(m.x / (S + G)), math.floor(m.y / (S + G))
	local n = r * cols + c
	return first and c < cols and page[n + 1] and first + n
end

function keys.MBTN_LEFT()
	local i, old = under(), at
	if not i then return end
	at = i
	if i == old then enter() else draw() end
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

-- mpv's own list would be under the small pictures
mp.observe_property('user-data/mpv/console/open', 'bool', function(_, c)
	if c and open then keys.ESC() end
end)

-- the frame goes along with the picture, unless you have moved it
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
	-- lf starts so, and --input-commands would show the picture first
	if start then enter() end
	start = nil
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
	local i = under()
	if not i then return end
	at = i
	mark()
end

mp.add_key_binding('DEL', 'delete_file', function()
	flip(doomed, 'deleting current file', 'undeleting current file')
end)

-- to ~~/marked go those marked in the grid, or the one that you see
local function give(letter)
	local l = open and marks[1] and marks or {file()}
	mp.command_native_async({name = 'subprocess', playback_only = false,
		args = {mp.command_native{'expand-path', '~~/marked'}, letter},
		stdin_data = table.concat(l, '\n') .. '\n'}, function()
		-- what it moved or deleted leaves the list
		for i = num('count'), 1, -1 do
			local p = path(i)
			if find(l, p) and not utils.file_info(p) then
				local m = find(marks, p)
				if m then table.remove(marks, m) end
				if open and i < at then at = at - 1 end
				-- mpv ends with the last one, if it shows that
				if i > 1 and i == num('count') and
					i == num('pos-1') then
					mp.commandv('playlist-prev')
				end
				mp.commandv('playlist-remove', i - 1)
			end
		end
		if not ('lrf'):find(letter) then return end
		-- and what it turned is shown anew
		for _, p in ipairs(l) do have[p] = nil end
		renew()
		if find(l, path(pos)) then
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
