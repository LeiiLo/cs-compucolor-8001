; Three views, chosen with V. 0, as it starts: GLIDE, which rests and then slides on. 1: the Model 100
; version's, FOLLOW. 2: PAGES, which stands and then jumps. Only
; sideways differs, and only while nothing else has a say: in a fight with a big enemy, a scene or a
; current all three are FOLLOW. The name of a newly chosen view shows for two seconds just above the
; picture, on the left, in the screen's row 3, which is otherwise kept black. 4A has no room for this.
        .do     CHAPTER=6
        .el
VIEWNAMEFOR .eq 32               ; frames of the game: two seconds
VIEWNEAR .eq    24               ; gliding sets off when this far short of its aim,
VIEWTURNED .eq  19               ; or when he has faced a new way for so many frames,
VIEWCLOSE .eq   10               ; and rests within this of the aim. Pages turn this near an edge
VIEWNAMEAT .eq  SCREEN+484       ; row 3, column 2

ViewMode .db    0
ViewNameLeft .db 0
ViewAim .db     0                ; where he is in the view when a glide ends
ViewState .db   0                ; must follow ViewAim. 0 rests, 1 glides, more: frames until it does
ViewX   .dw     0                ; the left edge of the view, before any quake

NextView:
        xra     a
        call    ViewWrite        ; the old name goes
        lxi     h,ViewMode
        mov     a,m
        inr     a
        cpi     3
        jc      ViewKept
        xra     a
ViewKept:
        mov     m,a
        mvi     a,VIEWNAMEFOR
        sta     ViewNameLeft
        mvi     a,WHITE
ViewWrite:                       ; the view's name in ink A
        mov     b,a
        mvi     c,6              ; 6 letters to a name
        lda     ViewMode
        dcr     a                ; FOLLOW 0, PAGES 1
        jp      ViewNamedAs
        mvi     a,2              ; GLIDE, the one it starts with, is last and says so
        mvi     c,15
ViewNamedAs:
        mov     e,a
        add     a
        add     e
        add     a
        mov     e,a
        mvi     d,0
        lxi     h,ViewNames
        dad     d
        lxi     d,VIEWNAMEAT
ViewLetter:
        mov     a,m
        stax    d
        inx     h
        inx     d
        mov     a,b
        stax    d
        inx     d
        dcr     c
        jnz     ViewLetter
        ret
ViewNames:
        .db     "FOLLOW"
        .db     "PAGES "
        .db     "GLIDE (DEFAULT)"

; In place of AcrossCamera, with B = how far FOLLOW would look ahead.
ViewAcross:
        lxi     h,ViewNameLeft
        mov     a,m
        ora     a
        jz      ViewNamed
        dcr     m
        jnz     ViewNamed
        push    b
        xra     a
        call    ViewWrite        ; black on black again
        pop     b
ViewNamed:
        lda     ViewMode
        cpi     1
        jz      AcrossCamera
        lda     RivalX+1
        ora     a
        jnz     AcrossCamera
        .do     CHAPTER=1        ; in later ones what is watched has B = 0
        lda     Watched+1
        ora     a
        jnz     AcrossCamera
        .fi
        mvi     c,34             ; gliding ends with 20 more ahead than behind
        mov     a,b
        cpi     AHEAD
        jz      ViewPlain
        mvi     c,54
        cpi     -AHEAD&$ff
        jnz     AcrossCamera     ; a scene (he is not seen) or a current
ViewPlain:
        lhld    EyeX
        call    ToPixels
        xchg                     ; DE = him
        lhld    ViewX
        mov     a,e
        sub     l
        mov     b,a              ; B = where he is in the view
        mov     a,d
        sbb     h
        jnz     ViewPut          ; far off, as in a new room: the aim at once
        lda     ViewMode
        cpi     2
        mov     a,b
        jnz     ViewGlide
; Instant pages: the view stands until he nears an edge, then shows him 20 from the other one.
        cpi     VIEWCLOSE
        mvi     c,96-8-20
        jc      ViewPut
        cpi     96-8-VIEWCLOSE+1
        mvi     c,20
        jnc     ViewPut
        jmp     ViewStays
ViewGlide:
        .do     TIGHT            ; no room there: a leap far to the right slides back for a moment
        .el
        cpi     96
        jnc     ViewPut
        .fi
        sub     c
        mov     b,a              ; B = how far the view is from its aim
        lxi     h,ViewAim
        mov     a,c
        cmp     m
        mov     m,a
        inx     h                ; HL = ViewState
        jz      ViewSame
        mvi     m,VIEWTURNED+1   ; a turn: it rests, and goes after a while
ViewSame:
        mov     a,m
        cpi     2
        jc      ViewCounted
        dcr     m
ViewCounted:
        mov     a,b
        ora     a
        jp      ViewHowFar
        cma
        inr     a
ViewHowFar:
        cpi     VIEWCLOSE+1
        jc      ViewRest
        cpi     VIEWNEAR+1
        jnc     ViewStep
        mov     c,a
        mov     a,m
        dcr     a                ; 1: under way
        mov     a,c
        jnz     ViewStays
ViewStep:                        ; a quarter of the way (which is over CLOSE, so 2 at least)
        mvi     m,1
        rrc
        rrc
        ani     $3f
        mov     c,a
        lhld    ViewX
        mov     a,b
        ora     a
        mvi     b,0
        jp      ViewForward
        xra     a
        sub     c
        mov     c,a
        dcr     b
ViewForward:
        dad     b
        jmp     ClampCamera
ViewRest:
        mov     a,m
        dcr     a
        jnz     ViewStays        ; a wait after a turn goes on
        mov     m,a
ViewStays:
        lhld    ViewX
        jmp     ClampCamera
ViewPut:                         ; so that he is C from the left edge
        mov     a,e
        sub     c
        mov     l,a
        mov     a,d
        sbi     0
        mov     h,a
        jmp     ClampCamera
        .fi
