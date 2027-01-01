; The Compucolor 8001's screen with 25 lines: 80 x 25 characters from $8000, two bytes each, the
; character and its status (8001 manual p. 10). With bit 7 of the status set the character is a plot
; character: 2 x 4 blocks, bits 0-3 down the left and bits 4-7 down the right (appendix B-2). RAM for
; programs is then $9000 to $ffff, 28K (with 48 lines the screen takes 8K, and the game does not fit).
;
; The view is 96 x 64 game pixels in 48 x 16 cells, a block to a pixel: a cell is four bits of one
; column of Frame and the same four of the next. The screen itself says what it shows.
SCREEN  .eq     $8000
WHITE   .eq     $07              ; a letter: white on black
PLOTTED .eq     $87              ; and a plot character
VIEWAT  .eq     SCREEN+644       ; row 4, column 2
BARAT   .eq     SCREEN+742       ; the line beside the view: row 4, column 51

; Put the picture in Frame into the view. A cell is four lines of one column and the same four of the
; next, so a byte of each makes two cells, one above the other. The stack reads Frame, two columns at a
; pop (interrupts are off in this program), and every cell is written, changed or not: looking first
; would take longer than writing, and so would reading Frame a byte at a time.
IS2     .eq     CHAPTER=2        ; 2, 3B, 3C and 6B have the least room
IS4     .eq     CHAPTER=4
IS5A    .eq     CHAPTER=5
IS13    .eq     CHAPTER=13
TIGHT   .eq     IS2+IS4+IS5A+IS13
SENDPAIR .ma
        pop     b                ; C = the left column, B = the right
        mov     a,b              ; lines 0 to 3: the left's as they are, the right's turned to the high half
        rrc
        rrc
        rrc
        rrc
        xra     c
        ani     $f0
        xra     c
        mov     m,a
        xra     c                ; lines 4 to 7: the left's turned to the low half, the right's as they are.
        rrc                      ; A still holds what was just put down
        rrc
        rrc
        rrc
        xra     b
        stax    d
        inx     h
        inx     h
        inx     d
        inx     d
        .em
SendChanged:
        lxi     h,Frame
        shld    SendFrom+1
        lxi     h,VIEWAT
        shld    SendTo+1
        mvi     a,8
        sta     PagesLeft
PageNext:
        call    PeekKeys         ; a tick not taken in time is lost
        lxi     h,0
        dad     sp
        shld    SendSP+1
SendFrom:
        lxi     sp,Frame
SendTo: lxi     h,VIEWAT         ; the upper of the page's two rows of cells
        mov     a,l
        adi     96
        sta     SendEnd+1
        mov     a,l
        adi     160              ; and the lower, 160 bytes on
        mov     e,a
        mov     a,h
        aci     0
        mov     d,a
SendFour:
        >SENDPAIR                ; four to a turn of the loop, one in the parts that have least room
        .do     TIGHT
        .el
        >SENDPAIR
        >SENDPAIR
        >SENDPAIR
        .fi
        mov     a,l
SendEnd:
        cpi     0
        jnz     SendFour
SendSP: lxi     sp,0
        lhld    SendFrom+1
        lxi     d,STRIDE
        dad     d
        shld    SendFrom+1
        lhld    SendTo+1
        lxi     d,320
        dad     d
        shld    SendTo+1
        call    ColorPage
        lda     PagesLeft
        dcr     a
        sta     PagesLeft
        jnz     PageNext
        sta     PassRows         ; 0
        .do     CHAPTER=6
        .el
        call    NoRects          ; what was drawn is for this picture only, not for another send of it
        .fi
        ret

; The colours of page 8 - PagesLeft, whose two rows of cells were just written, if PassRows asks for
; it. HL and DE are kept. A status is written only where it changes.
ColorPage:
        lda     PassRows
        rrc
        sta     PassRows         ; after the eighth page it is as it was
        .do     CHAPTER=6
        rnc
        push    h
        push    d
        .el
        sbb     a
        mov     b,a              ; $ff if the ground's colours are asked for
        push    h
        push    d
        lda     PagesLeft
        add     a
        add     a
        cma
        adi     33               ; 4 * the page
        lxi     h,Spans
        add     l
        mov     l,a
        mov     a,h
        aci     0
        mov     h,a
        mov     d,m              ; D to E: the squares drawn on in this picture
        mvi     m,$ff
        inx     h
        mov     e,m
        mvi     m,0
        inx     h
        mov     c,m              ; and in the last, where the colour has to go again
        mov     m,d
        mov     a,c
        cmp     d
        jnc     FirstOfBoth
        mov     d,c
FirstOfBoth:
        inx     h
        mov     c,m
        mov     m,e
        mov     a,c
        cmp     e
        jc      LastOfBoth
        mov     e,c
LastOfBoth:
        mov     a,d
        inr     a
        jnz     DrawnPage        ; something is or was drawn here
        ora     b
        jz      PageDone
        call    PageAt
        call    ColorSquare
PageDone:
        pop     d
        pop     h
        ret
DrawnPage:
        mov     a,b
        ora     a
        jz      StretchOnly
        push    d                ; the ground is asked for, too: left and right of the stretch straight
        call    PageAt           ; to the screen, as on a page where nothing is drawn
        pop     b                ; B = the first square of the stretch, C = the last
        push    b
        lda     PageStop+1
        push    psw              ; where the row ends
        mov     a,b
        ora     a
        jz      NoneLeft
        add     a
        add     e
        sta     PageStop+1
        push    b
        lxi     b,160            ; a row of cells down
        call    ColorSquare
        pop     b
NoneLeft:
        pop     psw
        sta     PageStop+1
        mov     a,c              ; go over the stretch
        sub     b
        inr     a
        add     a
        add     e
        mov     e,a
        jnc     PastColors
        inr     d
PastColors:
        mov     a,c
        sub     b
        inr     a
        add     a
        add     a
        add     l
        mov     l,a
        jnc     PastScreen
        inr     h
PastScreen:
        mov     a,c
        cpi     23
        lxi     b,160
        cc      ColorSquare
        pop     d
StretchOnly:
        mov     b,d              ; the first square
        mov     a,e
        sub     b
        inr     a
        mov     c,a              ; and how many
        push    b
        call    PageAt
        pop     b
        mov     a,b
        add     a
        add     e
        mov     e,a
        jnc     ColorsThere
        inr     d
ColorsThere:
        mov     a,b
        add     a
        add     a
        mov     b,a              ; 4 bytes to a square
        add     l
        mov     l,a
        jnc     ScreenThere
        inr     h
ScreenThere:
        lda     PagesLeft
        add     a
        add     a
        add     a
        cma
        adi     76               ; the page's first line + 11
        call    DrawRow
        push    d
        lxi     d,160
        dad     d
        pop     d
        adi     4
        call    DrawRow
        jmp     PageDone
; HL = the status of this page's first cell, DE = its squares in COLORMAP, BC = a row of cells.
PageAt:
        .fi
        lda     PagesLeft
        cma
        adi     10               ; the page, and one more
        lxi     h,COLORMAP+4-56  ; square 2 is the view's first
        lxi     b,VIEWAT+1-320   ; the status of its first cell
ToPage: lxi     d,56             ; a row of squares and two rows of cells to each page
        dad     d
        xchg
        lxi     h,320
        dad     b
        mov     b,h
        mov     c,l
        xchg
        dcr     a
        jnz     ToPage
        mov     a,l
        adi     48
        sta     PageStop+1
        mov     d,h
        mov     e,l              ; DE the colours
        mov     h,b
        mov     l,c              ; HL the screen
        lxi     b,160            ; a row of cells down
        .do     CHAPTER=6
        .el
        ret
        .fi
ColorSquare:
        ldax    d
        cmp     m
        jz      SameColor
        mov     m,a              ; a square is two cells across and two down
        push    h
        dad     b
        mov     m,a
        inx     h
        inx     h
        mov     m,a
        pop     h
        inx     h
        inx     h
        mov     m,a
        inx     h
        inx     h
        jmp     NextSquare
SameColor:
        inx     h
        inx     h
        inx     h
        inx     h
NextSquare:
        inx     d
        inx     d
        mov     a,e
PageStop:
        cpi     0
        jnz     ColorSquare
        .do     CHAPTER=6
        pop     d
        pop     h
        .fi
        ret
; The screen has forgotten the view. While paused Frame holds other things, and it comes back after.
SendAgain:
        lda     Paused
        ora     a
        rnz
        jmp     SendChanged

; Blank the screen, and make the view's cells plot characters.
ClearLCD:
        lxi     h,SCREEN
        lxi     b,2000           ; 80 x 25 cells
        lxi     d,WHITE*256+32   ; a space, white on black
        call    ClearCells8001
        lxi     h,VIEWAT
        lxi     d,PLOTTED*256
ClearViewRow:
        lxi     b,48
        call    ClearCells8001
        lxi     b,160-96
        dad     b
        mov     a,h
        cpi     /VIEWAT+2560     ; past the 16th row
        jnz     ClearViewRow
        lxi     d,WHITEINK       ; rows 0 to 3 and 20 to 24 keep colours: black on black (D is 0).
        lxi     h,SCREEN         ; WHITEINK is the colour every square begins with
        lxi     b,320
        call    ClearCells8001
        lxi     h,SCREEN+3200
        lxi     b,400
        call    ClearCells8001
        dcr     a                ; A was 0: send the colours, and paint them again
        sta     PassRows
        sta     KeyStage
        .do     CHAPTER=6
        ret
        .el
        call    NoRects
        jmp     NoSpans
        .fi
; BC cells from HL on, each the byte E with the status D. A is 0 afterwards.
ClearCells8001:
        mov     m,e
        inx     h
        mov     m,d
        inx     h
        dcx     b
        mov     a,b
        ora     c
        jnz     ClearCells8001
        ret

PagesLeft .bs   1
