; Curly on his back: 3 pixels of the original behind him and 4 above.
ActOnRope:
        .do     RIVER
        lda     MyAct            ; 10: the current takes her
        ora     a
        jnz     DriftsAway
        .fi
        lhld    SelfY
        lxi     d,-128
        dad     d
        shld    MyY
        lda     Facing
        ora     a
        lxi     d,96
        mvi     a,0
        jnz     HeLooksLeft
        lxi     d,-96
        inr     a
HeLooksLeft:
        push    d
        call    FaceRight
        pop     d
        lhld    SelfX
        dad     d
        shld    MyX
        xra     a
        jmp     ShowPicture
        .do     RIVER
; Along, and up to 4 tiles below the top, about which she bobs.
DriftsAway:
        lxi     h,MyY
        lxi     d,6
        lda     MyY+1
        cpi     4*2
        jc      BobsDown
        lxi     d,-6
BobsDown:
        call    GoesBy
        lxi     h,MyX
        lxi     d,13
; The place at HL goes on by DE.
GoesBy:
        push    h
        xchg
        jmp     GoesOnBy
        .fi
