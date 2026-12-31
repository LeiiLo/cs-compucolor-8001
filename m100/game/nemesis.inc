; The Nemesis, which he can have for the Blade. It is in the fourth place then, and flag 1372 says so. Two shots at a time, in the slots of
; the gun: steps left and 1; way; ISNEMESIS with the level, and ANOTHER for each hit that it has left; its place. The first two levels are
; bolts that go as fast as those of the gun, the third is a rubber duck and a third as fast.
ISNEMESIS .eq   $30
DUCKSTEPS .eq   9

; NZ if he has it. Changes only A.
HasNemesis:
        mvi     a,FLAG1372
        jmp     Owns

; From ShootBlade: C = level.
ShootNemesis:
        lxi     h,Shots
        mov     a,m
        ora     a
        jz      NemesisIsFree
        lxi     h,Shots+SHOTSIZE
        mov     a,m
        ora     a
        rnz
NemesisIsFree:
        call    FreeShot         ; as the gun does. Then HL = its SHOTSPARK, B = its way. This one begins half a tile or a whole one further
        dcx     h
        mov     a,b
        rrc
        mov     a,b
        lxi     d,-4             ; from the place down to the level
        jc      NemesisUpright
        dcx     h
        dcx     h
        lxi     d,-2
        add     a
NemesisUpright:
        sui     2
        add     m
        mov     m,a
        dad     d
        push    h
        mov     a,c
        add     a
        add     c
        mov     e,a
        mvi     d,0
        lxi     h,NemesisShots-3
        dad     d
        xchg
        pop     h
        ldax    d
        mov     m,a
        dcx     h
        dcx     h
        inx     d
        ldax    d
        mov     m,a
        inx     d
        ldax    d
        ret
NemesisShots .db ISNEMESIS+ANOTHER+ANOTHER+ANOTHER+1,22,SND101
        .db     ISNEMESIS+ANOTHER+2,22,SND32
        .db     ISNEMESIS+3,DUCKSTEPS,SND105

; From FlyBlade, with the level in A.
FlyNemesis:
        ani     3
        cpi     3
        mvi     a,STEPS
        jnz     NextStep
        lda     ThisShot         ; the duck goes a step a frame, and two in its first
        cpi     DUCKSTEPS
        cmc
        mvi     a,1
        aci     0
        jmp     NextStep
; From BladeReach.
NemesisReach:
        ani     3
        lxi     b,4*256+4
        dcr     a
        jz      GoesAcross
        lxi     b,2*256+2
        jmp     GoesAcross
; From BladeHits, with it in B, too: 4 of its life for each step in which it is there, four times or twice, or 1 once.
NemesisHits:
        lxi     h,EndShot
        ani     3
        cpi     3
        mvi     c,1
        jz      BladeHarms
        mvi     c,4
        mov     a,b
        sui     ANOTHER
        cpi     ISNEMESIS
        jc      BladeHarms
        sta     ShotLevel
        lxi     h,JustReturns
        jmp     BladeHarms

; From DrawBlade, with HL at its level.
DrawNemesis:
        ani     3
        mov     b,a
        dcx     h
        mov     c,m              ; its way
        inx     h
        push    h
        push    b
        cpi     3
        jnz     DrawsHead
        mov     a,c
        ani     2
        add     a
        add     a
        sta     Mirror           ; the duck looks where it goes
        mov     a,b
DrawsHead:
        lxi     d,NemesisPictures-8
        call    TakesPicture
        pop     b
        pop     h
        mov     a,b
        cpi     3
        jz      NemesisDrawn
        lda     FrameCount       ; the tail lies the other way round every frame
        ani     1
        add     a
        add     a
        add     a
        sta     Mirror
        push    h
        lxi     d,2              ; from the level up to the place
        mov     a,c
        ani     1
        mvi     b,4
        jz      TailAcross
        mvi     e,4
        inr     b
TailAcross:
        dad     d
        mov     a,c
        ani     2
        add     a
        cma
        adi     3                ; 2 for 0, -2 for 2
        mov     c,a
        add     m                ; it is a tile behind for as long as that takes
        mov     m,a
        xthl
        mov     a,b
        push    b
        lxi     d,NemesisPictures-8
        call    TakesPicture
        pop     b
        pop     h
        mov     a,m
        sub     c
        mov     m,a
NemesisDrawn:
        xra     a
        sta     Mirror
        ret
; Two heads, the duck, the tail across and upright.
NemesisPictures:
        .db     $18,$7c,$3e,$7e,$7c,$3e,$18,$08
        .db     $00,$10,$38,$3c,$1c,$18,$08,$00
        .db     $04,$36,$7d,$7f,$77,$70,$30,$18
        .db     $08,$10,$20,$10,$08,$04,$08,$10
        .db     $00,$00,$20,$51,$8a,$04,$00,$00
NemesisText .az "Nemesis, level "

        .in     game/smoke.inc
