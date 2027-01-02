-- what mpv's list and its bar call a song and a folder, and z, another order
-- of itself mpv knows the tags of what it has opened, and of nothing else
local utils = require 'mp.utils'
local tags, folders, queue, busy, mixed = {}, {}, {}, 0

local function song(f)
	for _, x in ipairs(mp.get_property_native('audio-exts')) do
		if f:lower():sub(-#x - 1) == '.' .. x then
			return not f:find('://')
		end
	end
end

-- all at once, as what one is called depends on those beside it
local function name()
	local list, same, one = mp.get_property_native('playlist'), {}, {}
	local wide = 0
	for _, e in ipairs(list) do
		e.t, e.d = tags[e.filename] or {}, utils.split_path(e.filename)
		local t, d = e.t, e.d
		if t.title then same[t.title] = (same[t.title] or 0) + 1 end
		-- without an album, the artist is the channel of a video
		if not t.album then t.artist = nil end
		if t.artist and one[d] == nil then one[d] = t.artist end
		if t.artist and one[d] ~= t.artist then one[d] = false end
		wide = math.max(wide, #(t.time or ''))
	end
	for i, e in ipairs(list) do
		local t, n = e.t, e.t.title
		if t.time and (not n or same[n] > 1) then
			-- the parts of a book can all have its title
			n = e.filename:match('([^/]*)%.[^.]*$')
		elseif t.artist and not one[e.d] then
			n = n .. ' - ' .. t.artist
		end
		if n and e.playing then
			mp.set_property(
				'file-local-options/force-media-title', n)
		end
		if t.time then
			n = ('%-' .. wide .. 's  %s'):format(t.time, n)
		end
		if n and n ~= e.title then
			mp.set_property('playlist/' .. i - 1 .. '/title', n)
		end
	end
end

-- two at a time
local function work()
	local f = table.remove(queue, 1)
	if not f then return busy == 0 and name() end
	busy = busy + 1
	mp.command_native_async({name = 'subprocess', playback_only = false,
		capture_stdout = true, args = {'ffprobe', '-v', 'quiet',
		'-show_entries', 'format=duration:format_tags:stream_tags',
		'-of', 'json', '-i', f}}, function(_, r)
		local j = utils.parse_json(r.stdout) or {}
		local all = j.format or {}
		for _, s in ipairs{all, unpack(j.streams or {})} do
			for k, v in pairs(s.tags or {}) do
				k = k:lower()
				tags[f][k] = tags[f][k] or v
			end
		end
		tags[f].time = mp.format_time(all.duration or 0, '%h:%M:%S')
			:gsub('^0:0?', '')
		busy = busy - 1
		work()
	end)
end

mp.observe_property('playlist', 'native', function(_, list)
	local top = 0
	for i, e in ipairs(list) do
		local f = e.filename
		if not tags[f] then
			tags[f] = {}
			local s = utils.file_info(f)
			if s and s.is_dir then
				tags[f].title = '📁 ' .. f:match('[^/]*$')
				folders[f] = true
			elseif song(f) then
				queue[#queue + 1] = f
			end
		end
		if folders[f] then
			if i - 1 > top then
				mp.commandv('playlist-move', i - 1, top)
			end
			top = top + 1
		end
	end
	for _ = busy, 1 do work() end
end)

-- from this song on
mp.add_key_binding(nil, 'shuffle', function()
	mixed = not mixed
	mp.commandv(mixed and 'playlist-shuffle' or 'playlist-unshuffle')
	if mixed then
		mp.commandv('playlist-move', mp.get_property('playlist-pos'), 0)
	end
	mp.osd_message(mixed and 'shuffled' or 'in order')
end)
