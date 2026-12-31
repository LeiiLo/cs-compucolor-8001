; Curly flies along behind him, or above or below him if he looks up or down. Then she points there, and shoots each time that he does.
; Picture 0: across, 1: up, 2: down.
HERSHOTS2 .eq   2                ; at a time
ActCurly:
        lxi     h,Keys
        mov     a,m
        add     a
        mvi     b,2              ; B = where she points
        lxi     d,8*32           ; DE = how much lower than he
        jm      SheLooksUp
        mvi     b,0
        lda     Touching
        ani     STANDING
        jnz     FliesBehind
        mov     a,m
        ral
        jnc     FliesBehind
        inr     b                ; down in the air: she is above him, and points up
        lxi     d,-8*32
        jmp     FliesUpright
SheLooksUp:
        lda     Touching
        ani     STANDING
        jz      FliesUpright
        dcr     b
        lxi     d,-10*32
FliesUpright:
        lxi     h,0
        jmp     KnowHerPlace
FliesBehind:
        lxi     d,-3*32
        lda     Facing
        ora     a
        lxi     h,-7*32
        jz      KnowHerPlace
        lxi     h,7*32
KnowHerPlace:
        push    b
        push    d
        xchg
        lhld    SelfX
        dad     d
        xchg
        lxi     h,MyX
        call    HalvesTheWay
        pop     d
        lhld    SelfY
        dad     d
        xchg
        lxi     h,MyY
        call    HalvesTheWay
        lda     Facing
        xri     2
        call    FaceRight
        pop     b
        mov     a,b
        push    b
        call    ShowPicture
        pop     b
        .do     ORB
        lda     HerKeys
        .el
        lda     Pressed
        .fi
        ani     FIRE
        rz
        lda     Hidden
        lxi     h,NoControl
        ora     m
        rnz
        lxi     h,MOSTSHOTS-HERSHOTS2*SHOTSIZE+Shots
        mov     a,m
        ora     a
        jz      SheShoots
        lxi     h,MOSTSHOTS-1*SHOTSIZE+Shots
        mov     a,m
        ora     a
        rnz
SheShoots:
        mvi     m,22
        inx     h
        dcr     b
        mvi     a,1
        jz      ShootsThere
        mvi     a,3
        jp      ShootsThere
        lda     Facing
        xri     2
ShootsThere:
        mov     m,a
        inx     h
        mvi     m,ISNEMESIS+ANOTHER+ANOTHER+ANOTHER+1
        inx     h
        xchg
        lxi     h,MyX
        mvi     b,4
        call    CopiesSoMany
        xra     a
        stax    d                ; SHOTSPARK
        inr     a
        sta     AnyShots
        mvi     a,SND117
        ret
; The place at HL goes by half the way that is left to DE in each tick: an eighth of it is left after this frame.
HalvesTheWay:
        push    h
        mov     a,m
        sub     e
        mov     c,a
        inx     h
        mov     a,m
        sbb     d
        mov     b,a
        mvi     l,3
HalvesAgain:
        mov     a,b
        ral
        mov     a,b
        rar
        mov     b,a
        mov     a,c
        rar
        mov     c,a
        dcr     l
        jnz     HalvesAgain
        mov     h,b
        mov     l,c
        dad     d
        xchg
        pop     h
        mov     m,e
        inx     h
        mov     m,d
        ret
CopiesSoMany:
        mov     a,m
        stax    d
        inx     h
        inx     d
        dcr     b
        jnz     CopiesSoMany
        ret
