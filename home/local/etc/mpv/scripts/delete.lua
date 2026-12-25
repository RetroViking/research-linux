-- DEL marks the file, or no longer, to be deleted as mpv ends
-- Alt+DEL shows the marks, until pressed again, Ctrl+Shift+DEL drops them
local utils = require 'mp.utils'
local marks, timer = {}

mp.add_key_binding('DEL', 'delete_file', function()
	local file = utils.join_path(mp.get_property('working-directory'),
		mp.get_property('path'))
	for i, m in ipairs(marks) do
		if m == file then
			table.remove(marks, i)
			return mp.osd_message('undeleting current file')
		end
	end
	marks[#marks + 1] = file
	mp.osd_message('deleting current file')
end)

local function show()
	local s = 'Delete Marks:\n'
	for _, m in ipairs(marks) do s = s .. m:match('[^/]*$') .. '; ' end
	if not marks[1] then return timer:kill() end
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
	marks = {}
	mp.osd_message('Undelete all')
end)

mp.register_event('shutdown', function()
	for _, m in ipairs(marks) do
		print('deleting: ' .. m)
		os.remove(m)
	end
end)
