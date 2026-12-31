; Rock that comes down: on the Balcony, and in the Sanctuary. What sends it is in fall.inc and hell.inc.
; A block, large or small. 0: it falls, 2: it has met the floor and falls through that. What is above row 8 of the whole room does not stop it.
BLOCKFALLS .eq  90
BLOCKGAINS .eq  10
ActBlock:
        call    PeekKeys         ; there can be twenty
        lxi     h,MyYM
        mov     a,m
        adi     BLOCKGAINS
        jm      BlockHasSpeed
        cpi     BLOCKFALLS
        jc      BlockHasSpeed
        mvi     a,BLOCKFALLS
BlockHasSpeed:
        mov     m,a
        lda     MapHeight
        adi     2
        add     a
        mov     b,a
        lda     MyY+1
        ora     a
        jm      BlockIsHigh
        cmp     b
        jnc     RemoveMe         ; right of the Balcony there is no floor
        lda     MyAct
        ora     a
        jnz     BlockIsHigh
        lda     MyY+1
        cpi     8*2
        jnc     BlockIsLow
        .do     FALLING
        lda     Stage
        cpi     STAGEBLCNY26     ; the three pieces from there on begin with row 0
        jnc     BlockIsHigh
        .el
        jmp     BlockIsHigh
        .fi
BlockIsLow:
        call    MoveMe
        ani     FLOOR
        jz      BlockHarms
        mvi     a,2
        sta     MyAct
        call    ShakeHouse
        lhld    MyY
        push    h
        lxi     d,16*32
        dad     d
        shld    MyY
        mvi     b,4
BlockSmokes:
        push    b
        call    SmokeHere
        pop     b
        dcr     b
        jnz     BlockSmokes
        pop     h
        shld    MyY
        mvi     a,-26&$ff
        sta     MyYM
        jmp     BlockHarms
BlockIsHigh:
        call    Drift
; It hurts who is lower than its middle.
BlockHarms:
        lhld    SelfY
        xchg
        lhld    MyY
        call    Subtract
        mov     a,h
        ral
        rnc
        call    Touches
        mvi     a,10
        jc      HarmHim
        ret
