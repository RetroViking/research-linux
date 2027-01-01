-- a film that you closed in its middle has its own, which mpv sets over this
local name = os.getenv('XDG_STATE_HOME') .. '/mpv_volume'

-- who says --volume means it
if mp.get_property_bool('option-info/volume/set-from-commandline') then
	return
end

-- as it is not there at first
io.open(name, 'a'):close()

mp.add_hook('on_before_start_file', 50, function()
	for v in io.lines(name) do mp.set_property('volume', v) end
end)

mp.add_hook('on_unload', 50, function()
	io.output(name):write(mp.get_property('volume'), '\n')
	io.close()
end)
