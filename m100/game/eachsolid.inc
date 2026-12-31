; After each of his ticks: first all go on, and then all hold him.
HoldsHim:
        lda     SolidCount
        ora     a
        rz
        call    PlaceSelf
        .do     ORB              ; at first nobody stands on anything
        lxi     h,0
        shld    StandsOn
        .el
        lxi     h,SolidGoes
        call    EachSolid
        .fi
        lxi     h,SolidHolds
        call    EachSolid
        lda     Touching
        sta     TouchedLast
        ret
EachSolid:
        shld    SolidDoes+1
        lda     SolidCount       ; from the last one on, which is the rocket: the original's holds him before the presses touch him
        mov     b,a
        add     a
        mov     e,a
        mvi     d,0
        lxi     h,Solids
        dad     d
NextSolid:
        push    b
        dcx     h
        mov     d,m
        dcx     h
        mov     e,m
        push    h
        xchg
        shld    SolidAt
SolidDoes:
        .do     ORB
        call    SolidHolds
        .el
        call    SolidGoes
        .fi
        pop     h
        pop     b
        dcr     b
        jnz     NextSolid
        ret
