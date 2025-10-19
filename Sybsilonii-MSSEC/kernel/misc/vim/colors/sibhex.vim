" Vim color file
" Converted from Textmate theme Monokai using Coloration v0.3.2 (http://github.com/sickill/coloration)

"set background=dark
"highlight clear

if exists("syntax_on")
  syntax reset
endif

set t_Co=256
let g:colors_name = "sibhex"

highlight Cursor ctermfg=235 ctermbg=NONE cterm=NONE guifg=#272822 guibg=#f8f8f0 gui=NONE
highlight cSybsiloniiStatement ctermfg=235 ctermbg=BLUE cterm=NONE guifg=#272822 guibg=#f8f8f0 gui=NONE
highlight Visual ctermfg=BLACK ctermbg=GRAY cterm=NONE guifg=NONE guibg=#49483e gui=NONE
highlight CursorLine ctermfg=NONE ctermbg=darkblue CTERM=bold guifg=NONE guibg=#3c3d37 gui=NONE
highlight CursorColumn ctermfg=BLACK ctermbg=GREY cterm=NONE guifg=NONE guibg=#3c3d37 gui=NONE
highlight ColorColumn ctermfg=NONE ctermbg=NONE cterm=NONE guifg=NONE guibg=#3c3d37 gui=NONE
highlight LineNr ctermfg=102 ctermbg=NONE cterm=NONE guifg=#90908a guibg=#3c3d37 gui=NONE
highlight VertSplit ctermfg=241 ctermbg=NONE cterm=NONE guifg=#64645e guibg=#64645e gui=NONE
highlight MatchParen ctermfg=197 ctermbg=NONE cterm=underline guifg=#f92672 guibg=NONE gui=underline
highlight StatusLine ctermfg=231 ctermbg=NONE cterm=bold guifg=#f8f8f2 guibg=#64645e gui=bold
highlight StatusLineNC ctermfg=231 ctermbg=NONE cterm=NONE guifg=#f8f8f2 guibg=#64645e gui=NONE
highlight Pmenu ctermfg=NONE ctermbg=NONE cterm=NONE guifg=NONE guibg=NONE gui=NONE
highlight PmenuSel ctermfg=NONE ctermbg=NONE cterm=NONE guifg=NONE guibg=#49483e gui=NONE
highlight IncSearch term=reverse cterm=reverse ctermfg=193 ctermbg=NONE gui=reverse guifg=#C4BE89 guibg=#000000
highlight Search term=reverse cterm=NONE ctermfg=231 ctermbg=NONE gui=NONE guifg=#f8f8f2 guibg=#204a87
highlight Directory ctermfg=141 ctermbg=NONE cterm=NONE guifg=#ae81ff guibg=NONE gui=NONE
highlight Folded ctermfg=242 ctermbg=NONE cterm=NONE guifg=#75715e guibg=#272822 gui=NONE
highlight SignColumn ctermfg=NONE ctermbg=NONE cterm=NONE guifg=NONE guibg=#3c3d37 gui=NONE
highlight Normal ctermfg=231 ctermbg=NONE cterm=NONE guifg=#f8f8f2 guibg=#272822 gui=NONE
highlight Boolean ctermfg=141 ctermbg=NONE cterm=NONE guifg=#ae81ff guibg=NONE gui=NONE
highlight Character ctermfg=121 ctermbg=NONE cterm=NONE guifg=#ae81ff guibg=NONE gui=NONE
highlight Comment ctermfg=Gray ctermbg=NONE cterm=Underline guifg=#75715e guibg=NONE gui=NONE
highlight Conditional ctermfg=White ctermbg=NONE cterm=bold guifg=#f92672 guibg=NONE gui=NONE
highlight Constant ctermfg=NONE ctermbg=NONE cterm=NONE guifg=NONE guibg=NONE gui=NONE
highlight Define ctermfg=197 ctermbg=NONE cterm=NONE guifg=#f92672 guibg=NONE gui=NONE
highlight DiffAdd ctermfg=231 ctermbg=NONE cterm=bold guifg=#f8f8f2 guibg=#46830c gui=bold
highlight DiffDelete ctermfg=88 ctermbg=NONE cterm=NONE guifg=#8b0807 guibg=NONE gui=NONE
highlight DiffChange ctermfg=NONE ctermbg=NONE cterm=NONE guifg=#f8f8f2 guibg=#243955 gui=NONE
highlight DiffText ctermfg=231 ctermbg=NONE cterm=bold guifg=#f8f8f2 guibg=#204a87 gui=bold
highlight ErrorMsg ctermfg=231 ctermbg=NONE cterm=NONE guifg=#f8f8f0 guibg=#f92672 gui=NONE
highlight WarningMsg ctermfg=231 ctermbg=NONE cterm=NONE guifg=#f8f8f0 guibg=#f92672 gui=NONE
highlight Float ctermfg=141 ctermbg=NONE cterm=NONE guifg=#ae81ff guibg=NONE gui=NONE
highlight Function ctermfg=148 ctermbg=NONE cterm=underline guifg=#a6e22e guibg=NONE gui=NONE
highlight Identifier ctermfg=81 ctermbg=NONE cterm=NONE guifg=#66d9ef guibg=NONE gui=italic
highlight Keyword ctermfg=197 ctermbg=NONE cterm=NONE guifg=#f92672 guibg=NONE gui=NONE
highlight Type ctermfg=157 ctermbg=NONE cterm=NONE guifg=#f92672 guibg=NONE gui=NONE
highlight Label ctermfg=186 ctermbg=NONE cterm=NONE guifg=#e6db74 guibg=NONE gui=NONE
highlight NonText ctermfg=59 ctermbg=NONE cterm=NONE guifg=#49483e guibg=#31322c gui=NONE
highlight Number ctermfg=Yellow ctermbg=NONE cterm=NONE guifg=#ae81ff guibg=NONE gui=NONE
highlight Operator ctermfg=190 ctermbg=NONE cterm=BOLD guifg=#f92672 guibg=NONE gui=NONE
highlight PreProc ctermfg=Green ctermbg=NONE cterm=NONE guifg=#f92672 guibg=NONE gui=NONE
highlight Special ctermfg=138 ctermbg=NONE cterm=NONE guifg=#f8f8f2 guibg=NONE gui=NONE
highlight SpecialComment ctermfg=242 ctermbg=NONE cterm=NONE guifg=#75715e guibg=NONE gui=NONE
highlight SpecialKey ctermfg=59 ctermbg=NONE cterm=NONE guifg=#49483e guibg=#3c3d37 gui=NONE
highlight Statement ctermfg=286 ctermbg=NONE cterm=BOLD guifg=#f92672 guibg=NONE gui=NONE
highlight StorageClass ctermfg=42 ctermbg=NONE cterm=NONE guifg=#66d9ef guibg=NONE gui=italic
highlight String ctermfg=186 ctermbg=NONE cterm=NONE guifg=#e6db74 guibg=NONE gui=NONE
highlight asmIdentifier ctermfg=GREY
highlight cStructure ctermfg=YELLOW cterm=BOLD,underline
highlight cBlock ctermfg=YELLOW ctermbg=BLUE
syntax match cOperator2 display "="
"syntax match cOperator2 display ","
syntax match cOperator2 display "("
syntax match cOperator2 display ")"
syntax match cOperator2 display "\."
syntax match cOperator2 display "&"
syntax match cOperator2 display "|"
syntax match cOperator2 display "%"
syntax match cOperator2 display "\*"
syntax match cOperator2 display "++"
syntax match cOperator2 display "--"
syntax match cOperator2 display "&&"
syntax match cOperator2 display "||"
syntax match cOperator2 display "!="
syntax match cOperator2 display "=="
syntax match cOperator2 display "<="
syntax match cOperator2 display ">="
syntax match cOperator2 display ">"
syntax match cOperator2 display "<"
syntax match cOperator2 display "\^"
syntax match cOperator2 display "+"
syntax match cOperator2 display "+="
syntax match cOperator2 display "-"
syntax match cOperator2 display "-="
syntax match cOperator2 display "&="
syntax match cOperator2 display "|="
syntax match cOperator2 display "\^="
syntax match cOperator2 display "%="
syntax match cOperator2 display "->"
syntax match cOperator2 display "!"
syntax match cOperator2 display "\~"
syntax match cOperator2 display "\["
syntax match cOperator2 display "\]"
syntax match cOperator2 display "?"
highlight cOperator2 ctermfg=WHITE ctermbg=NONE cterm=BOLD guifg=#f92672 guibg=NONE gui=NONE
highlight Tag ctermfg=197 ctermbg=NONE cterm=NONE guifg=#f92672 guibg=NONE gui=NONE
highlight Title ctermfg=231 ctermbg=NONE cterm=bold guifg=#f8f8f2 guibg=NONE gui=bold
highlight Todo ctermfg=95 ctermbg=NONE cterm=inverse,bold guifg=#75715e guibg=NONE gui=inverse,bold
highlight Underlined ctermfg=BLUE ctermbg=NONE cterm=underline guifg=NONE guibg=NONE gui=underline
