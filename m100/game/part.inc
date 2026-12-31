; A part of A columns, whose middle is at the place HL, from now on. What of it is in the view: PartCount columns from PartAt on, and
; PartFirst is the one of the picture that comes there.
PlacePart:
        sta     PartWide
        call    ToPixels
        xchg
        lhld    CameraX
        xchg
        call    Subtract
        lda     PartWide
        mov     c,a
        ora     a
        rar
        cma
        adi     5                ; the middle of a tile is 4 to the right
        mov     e,a
        ral
        sbb     a
        mov     d,a
        dad     d
        mvi     b,0
        mov     a,h
        ora     a
        jz      PartInside
        inr     a
        jnz     PartUnseen
        mov     a,l
        cma
        inr     a
        jz      PartUnseen
        mov     b,a
        mov     a,c
        sub     b
        jc      PartUnseen
        mov     c,a
        mvi     l,0
        jmp     PartSeen
PartInside:
        mvi     a,96
        sub     l
        jc      PartUnseen
        cmp     c
        jnc     PartSeen
        mov     c,a
PartSeen:
        mov     a,l
        sta     PartAt
        .do     GIANT            ; the Core never turns round
        lda     PartStep
        sta     PartStepA
        sta     PartStepB
        cpi     TAKENASIS
        mov     a,b
        jz      GiantKnowFirst
        lda     PartWide
        dcr     a
        sub     b
GiantKnowFirst:
        .el
        mov     a,b
        .fi
        sta     PartFirst
        mov     a,c
        sta     PartCount
        ret
PartUnseen:
        xra     a
        sta     PartCount
        ret

