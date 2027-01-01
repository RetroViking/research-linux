-- marks on files, and the whole list as a grid of small pictures
-- a file is the one that you see, alone or under the frame in the grid
local utils = require 'mp.utils'
local S, G = 160, 8     -- a small picture, and the room around it
local marks, doomed, queue, busy = {}, {}, {}, 0
local at, page, cols, rows, open, timer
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
	return path(open and at or mp.get_property_number('playlist-pos-1'))
end

local function find(list, f)
	for i, m in ipairs(list) do
		if m == f then return i end
	end
end

local function place(i)
	i = (i - 1) % (cols * rows)
	return G + i % cols * (S + G), G + math.floor(i / cols) * (S + G)
end

-- two at a time; mpv takes a picture from a file alone, and then keeps it
local function work()
	local i, p = table.remove(queue, 1), page
	if not i then return end
	busy = busy + 1
	mp.command_native_async({name = 'subprocess', playback_only = false,
		capture_stdout = true, args = {'ffmpeg', '-nostdin',
		'-v', 'quiet', '-i', path(i), '-frames:v', '1',
		'-vf', small, '-f', 'rawvideo', '-'}}, function(_, r)
		if page == p and #r.stdout == S * S * 4 then
			local x, y = place(i)
			local f = io.open(raw, 'w')
			f:write(r.stdout)
			f:close()
			mp.commandv('overlay-add', (i - 1) % (cols * rows),
				x, y, raw, 0, 'bgra', S, S, S * 4)
			os.remove(raw)
		end
		busy = busy - 1
		work()
	end)
end

local function clear()
	for i = 0, 63 do mp.commandv('overlay-remove', i) end
	page, queue = nil, {}
	osd:remove()
end

local function box(x, y, w, h, colour)
	return ('{\\an7\\pos(%d,%d)\\bord0\\shad0\\1c&H%s&\\p1}m 0 0 l %d 0 ' ..
		'%d %d 0 %d'):format(x, y, colour, w, w, h, h)
end

local function draw()
	local w, h = mp.get_osd_size()
	local count = mp.get_property_number('playlist-count')
	cols = math.max(math.floor((w - G) / (S + G)), 1)
	-- mpv has room for 64
	rows = math.max(math.min(math.floor((h - 32) / (S + G)),
		math.floor(64 / cols)), 1)
	at = math.max(math.min(at, count), 1)
	local p = math.floor((at - 1) / (cols * rows))
	local first = p * cols * rows + 1
	local last = math.min(first + cols * rows - 1, count)
	if p ~= page then
		clear()
		page = p
		for i = first, last do queue[#queue + 1] = i end
		for _ = busy, 1 do work() end
	end
	local d = {box(0, 0, w, h, '000000')}
	for i = first, last do
		local x, y = place(i)
		if i == at then
			d[#d + 1] = box(x - 3, y - 3, S + 6, S + 6, 'FFFFFF')
			d[#d + 1] = box(x, y, S, S, '000000')
		end
		if find(marks, path(i)) then
			d[#d + 1] = box(x, y + S, S, 5, '00D7FF')
		end
		if find(doomed, path(i)) then
			d[#d + 1] = box(x, y + S, S, 5, '2020FF')
		end
	end
	d[#d + 1] = ('{\\an1\\pos(%d,%d)\\fs20\\bord0}%d/%d  %s%s'):format(G,
		h - 6, at, count,
		mp.command_native{'escape-ass', file():match('[^/]*$')},
		marks[1] and '  ' .. #marks .. ' marked' or '')
	osd.res_x, osd.res_y, osd.data = w, h, table.concat(d, '\n')
	osd:update()
end

-- by so many pictures, rows and pages
local go = {
	h = {-1, 0, 0}, LEFT = {-1, 0, 0}, l = {1, 0, 0}, RIGHT = {1, 0, 0},
	k = {0, -1, 0}, UP = {0, -1, 0}, j = {0, 1, 0}, DOWN = {0, 1, 0},
	WHEEL_UP = {0, -1, 0}, WHEEL_DOWN = {0, 1, 0},
	PGUP = {0, 0, -1}, PGDWN = {0, 0, 1}, g = {-1e9, 0, 0}, G = {1e9, 0, 0},
}

local function grid()
	open = not open
	if not open then
		for k in pairs(go) do mp.remove_key_binding('grid-' .. k) end
		mp.remove_key_binding('grid-click')
		if at == mp.get_property_number('playlist-pos-1') then
			return clear()
		end
		return mp.commandv('playlist-play-index', at - 1)
	end
	at = mp.get_property_number('playlist-pos-1')
	for k, v in pairs(go) do
		mp.add_forced_key_binding(k, 'grid-' .. k, function()
			at = at + v[1] + (v[2] + v[3] * rows) * cols
			draw()
		end, {repeatable = true})
	end
	mp.add_forced_key_binding('MBTN_LEFT', 'grid-click', function()
		local m, was = mp.get_property_native('mouse-pos'), at
		at = page * cols * rows + 1 +
			math.min(math.floor(m.y / (S + G)), rows - 1) * cols +
			math.min(math.floor(m.x / (S + G)), cols - 1)
		if at == was then grid() else draw() end
	end)
	draw()
end
mp.add_key_binding(nil, 'grid', grid)

-- the grid goes once the other picture is there
mp.register_event('playback-restart', function()
	if page and not open then clear() end
end)

mp.observe_property('osd-dimensions', 'native', function()
	if open then
		clear()
		draw()
	end
end)

-- a picture has keys of its own in input.conf, but not the cover of a song
mp.observe_property('current-tracks/video', 'native', function(_, t)
	local yes = t and t.image and not t.albumart
	mp.commandv(yes and 'enable-section' or 'disable-section', 'image')
end)

local function flip(list, on, off)
	local f = file()
	local i = find(list, f)
	if i then table.remove(list, i) else list[#list + 1] = f end
	mp.osd_message(i and off or on)
	if open then draw() end
end
mp.add_key_binding(nil, 'mark', function()
	flip(marks, 'marked', 'unmarked')
end)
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
		if open then
			clear()
			draw()
		elseif ('lrf'):find(letter) then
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
