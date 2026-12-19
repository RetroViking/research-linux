-- vis's settings: what the vimrc set, and airline's line
require('vis')

-- airline's line, in the vimrc's colours: the mode in its colour, the file, then its type and position.
-- The third value is the cursor nvim had in that mode, the terminal's: a bar (6) or an underline (4);
-- in the others it's vis's own block.
local modes = {
	[vis.modes.NORMAL] = {'NORMAL', '#d7ff00'},
	[vis.modes.OPERATOR_PENDING] = {'NORMAL', '#d7ff00'},
	[vis.modes.INSERT] = {'INSERT', '#00d7ff', 6},
	[vis.modes.REPLACE] = {'REPLACE', '#af0000', 4},
	[vis.modes.VISUAL] = {'VISUAL', '#ffaf00'},
	[vis.modes.VISUAL_LINE] = {'V-LINE', '#ffaf00'},
}
local style, info, title, shape = {}

vis.events.subscribe(vis.events.INIT, function()
	local ui = vis.ui
	for m, v in pairs(modes) do style[m] = ui:style_push('fore:#00005f,back:' .. v[2] .. ',bold') end
	info = ui:style_push('fore:#eeeeee,back:#444444')
	ui:style_define(ui.style_ids.STATUS_FOCUSED, 'fore:#5fffaf,back:#1c1c1c')
	ui:style_define(ui.style_ids.STATUS, 'fore:#808080,back:#1c1c1c')
	vis:command('set autoindent')
	-- y, d and p use the clipboard, as the vimrc's clipboard=unnamedplus did
	for _, m in ipairs{vis.modes.NORMAL, vis.modes.VISUAL, vis.modes.VISUAL_LINE} do
		vis:map(m, 'y', '"+<vis-operator-yank>')
		vis:map(m, 'd', '"+<vis-operator-delete>')
		vis:map(m, 'p', '"+<vis-put-after>')
		vis:map(m, 'P', '"+<vis-put-before>')
	end
	-- Escape leaves the cursor on the last character typed, as vim's does, not after it
	for _, m in ipairs{vis.modes.INSERT, vis.modes.REPLACE} do
		vis:map(m, '<Escape>', '<vis-mode-normal><vis-motion-line-char-prev>')
	end
	vis:map(vis.modes.NORMAL, ',v', function()
		vis:command('e ' .. os.getenv('XDG_DATA_HOME') .. '/vimwiki/index.md')
	end, 'Open the wiki')
end)

-- vis hides the terminal's cursor, and moves it where its own is: in insert and replace modes it is shown,
-- shaped, and vis's own is not drawn, neither the cursor nor the selection of the character under it
vis.events.subscribe(vis.events.WIN_HIGHLIGHT, function()
	local s = modes[vis.mode][3]
	if s == shape then return end
	shape = s
	for _, k in ipairs{'CURSOR_PRIMARY', 'SELECTION'} do
		vis.ui:style_define(vis.ui.style_ids[k], s and 'keep_attribute' or vis.lexers['STYLE_' .. k])
	end
	io.write(s and '\27[?25h\27[' .. s .. ' q' or '\27[?25l\27[2 q')
	io.flush()
end)

vis.events.subscribe(vis.events.WIN_OPEN, function()
	vis:command('set numbers')
	vis:command('set relativenumbers')
	-- at least vim's width, 3 digits and a space, so the text doesn't shift when line 10 or 100 shows
	vis:command('set numberwidth 4')
end)

vis.events.subscribe(vis.events.WIN_STATUS, function(win)
	local file, sel = win.file, win.selection
	local name = file.name or '[No Name]'
	local m = vis.win == win and modes[vis.mode]
	local left = (m and ' ' .. m[1] .. ' ' or '') .. ' ' .. name .. (file.modified and ' [+]' or '') .. ' '
	local n = #file.lines
	local pos = ' ' .. (n > 0 and sel.line * 100 // n or 0) .. '% L:' .. sel.line .. '/' .. n .. '  C:' .. sel.col .. ' '
	win:status(left, (win.syntax or '') .. '  ' .. pos)
	local y, w, a = win.height - 1, win.width, m and #m[1] + 2 or 0
	for x = 0, a - 1 do win:style_pos(style[vis.mode], x, y) end
	for x = a, utf8.len(left) - 1 do win:style_pos(info, x, y) end
	for x = w - #pos, w - 1 do win:style_pos(info, x, y) end
	-- the terminal's title, which dwm's bar shows, as the vimrc's set title did
	if m and name ~= title then
		title = name
		io.write('\27]0;', name, ' - VIS\7')
		io.flush()
	end
	return true
end, 1)

-- saved bookmark files make the shortcuts anew, and a saved xresources is loaded
vis.events.subscribe(vis.events.FILE_SAVE_POST, function(file, path)
	local base = path:match('[^/]*$')
	if base == 'bm-files' or base == 'bm-dirs' then
		vis:command('!shortcuts')
	elseif base == 'xresources' then
		vis:command('!xrdb ' .. path)
	end
end)
