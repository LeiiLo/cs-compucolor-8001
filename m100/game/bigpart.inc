; The parts of a Core, which are too large for pictures of things: they are drawn into the view before everything else.

; DE = the place across, and HL the one down, of the thing in slot HL.
PlaceIn:
        inx     h
        inx     h
        mov     e,m
        inx     h
        mov     d,m
        inx     h
        mov     a,m
        inx     h
        mov     h,m
        mov     l,a
        ret
; HL = where page A of the view begins.
PageOfView:
        mov     l,a
        add     a
        add     l
        add     a
        add     a
        add     l                ; 13 times that
        mov     l,a
        mvi     h,0
        dad     h
        dad     h
        dad     h
        lxi     d,Frame
        dad     d
        ret
AddToHL:
        add     l
        mov     l,a
        rnc
        inr     h
        ret

; The next part begins A dots above the place HL. A byte of its picture is spread over two pages: it is turned round, and each of them takes
; its lines of it. No room with a Core has more than 32 rows, and none of its parts is ever above the first.
PartDown:
        mov     b,a
        push    b
        call    ToPixels
        pop     b
        mov     a,l
        sub     b
        .do     UNDEAD           ; it goes up and down by whole pages: that is a third of the work
        adi     4
        .el
        mov     b,a
        .fi
        rrc
        rrc
        rrc
        ani     31
        lxi     h,CameraY
        sub     m
        .do     UNDEAD
        ani     31
        .fi
        sta     PartTop
        .do     UNDEAD
        ret
        .el
        mov     a,b
        ani     7
        mov     c,a
        mvi     a,$ff
        jz      KnowMask
        mov     b,c
KnowMask1:
        add     a
        dcr     b
        jnz     KnowMask1
KnowMask:
        sta     PartMask
        mvi     b,$07            ; RLC
        mov     a,c
        cpi     5
        jc      TurnsLeft
        mvi     a,8
        sub     c
        mov     c,a
        mvi     b,$0f            ; RRC
TurnsLeft:
        lxi     h,TurnsA
        call    SetTurns
        lxi     h,TurnsB
        call    SetTurns
        lxi     h,TurnsC
SetTurns:
        push    b
        mvi     e,4
SetTurn:
        mov     a,c
        ora     a
        jz      TurnsEnough
        dcr     c
        mov     a,b
TurnsEnough:
        mov     m,a
        inx     h
        dcr     e
        jnz     SetTurn
        pop     b
        ret
        .fi

; Draw B rows of the picture at HL, A bytes each: a column has one, or two if there are more than its columns: what is not seen through, and
; the picture.
DrawPart:
        sta     PartBy
        lda     PartCount
        ora     a
        rz
NextPartRow:
        push    b
        push    h
        .do     UNDEAD
        .el
        lda     PartMask
        .fi
        call    PartLines
        .do     UNDEAD           ; a small core can be half above the room
        lda     PartTop
        inr     a
        ani     31
        sta     PartTop
        .el
        lxi     h,PartTop
        inr     m
        pop     h
        push    h
        lda     PartMask
        cma
        ora     a
        cnz     PartLines
        .fi
        pop     h
        lda     PartBy
        call    AddToHL
        pop     b
        dcr     b
        jnz     NextPartRow
        ret
; The lines A of the row at HL come into page PartTop.
PartLines:
        .do     UNDEAD
        .el
        sta     LinesA+1
        sta     LinesB+1
        sta     LinesC+1
        .fi
        lda     PartTop
        cpi     8
        rnc
        push    h
        call    PageOfView
        lda     PartAt
        call    AddToHL
        xchg
        pop     h
        lda     PartCount
        mov     c,a
        lda     PartWide
        mov     b,a
        lda     PartBy
        cmp     b
        lda     PartFirst
        jnz     PartHides
        call    AddToHL
NextOver1:
        .do     UNDEAD
        ldax    d
        ora     m
        stax    d
        .el
        mov     a,m
        ora     a
        jz      NothingOver
TurnsA: rlc
        rlc
        rlc
        rlc
LinesA: ani     0
        mov     b,a
        ldax    d
        ora     b
        stax    d
NothingOver:
        .fi
        inx     h
        inx     d
        dcr     c
        jnz     NextOver1
        ret
PartHides:
        add     a
        call    AddToHL
NextHidden:
        .do     UNDEAD
        mov     a,m
        inx     h
        cma
        mov     b,a
        ldax    d
        ana     b
        ora     m
        inx     h
        .el
        mov     a,m
        inx     h
TurnsB: rlc
        rlc
        rlc
        rlc
LinesB: ani     0
        cma
        mov     b,a
        ldax    d
        ana     b
        mov     b,a
        mov     a,m
        inx     h
TurnsC: rlc
        rlc
        rlc
        rlc
LinesC: ani     0
        ora     b
        .fi
        stax    d
        inx     d
        dcr     c
        jnz     NextHidden
        ret
