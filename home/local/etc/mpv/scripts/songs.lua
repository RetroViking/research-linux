-- what mpv's list and its bar call a song and a folder, and z, another order
-- of itself mpv knows the tags of what it has opened, and of nothing else
local utils = require 'mp.utils'
local tags, queue, busy, mixed = {}, {}, 0

local function folder(f)
	local i = utils.file_info(f)
	return i and i.is_dir
end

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
	for _, e in ipairs(list) do
		e.t, e.d = tags[e.filename] or {}, utils.split_path(e.filename)
		local t, d = e.t, e.d
		if t.title then same[t.title] = (same[t.title] or 0) + 1 end
		-- without an album, the artist is the channel of a video
		if not t.album then t.artist = nil end
		if t.artist and one[d] == nil then one[d] = t.artist end
		if t.artist and one[d] ~= t.artist then one[d] = false end
	end
	for i, e in ipairs(list) do
		local n = e.t.title
		if n and same[n] > 1 then
			-- the parts of a book can all have its title
			n = e.filename:match('([^/]*)%.[^.]*$')
		elseif n and e.t.artist and not one[e.d] then
			n = n .. ' - ' .. e.t.artist
		end
		if n and n ~= e.title then
			mp.set_property('playlist/' .. i - 1 .. '/title', n)
		end
		if n and e.playing then
			mp.set_property(
				'file-local-options/force-media-title', n)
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
		'-show_entries', 'format_tags:stream_tags', '-of', 'json',
		'-i', f}}, function(_, r)
		local j = utils.parse_json(r.stdout) or {}
		for _, s in ipairs{j.format or {}, unpack(j.streams or {})} do
			for k, v in pairs(s.tags or {}) do
				k = k:lower()
				tags[f][k] = tags[f][k] or v
			end
		end
		busy = busy - 1
		work()
	end)
end

mp.observe_property('playlist', 'native', function(_, list)
	for _, e in ipairs(list) do
		local f = e.filename
		if not tags[f] then
			tags[f] = {}
			if folder(f) then
				tags[f].title = '📁 ' .. f:match('[^/]*$')
			elseif song(f) then
				queue[#queue + 1] = f
			end
		end
	end
	for _ = busy, 1 do work() end
end)

-- from this song on, and the folders last, as one is played to its end
mp.add_key_binding(nil, 'shuffle', function()
	mixed = not mixed
	mp.commandv(mixed and 'playlist-shuffle' or 'playlist-unshuffle')
	if mixed then
		mp.commandv('playlist-move', mp.get_property('playlist-pos'), 0)
		local list = mp.get_property_native('playlist')
		for i = #list, 1, -1 do
			if folder(list[i].filename) then
				mp.commandv('playlist-move', i - 1, #list)
			end
		end
	end
	mp.osd_message(mixed and 'shuffled' or 'in order')
end)
