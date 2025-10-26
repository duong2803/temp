call plug#begin()

Plug 'neoclide/coc.nvim', {'branch': 'release'}
"Plug 'vim-airline/vim-airline'
Plug 'vim-airline/vim-airline-themes'
Plug 'dracula/vim'
Plug 'fweep/vim-tabber'
Plug 'ku1ik/vim-monokai'
Plug 'octol/vim-cpp-enhanced-highlight'
Plug 'uiiaoo/java-syntax.vim' 
call plug#end()


"let g:airline_theme='bubblegum'
"let g:airline_powerline_fonts=1

if !exists('g:airline_symbols')
  let g:airline_symbols = {}
endif
  
"" powerline symbols
let g:airline_left_sep = ''
let g:airline_left_alt_sep = ''
let g:airline_right_sep = ''
let g:airline_right_alt_sep = ''
let g:airline_symbols.branch = ''
let g:airline_symbols.readonly = ''
let g:airline_symbols.linenr = 'ln'
let g:airline_symbols.maxlinenr = ''
let g:airline_symbols.dirty='⚡'
let g:airline_symbols.colnr='col'"

"dracula theme
if v:version < 802
    packadd! dracula
endif
syntax enable
"colorscheme dracula

"syntax enable
"colorscheme torte

"if has('gui_running')
"    set guioptions-=T
"    set guioptions+=e
"    set go-=r
"    set go-=m
"	set showtabline=0
"endif

" show tabline in airline
" let g:airline#extensions#tabline#enabled = 1

":set background=dark

syntax on
set clipboard=unnamed

if has("autocmd")
  function! SetGuiFont()
    if has("gui_gtk") && !(has("win32") || has("win64"))
      let &guifont="Ubuntu Mono derivative Powerline 12"
    elseif has("win32") || has("win64")
      try
        let &guifont="DejaVu_Sans_Mono_for_Powerline:h14:cANSI:qDRAFT"
      catch
        " font does not exists, fall back to default
        let &guifont="FiraCode_Nerd_Font_Mono:h13"
      endtry
    " optionally: add statements for other guis
    endif
  endfunction

  if !exists('#VimStartup#GuiEnter')
    augroup VimStartup
      au!
      autocmd GuiEnter * :call SetGuiFont()
    augroup end
  endif
endif

source $VIMRUNTIME/vimrc_example.vim

au GUIEnter * simalt ~x
set hls
set is
set cb=unnamed
set gfn=Fixedsys:h10
set ts=4
set sw=4
set si

" let &guifont = ""

inoremap { {}<Left>
inoremap {<CR> {<CR>}<Esc>O
inoremap {{ {
inoremap {} {}
inoremap <silent><expr> <CR> coc#pum#visible() ? coc#pum#confirm() : "\<CR>"
inoremap <silent><expr> <c-space> coc#refresh()

autocmd filetype cpp nnoremap <F9> :w <bar> !g++ -std=c++14 -DLOCAL -O2 % -o %:r -Wl,--stack,268435456<CR>
autocmd filetype cpp nnoremap <F10> :!%:r<CR>
autocmd filetype python nnoremap <F9> :w <bar> !py %<CR>
autocmd filetype cpp nnoremap <C-C> :s/^\(\s*\)/\1\/\/<CR> :s/^\(\s*\)\/\/\/\//\1<CR> $
autocmd filetype java nnoremap <F9> :w <bar> !javac %<CR>
autocmd filetype java nnoremap <F10> :w <bar> !java %<CR>
autocmd filetype java inoremap sout System.out.println("");<Left><Left><Left>
autocmd filetype java inoremap psvm public static void main(String[] args){<CR><CR>}

"*************************************Template*******************************************" 
"****************************************************************************************"
command Mint :-1r D:\CP\Template\Mint.cpp | ']+1
command Oset :-1r D:\CP\Template\Oset.cpp | ']+1
command Segtree :-1r D:\CP\Template\Segtree.cpp | ']+1
command Sieve :-1r D:\CP\Template\Sieve.cpp | ']+1
command Testgen :-1r D:\CP\Template\Testgen.cpp | ']+1
command Main :%d |:-1r D:\CP\Template\main.cpp | :$-21
command Compress :-1r D:\CP\Template\Compress.cpp | ']+1
command Aho :-1r D:\CP\Template\Aho.cpp | ']+1
command Bridges :-1r D:\CP\Template\Bridges.cpp | ']+1
command Hld :-1r D:\CP\Template\Hld.cpp | ']+1
command Maxflow :-1r D:\CP\Template\Maxflow.cpp | ']+1
command Cutpoint :-1r D:\CP\Template\Cutpoint.cpp | ']+1
command Ycomb :-1r D:\CP\Template\Ycomb.cpp | ']+1
command Matrix :-1r D:\CP\Template\Matrix.cpp | ']+1
command Tadao :-1r D:\CP\Template\Tadao.cpp | ']+1
command Temans :-1r D:\CP\Template\Temans.cpp | ']+1
command Temout :-1r D:\CP\Template\Temout.cpp | ']+1
command Debug :-1r D:\CP\Template\Debug.cpp | ']+1
command CustomHash :-1r D:\CP\Template\CustomHash.cpp | ']+1
command Manacher :-1r D:\CP\Template\Manacher.cpp | ']+1
command FFT :-1r D:\CP\Template\FFT.cpp | ']+1
command Fen :-1r D:\CP\Template\Fenwick.cpp | ']+1
command Twosat :-1r D:\CP\Template\Twosat.cpp | ']+1
command Mcf :-1r D:\CP\Template\Mcf.cpp | ']+1
command Lazyseg :-1r D:\CP\Template\LazySeg.cpp | ']+1


"*****************************************************************************************"

set nu
augroup numbertoggle
    autocmd!
    autocmd BufEnter,FocusGained,InsertLeave * set rnu
    autocmd BufLeave,FocusLost,InsertEnter * set nornu
augroup END

set diffexpr=MyDiff()
function MyDiff()
  let opt = '-a --binary '
  if &diffopt =~ 'icase' | let opt = opt . '-i ' | endif
  if &diffopt =~ 'iwhite' | let opt = opt . '-b ' | endif
  let arg1 = v:fname_in
  if arg1 =~ ' ' | let arg1 = '"' . arg1 . '"' | endif
  let arg1 = substitute(arg1, '!', '\!', 'g')
  let arg2 = v:fname_new
  if arg2 =~ ' ' | let arg2 = '"' . arg2 . '"' | endif
  let arg2 = substitute(arg2, '!', '\!', 'g')
  let arg3 = v:fname_out
  if arg3 =~ ' ' | let arg3 = '"' . arg3 . '"' | endif
  let arg3 = substitute(arg3, '!', '\!', 'g')
  if $VIMRUNTIME =~ ' '
    if &sh =~ '\<cmd'
      if empty(&shellxquote)
        let l:shxq_sav = ''
        set shellxquote&
      endif
      let cmd = '"' . $VIMRUNTIME . '\diff"'
    else
      let cmd = substitute($VIMRUNTIME, ' ', '" ', '') . '\diff"'
    endif
  else
    let cmd = $VIMRUNTIME . '\diff'
  endif
  let cmd = substitute(cmd, '!', '\!', 'g')
  silent execute '!' . cmd . ' ' . opt . arg1 . ' ' . arg2 . ' > ' . arg3
  if exists('l:shxq_sav')
    let &shellxquote=l:shxq_sav
  endif
endfunction

set nobackup noswapfile noundofile autoread mouse=a visualbell noerrorbells 
set belloff=esc
:set pumheight=10
autocmd VimResized * wincmd =

autocmd BufNewFile *.cpp $pu=strftime('// created: %Y-%m-%d %H:%M:%S')
autocmd BufNewFile *.cpp $pu=('// author: Nguyen Tung Duong')
autocmd BufNewFile *.cpp $pu=('')
"cd D:\CP

