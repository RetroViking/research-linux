-- settings, and a status line as airline's
require('vis')

-- name, colour, and the terminal's cursor: 6 a bar, 4 an underline, or its own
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
	for m, v in pairs(modes) do
		style[m] = ui:style_push('fore:#00005f,bold,back:' .. v[2])
	end
	info = ui:style_push('fore:#eeeeee,back:#444444')
	local id = ui.style_ids
	ui:style_define(id.STATUS_FOCUSED, 'fore:#5fffaf,back:#1c1c1c')
	ui:style_define(id.STATUS, 'fore:#808080,back:#1c1c1c')
	vis:command('set autoindent')
	-- y, d and p use the clipboard, as with vim's clipboard=unnamedplus
	local mode = vis.modes
	for _, m in ipairs{mode.NORMAL, mode.VISUAL, mode.VISUAL_LINE} do
		vis:map(m, 'y', '"+<vis-operator-yank>')
		vis:map(m, 'd', '"+<vis-operator-delete>')
		vis:map(m, 'p', '"+<vis-put-after>')
		vis:map(m, 'P', '"+<vis-put-before>')
	end
	-- Escape leaves the cursor on the last character typed, as vim's does
	for _, m in ipairs{mode.INSERT, mode.REPLACE} do
		vis:map(m, '<Escape>',
			'<vis-mode-normal><vis-motion-line-char-prev>')
	end
	vis:map(mode.NORMAL, ',v', function()
		vis:command('e ' .. os.getenv('XDG_DATA_HOME') ..
			'/vimwiki/index.md')
	end, 'Open the wiki')
end)

-- vis hides the terminal's cursor, but moves it with its own
-- in insert and replace modes that one shows instead, shaped
vis.events.subscribe(vis.events.WIN_HIGHLIGHT, function()
	local s = modes[vis.mode][3]
	if s == shape then return end
	shape = s
	for _, k in ipairs{'CURSOR_PRIMARY', 'SELECTION'} do
		vis.ui:style_define(vis.ui.style_ids[k],
			s and 'keep_attribute' or vis.lexers['STYLE_' .. k])
	end
	io.write(s and '\27[?25h\27[' .. s .. ' q' or '\27[?25l\27[2 q')
	io.flush()
end)

vis.events.subscribe(vis.events.WIN_OPEN, function(win)
	-- as ed's ed.hup: what was not saved as its terminal closed
	local f = win.file.path and io.open(win.file.path .. '.hup')
	if f then
		f:close()
		vis:info(win.file.name .. '.hup has what you had not saved')
	end
	vis:command('set numbers')
	vis:command('set relativenumbers')
	-- vim's, 3 digits and a space, or the text shifts at line 10 or 100
	vis:command('set numberwidth 4')
end)

vis.events.subscribe(vis.events.WIN_STATUS, function(win)
	local file, sel = win.file, win.selection
	local name = file.name or '[No Name]'
	local m = vis.win == win and modes[vis.mode]
	local left = (m and ' ' .. m[1] .. ' ' or '') .. ' ' .. name ..
		(file.modified and ' [+] ' or ' ')
	local n = #file.lines
	local pos = (' %d%% L:%d/%d  C:%d '):format(
		n > 0 and math.floor(sel.line * 100 / n) or 0, sel.line, n,
		sel.col)
	win:status(left, (win.syntax or '') .. '  ' .. pos)
	local y, w, a = win.height - 1, win.width, m and #m[1] + 2 or 0
	for x = 0, a - 1 do win:style_pos(style[vis.mode], x, y) end
	-- by the first byte of each letter, as Lua 5.2 has no utf8
	local _, len = left:gsub('[^\128-\191]', '')
	for x = a, len - 1 do win:style_pos(info, x, y) end
	for x = w - #pos, w - 1 do win:style_pos(info, x, y) end
	-- the terminal's title, which dwm's bar shows, as with vim's set title
	if m and name ~= title then
		title = name
		io.write('\27]0;', name, ' - VIS\7')
		io.flush()
	end
	return true
end, 1)

vis.events.subscribe(vis.events.FILE_SAVE_POST, function(file, path)
	local base = path:match('[^/]*$')
	if base == 'bm-files' or base == 'bm-dirs' then
		vis:command('!shortcuts')
	end
end)
