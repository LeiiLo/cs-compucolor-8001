; What is hard on all sides holds him up, stops him, or pushes him aside, by the original's rules. SolidAt = its slot.

; HL = how far his place at HL is from that of SolidAt, BC in its slot. Carry if his is less.
Apart:
        mov     e,m
        inx     h
        mov     d,m
        lhld    SolidAt
        dad     b
        mov     a,e
        sub     m
        mov     e,a
        inx     h
        mov     a,d
        sbb     m
        mov     d,a
        xchg
        rnc
        call    Negate
        stc
        ret

; Carry if HL is less than A pixels.
IsLess:
        push    h
        mov     l,a
        call    ToUnits
        pop     d
        mov     a,e
        sub     l
        mov     a,d
        sbb     h
        ret

; SolidAt is hard on all sides: B = how far it reaches across, D up, E down, in pixels, and HL = its speed down. Carry if it touches him.
HardHolds:
        shld    SolidYM
        xchg
        shld    SolidDown        ; and SolidUp
        mov     a,b
        sta     SolidAcross
        lxi     b,THINGX
        lxi     h,SelfX
        call    Apart
        sbb     a
        sta     IsLeft
        shld    FarAcross
        lda     SolidAcross
        adi     5
        call    IsLess
        rnc
        lxi     b,THINGY
        lxi     h,SelfY
        call    Apart
        sbb     a
        sta     IsHigher
        shld    FarDown
        lda     SolidDown
        jz      HeIsUnder
        lda     SolidUp
HeIsUnder:
        adi     8
        call    IsLess
        rnc
; Beside it or not: it depends on which corner of it he is nearer to.
        lhld    FarAcross
        lda     SolidUp
        call    Multiply
        push    h
        lhld    FarDown
        lda     SolidAcross
        call    Multiply
        pop     d
        mov     a,e
        sub     l
        mov     a,d
        sbb     h
        jnc     HeIsBeside
        lhld    FarDown
        lda     IsHigher
        ora     a
        jnz     HeIsOnTop
        mvi     a,8
        call    IsLess
        cmc
        rnc                      ; his head is above its middle
        lhld    SolidYM
        xchg
        lhld    PlayerYM
        call    Subtract
        ral
        jnc     StopsHead
        lda     Touching         ; the original's pushes him through the floor
        ani     FLOOR
        stc
        rnz
        lda     SolidDown
        adi     9
        call    BesideIt
        jmp     HasStopped
StopsHead:
        lda     PlayerYM+1
        ora     a
        lxi     h,0
        jp      HeadStopped
HasStopped:
        lhld    SolidYM          ; which is 0 if it stops his head
        shld    PlayerYM
HeadStopped:
        mvi     b,CEILING
        jmp     TouchesThat
HeIsOnTop:
        mvi     a,5
        call    IsLess
        cmc
        rnc                      ; his feet are below its middle
        lda     Touching
        ani     FLOOR
        rnz
        lhld    PlayerYM
        xchg
        lhld    SolidYM
        call    Subtract
        ral
        rnc                      ; he jumps
        lda     SolidUp
        adi     7
        cma
        inr     a
        call    BesideIt
        lhld    SolidYM
        shld    PlayerYM
        mvi     b,FLOOR
TouchesThat:
        lxi     h,Touching
        mov     a,m
        ora     b
        mov     m,a
        stc
        ret
HeIsBeside:
        lhld    FarAcross
        mvi     a,5
        call    IsLess
        cmc
        rnc
        lda     IsLeft
        ora     a
        lda     SolidAcross
        jz      ShovesRight
        cma
        sui     4                ; and one for the sign
ShovesRight:
        jnz     HasSide
        adi     5
HasSide:
        push    psw
        lxi     b,THINGX
        call    PlaceBeside
        shld    SelfX
        call    InTiles
        sta     TileX
        shld    OffsetX
        pop     psw
        ral                      ; he goes no further to it
        sbb     a
        mov     b,a
        lda     PlayerXM+1
        xra     b
        ral
        jnc     HeGoesAway
        lxi     h,0
        shld    PlayerXM
HeGoesAway:
        stc
        ret

; He is A pixels below SolidAt's middle.
BesideIt:
        lxi     b,THINGY
        call    PlaceBeside
        shld    SelfY
        call    InTiles
        sta     TileY
        shld    OffsetY
        ret
; HL = A pixels, with a sign, from the place BC in SolidAt's slot.
PlaceBeside:
        mov     l,a
        ral
        sbb     a
        mov     h,a
        dad     h
        dad     h
        dad     h
        dad     h
        dad     h
        xchg
        lhld    SolidAt
        dad     b
; HL = the word at HL, and DE more.
PlusDE:
        mov     a,m
        inx     h
        mov     h,m
        mov     l,a
        dad     d
        ret
; A = the tile of the place HL, and HL = where in it, in his units.
InTiles:
        mov     a,h
        ora     a
        rar
        push    psw
        mov     a,h
        ani     1
        mov     h,a
        dad     h
        dad     h
        dad     h
        dad     h
        pop     psw
        ret
; HL = HL times A.
Multiply:
        xchg
        lxi     h,0
MultiplyNext:
        dad     d
        dcr     a
        jnz     MultiplyNext
        ret
