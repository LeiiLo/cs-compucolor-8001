; Colour. A cell of the 8001 has one colour and one background for all its blocks, so colour follows
; what is there: a tile by its attribute and the area, a creature by its kind, Quote and his shots
; their own. The colours are ours: the Model 100 has none, and these are not the original's.
;
; COLORMAP has the ground's colour for every square of 4 x 8 pixels of the view: 8 rows of 28, two
; spare columns at each side. What is drawn on it is coloured by the cell, 2 x 4 pixels, the finest the
; screen has (RECTS). TILECOLORS has each tile's. Both lie in the screen's own memory, above and below the
; view, as characters that are black on black: two bytes to a value. So they take nothing from the
; program's RAM. A row is painted again only when it may have changed, and sent with the view.
TILECOLORS .eq  SCREEN           ; rows 0 and 1: 128 values, one for each tile
COLORMAP .eq    SCREEN+3200      ; rows 20 to 22: 224 values
INK     .eq     $80              ; a plot character, and then:
RED     .eq     INK+1
GREEN   .eq     INK+2
YELLOW  .eq     INK+3
BLUE    .eq     INK+4
MAGENTA .eq     INK+5
CYAN    .eq     INK+6
WHITEINK .eq    INK+7
WATERINK .eq    INK+$26          ; cyan on blue
RECTS   .eq     SCREEN+256       ; from row 1's 49th cell: what is drawn in this picture, 4 values each, 0 ends
ROWONE  .eq     SCREEN+3680      ; row 23: a row of cells being put together, with room at both ends

; The tile colours of stage A, from the area's two colours and each tile's attribute. A is kept.
StageColors:
        push    psw
        add     a
        mov     e,a
        mvi     d,0
        lxi     h,StagePalettes
        dad     d
        mov     c,m              ; rock
        inx     h
        mov     b,m              ; what is behind
        lxi     h,TILECOLORS
        lxi     d,TileAttributes
NextTileColor:
        ldax    d
        ani     $f8
        cpi     $08              ; spikes, in air or water
        jz      TileSpiked
        cpi     $28
        jz      TileSpiked
        ldax    d
        cpi     $60              ; water, and above it the currents
        jnc     TileWet
        cpi     $40
        mov     a,b
        jc      TileHasColor
        mov     a,c
        jmp     TileHasColor
TileSpiked:
        mvi     a,RED
        jmp     TileHasColor
TileWet:
        mvi     a,WATERINK
TileHasColor:
        mov     m,a
        inx     h
        inx     h
        inx     d
        mov     a,l
        ora     a
        jnz     NextTileColor    ; 128 of them
        dcr     a
        sta     KeyStage         ; paint all
        pop     psw
        ret

; After PaintMap: the colours of the tiles under the view, into the rows of COLORMAP that need it.
; That is all of them when the view has moved by a square, else those that a sprite had last time and
; one more in turn (for a wall that opens). The rows are written by the stack, two bytes at a push,
; which takes two thirds of the time: interrupts are off in this program.
PaintColors:
        lhld    CameraX
        inx     h
        inx     h
        mov     a,l
        ani     $fc
        mov     l,a
        xchg                     ; DE = where the view is, to a square
        lda     KeyX             ; 256 pixels at once would leave the height or the room the same: never
        cmp     e
        jnz     ViewMoved
        lda     CameraY
        lxi     h,KeyY
        cmp     m
        jnz     ViewMoved
        lda     Stage
        lxi     h,KeyStage
        cmp     m
        jnz     ViewMoved
        lda     RowTurn
        rlc
        sta     RowTurn
        .do     CHAPTER=6
        lxi     h,TintedRows
        ora     m
        .fi
        jmp     PaintThese
ViewMoved:
        mov     a,e
        sta     KeyX
        lda     CameraY
        sta     KeyY
        lda     Stage
        sta     KeyStage
        mvi     a,$ff
PaintThese:
        sta     RowsToPaint
        lxi     h,PassRows
        ora     m
        mov     m,a
        .do     CHAPTER=6
        xra     a
        sta     TintedRows
        .el
        call    NoRects
        .fi
        lhld    CameraX          ; the column of the first tile's left square: 2, 1 or 0
        mov     a,l
        ani     7
        mvi     b,2
        cpi     2
        jc      HaveSquare
        dcr     b
        cpi     6
        jc      HaveSquare
        dcr     b
HaveSquare:
        dad     h                ; H = CameraX / 8
        dad     h
        dad     h
        dad     h
        dad     h
        mov     a,h
        ora     a
        rar
        mov     c,a              ; block column, and in carry which half
        mvi     a,0
        ral
        sta     OddTile
        add     a                ; the end of a row of 14 or 13 tiles: 2 * square + 56 or 52
        add     a
        cma
        adi     57
        add     b
        add     b
        mov     e,a
        mvi     d,0
        lxi     h,COLORMAP
        dad     d
        shld    RowEnd
        .do     CLIFF
        lda     MapEnds          ; where that ends all are alike
        sui     6
        cmp     c
        jnc     ColorsKept
        mov     c,a
ColorsKept:
        .fi
        lda     CameraY
        sta     ColorTileRow
        ora     a
        rar
        adi     #RowLow
        mov     l,a
        mvi     h,/RowLow
        mov     e,m
        inr     h
        mov     d,m
        mov     l,c
        mvi     h,0
        dad     d
        lxi     d,6
        dad     d                ; the last block of the row
        shld    BlockAt
        lxi     h,0
        dad     sp
        shld    KeptSP+1
        mvi     a,8
PaintColorRow:
        sta     ColorRowsLeft
        call    PeekKeys
        lda     RowsToPaint
        rrc
        sta     RowsToPaint
        jnc     NextColorRow
        lhld    RowEnd
        sphl
        lda     ColorTileRow     ; which two tables this row uses: the right halves first
        ani     1
        add     a
        adi     BLOCKS/256+1
        mov     b,a
        mvi     d,TILECOLORS/256 ; and the status of a square: black on black
        lhld    BlockAt
        lda     OddTile          ; where to stop: 7 blocks, or 6 and a half
        ora     l
        ani     1
        mov     a,l
        sui     7
        mov     e,a
        lda     OddTile
        add     e
        sta     ColorStop+1
ColorBlock:
        mov     c,m
        ldax    b
        add     a
        mov     e,a
        ldax    d
        mov     e,a
        push    d
        push    d
        dcr     b
        ldax    b
        add     a
        mov     e,a
        ldax    d
        mov     e,a
        push    d
        push    d
        inr     b
        dcx     h
        mov     a,l
ColorStop:
        cpi     0
        jnz     ColorBlock
        lda     OddTile
        ora     a
        jz      KeptSP
        mov     c,m              ; only its right half
        ldax    b
        add     a
        mov     e,a
        ldax    d
        mov     e,a
        push    d
        push    d
KeptSP: lxi     sp,0
NextColorRow:
        lhld    RowEnd
        lxi     d,56
        dad     d
        shld    RowEnd
        lxi     h,ColorTileRow
        inr     m
        mov     a,m
        rar
        jc      SameColorBlocks  ; odd: the lower half of the same blocks
        lhld    BlockAt
        lda     MapAcross
        mov     e,a
        mvi     d,0
        dad     d
        shld    BlockAt
SameColorBlocks:
        lda     ColorRowsLeft
        dcr     a
        jnz     PaintColorRow
        ret

; The colour for what is drawn next.
TintShots:
        push    psw
        mvi     a,YELLOW
        jmp     TintSet
TintQuote:
        push    psw
        mvi     a,RED
        jmp     TintSet
TintPlain:
        push    psw
        mvi     a,WHITEINK
TintSet:
        sta     CurColor
        pop     psw
        ret
; HL is at the picture of a slot, whose first byte, its kind, is 8 before. A and HL are kept.
TintKind:
        push    psw
        push    h
        lxi     d,$10000-THINGPICTURE
        dad     d
        mov     e,m
        mvi     d,0
        lxi     h,KindColors
        dad     d
        mov     a,m
        sta     CurColor
        pop     h
        pop     psw
        ret

        .do     CHAPTER=6        ; 4A has no room for the finer way: there what is drawn colours whole squares
; A picture of 8 lines is drawn: its corner is at SpriteAcross - 7 and C - 8 in the view. Give its
; colour to the squares it lies in, TintWide across and one or two down. All registers are kept.
Tint:
        push    psw
        push    h
        push    d
        push    b
        lda     SpriteAcross
        adi     3
        rrc
        rrc
        ani     $3f
        mov     e,a              ; the column in COLORMAP
        cpi     28
        jnc     TintDone
        mov     a,c
        dcr     a
        rrc
        rrc
        rrc
        ani     $1f
        mov     d,a              ; the row of its last line
        cpi     8
        cc      TintRow
        mov     a,c
        sui     8
        jc      TintDone
        rrc
        rrc
        rrc
        ani     $1f
        cmp     d
        jz      TintDone
        mov     d,a              ; and of its first
        call    TintRow
TintDone:
        pop     b
        pop     d
        pop     h
        pop     psw
        ret
; Squares of row D from column E on, and remember the row. C and DE are kept.
TintRow:
        push    b
        push    d
        lxi     h,COLORMAP-56
        lxi     b,56
        mov     a,d
        inr     a
ToRow:  dad     b
        dcr     a
        jnz     ToRow
        mov     b,a              ; 0
        mov     a,e
        add     a
        mov     c,a
        dad     b
        mvi     a,28             ; no further than the row goes
        sub     e
        mov     c,a
        lda     TintWide
        cmp     c
        jc      TintFits
        mov     a,c
TintFits:
        mov     c,a
        lda     CurColor
TintSquare:
        mov     m,a
        inx     h
        inx     h
        dcr     c
        jnz     TintSquare
        mov     e,d
        mvi     d,0
        lxi     h,RowBits
        dad     d
        mov     d,m
        lxi     h,TintedRows
        mov     a,m
        ora     d
        mov     m,a
        lxi     h,PassRows
        mov     a,m
        ora     d
        mov     m,a
        pop     d
        pop     b
        ret
RowBits:
        .db     1,2,4,8,16,32,64,128
        .el
; A picture of 8 lines is drawn: its corner is at SpriteAcross - 7 and C - 8 in the view. It is written
; down, to colour the cells it covers when the picture is sent (ColorPage), and the one or two pages it
; lies in are told which squares that takes. All registers are kept.
Tint:
        push    psw
        push    h
        push    d
        lhld    RectEnd
        mov     a,l              ; the list holds 28; what follows in row 3 is the view's name
        cpi     #RECTS+224
        jnz     ListHasRoom
        mov     a,h
        cpi     /RECTS+224
        jz      TintDone
ListHasRoom:
        mov     m,c              ; its last line + 9: never 0, which ends the list
        inx     h
        inx     h
        lda     SpriteAcross
        inr     a
        mov     m,a              ; across + 8
        mov     e,a
        inx     h
        inx     h
        lda     TintWide
        mov     m,a
        inx     h
        inx     h
        add     a
        add     a
        add     e
        dcr     a
        mov     d,a              ; its last pixel + 8
        lda     CurColor
        mov     m,a
        inx     h
        inx     h
        mvi     m,0
        shld    RectEnd
        mov     a,d              ; D and E = the first and the last square of the view, 0 to 23
        rrc
        rrc
        ani     $3f
        sui     2
        jc      TintDone         ; all of it is left of the view
        cpi     24
        jc      LastSquare
        mvi     a,23
LastSquare:
        mov     d,e
        mov     e,a
        mov     a,d
        rrc
        rrc
        ani     $3f
        sui     2
        jnc     FirstSquare
        xra     a
FirstSquare:
        mov     d,a
        mov     a,c
        sui     8
        jnc     FirstLine
        xra     a
FirstLine:
        call    MarkPage
        mov     a,c
        dcr     a
        cpi     64
        cc      MarkPage
TintDone:
        pop     d
        pop     h
        pop     psw
        ret
; Line A of the view is drawn on, in squares D to E: widen that page's stretch.
MarkPage:
        rrc
        ani     $1c              ; 4 * the page
        lxi     h,Spans
        add     l
        mov     l,a
        mov     a,h
        aci     0
        mov     h,a
        mov     a,d
        cmp     m
        jnc     FirstKept
        mov     m,a
FirstKept:
        inx     h
        mov     a,e
        cmp     m
        rc
        mov     m,a
        ret
NoRects:
        lxi     h,RECTS
        mvi     m,0
        shld    RectEnd
        ret
; Nothing is drawn anywhere: every stretch is empty, from 255 to 0.
NoSpans:
        lxi     h,Spans
        mvi     c,16
NoSpan:
        mvi     m,$ff
        inx     h
        mvi     m,0
        inx     h
        dcr     c
        jnz     NoSpan
        ret

; A row of cells with what is drawn on it, for the stretch of B / 4 squares on, C of them. A = its first
; line + 11, HL = the screen's status where the stretch begins, DE = the squares' colours there. It is
; put together in ROWONE, so that the screen never shows a wrong colour in between. All are kept.
DrawRow:
        push    psw
        push    b
        push    d
        push    h
        sta     RowLine+1
        mov     a,b
        adi     #ROWONE
        mov     l,a
        mvi     h,/ROWONE
        push    h
        mov     b,c
GroundSquare:
        ldax    d
        mov     m,a
        inx     h
        inx     h
        mov     m,a
        inx     h
        inx     h
        inx     d
        inx     d
        dcr     b
        jnz     GroundSquare
        push    b
        call    OverRects
        pop     b
        pop     h
        pop     d                ; the screen
        push    d
        mov     b,c              ; squares, two cells to each
CopyCell:
        mov     a,m
        stax    d
        inx     h
        inx     h
        inx     d
        inx     d
        mov     a,m
        stax    d
        inx     h
        inx     h
        inx     d
        inx     d
        dcr     b
        jnz     CopyCell
        pop     h
        pop     d
        pop     b
        pop     psw
        ret

; Lay over ROWONE what was drawn on this row of cells, the last drawn on top. A cell is a picture's if
; it has any of the picture's lines, but for its last line alone: below that lies the ground, whose
; colour three lines of the cell would lose.
OverRects:
        lxi     h,RECTS
OverRect:
        mov     a,m
        ora     a
        rz
RowLine:
        mvi     a,0
        sub     m
        cpi     10
        jc      OnThisRow
        lxi     d,8
        dad     d
        jmp     OverRect
OnThisRow:
        inx     h
        inx     h
        mov     d,m              ; across + 8
        mov     a,d
        ani     $fe
        sui     8
        mov     e,a              ; where it begins in the row, two bytes to a cell, -8 and up
        inx     h
        inx     h
        mov     a,d
        ani     1
        mov     d,a
        mov     a,m
        add     a
        add     d
        mov     b,a              ; its cells: one more if it begins in the middle of one
        inx     h
        inx     h
        mov     c,m              ; its colour
        inx     h
        inx     h
        push    h
        mov     a,e
        rlc
        sbb     a
        mov     d,a
        lxi     h,ROWONE
        dad     d                ; what is left or right of the view lands in unused memory
        mov     a,c
FillCell:
        mov     m,a
        inx     h
        inx     h
        dcr     b
        jnz     FillCell
        pop     h
        jmp     OverRect
        .fi

; All of the view in one colour, for the map. The title has one to each row.
MapColors:
        push    d
        push    h
        push    b
        lxi     h,COLORMAP
        lxi     b,1*256+224      ; one row of all of them
        mvi     a,GREEN
        jmp     FillRowColor
TitleColors:
        push    d
        push    h
        lxi     d,TitleRowColors
        push    b
        lxi     h,COLORMAP
        mvi     b,8
NextRowColor:
        ldax    d
        inx     d
        mvi     c,28
FillRowColor:
        mov     m,a
        inx     h
        inx     h
        dcr     c
        jnz     FillRowColor
        dcr     b
        jnz     NextRowColor
        mvi     a,$ff
        sta     PassRows
        sta     KeyStage         ; and the tiles' colours again after
        pop     b
        pop     h
        pop     d
        ret
TitleRowColors:
        .db     CYAN,CYAN,CYAN,WHITEINK,WHITEINK,YELLOW,YELLOW,RED

; The panel's lines: the place, who talks, life, the gun (two), air or a boss (two), and the last.
; The one who talks is set as they begin, and so is the colour of what they say.
LineColors:
        .db     2,7,1,6,6,5,5,7
TalkInk .db     7

; HL is at the name of who talks. After its 0 is the colour they are drawn in: the name and what they
; say get it. HL is kept. See export8001.py.
SpeakerColor:
        push    h
ToNameEnd:
        mov     a,m
        inx     h
        ora     a
        jnz     ToNameEnd
        mov     a,m
        sta     LineColors+1
        sta     TalkInk
        pop     h
        ret

RectEnd .bs     2
        .do     CHAPTER=6
        .el
Spans   .bs     32               ; for each page: first and last square drawn on now, and in the last picture
        .fi
KeyX    .bs     1                ; where the view was when all rows were last painted
KeyY    .bs     1
KeyStage .bs    1
PassRows .bs    1                ; the rows to be sent, a bit to each, row 0 lowest
TintedRows .bs  1                ; those a sprite has coloured since PaintColors
RowsToPaint .bs 1
RowTurn .db     1
RowEnd  .bs     2
BlockAt .bs     2
OddTile .bs     1
ColorTileRow .bs 1
ColorRowsLeft .bs 1
CurColor .bs    1
TintWide .db    2                ; squares across: 2 for a picture of 8 columns
