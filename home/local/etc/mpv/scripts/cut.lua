-- c starts a cut, and ends it, C gives it up
-- a picks what becomes of cuts: a copy, an encoded copy, or a line in a .list
-- n adds a bookmark to a .book, whose lines are the film's chapters
-- = and - pick the channel, a number in the names of these files
local utils = require 'mp.utils'
local actions, action = {'COPY', 'ENCODE', 'LIST'}, 1
local options = {
	COPY = {'-c', 'copy', '-map', '0', '-dn', '-avoid_negative_ts', 'make_zero'},
	-- by the GPU, as ffmpeg has no x264 here
	ENCODE = {'-vaapi_device', '/dev/dri/renderD128', '-c:v', 'h264_vaapi',
		'-vf', 'format=nv12,hwupload', '-qp', '18'},
}
local channel, start = 1
local osd = mp.create_osd_overlay('ass-events')

-- while a cut is open, what it will be stays on the screen, in place of s
local function say(s)
	if not start then return mp.osd_message(s) end
	osd.data = ('%s in %d from %s'):format(actions[action], channel, start)
	osd:update()
end

local function append(file, s)
	local f = io.open(file, 'a')
	if f then
		f:write(s)
		f:close()
	end
	return f and 'Δ ' .. #s or 'Cannot write ' .. file
end

local function hms(s)
	return ('%02d-%02d-%02d-%03d'):format(s / 3600, s / 60 % 60, s % 60,
		s % 1 * 1000)
end

local function cut(from, to)
	local path, a = mp.get_property('path'), actions[action]
	if a == 'LIST' then
		return mp.osd_message(append(path .. '.list',
			('\n%d:%s:%s'):format(channel, from, to)))
	end
	local args = {'ffmpeg', '-nostdin', '-y', '-loglevel', 'error',
		'-ss', tostring(from), '-t', tostring(to - from), '-i', path}
	for _, o in ipairs(options[a]) do args[#args + 1] = o end
	args[#args + 1] = utils.join_path(utils.split_path(path),
		('%s_%d_%s_FROM_%s_TO_%s%s'):format(a, channel,
			mp.get_property('filename/no-ext'), hms(from), hms(to),
			mp.get_property('filename'):match('^.+(%..+)$') or '.mp4'))
	mp.command_native_async({name = 'subprocess', args = args,
		playback_only = false}, function(ok, r)
			mp.osd_message(ok and r.status == 0 and 'Done' or 'FAILED')
		end)
end

mp.add_key_binding('c', 'cut', function()
	local from, to = start, mp.get_property_number('time-pos')
	if not from then
		start = to
		return say()
	end
	start = nil
	osd:remove()
	if to > from then cut(from, to) else mp.osd_message('INVALID') end
end)

mp.add_key_binding('C', 'cancel_cut', function()
	start = nil
	osd:remove()
	mp.osd_message('CANCELLED CUT')
end)

mp.add_key_binding('a', 'cycle_action', function()
	action = action % #actions + 1
	say('ACTION: ' .. actions[action])
end)

local function book()
	return utils.join_path(utils.split_path(mp.get_property('path')),
		channel .. '_' .. mp.get_property('filename') .. '.book')
end

local function load()
	local f, chapters = io.open(book()), {}
	if not f then return end
	for l in f:lines() do
		if tonumber(l) then
			chapters[#chapters + 1] = {time = tonumber(l), title = 'chapter_' .. l}
		end
	end
	f:close()
	table.sort(chapters, function(a, b) return a.time < b.time end)
	mp.set_property_native('chapter-list', chapters)
end
mp.register_event('file-loaded', load)

mp.add_key_binding('n', 'bookmark_add', function()
	local s = append(book(), mp.get_property_number('time-pos') .. '\n')
	load()
	mp.osd_message(s .. ', ' .. channel)
end)

for key, n in pairs{['='] = 1, ['-'] = -1} do
	mp.add_key_binding(key, n > 0 and 'channel_inc' or 'channel_dec', function()
		channel = math.max(channel + n, 1)
		load()
		say(tostring(channel))
	end)
end
