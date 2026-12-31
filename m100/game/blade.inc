; King's Blade, in part C. One stroke at a time is in the first slot of the shots: how many half tiles it has left and 1; its way; ISBLADE
; with its level, and ANOTHER for each hit that the second level has left; its place. It goes 8 half tiles in 5 frames, and through walls.
; The stroke of the third is King himself. Whom he meets he strikes at from all sides: then the way is BURSTS, the first byte the
; frames that are left, and the last one how far the place is off that one, in half tiles down and across, and $88.
ISBLADE .eq     $10
ANOTHER .eq     4
STRIKESFOR .eq  16               ; and 1: 50 ticks

; C = level.
ShootBlade:
        .do     HASPIECES
        call    HasNemesis
        jnz     ShootNemesis
        .fi
        lxi     h,Shots
        mov     a,m
        ora     a
        rnz
        mvi     a,192            ; to the nearest half tile
        sta     GunTime
        call    FreeShot         ; as the gun does. Then HL = its SHOTSPARK, B = its way
        mvi     a,SND34
        dcx     h
        dcx     h
        mov     a,b
        dcr     a
        mvi     a,-48&$ff        ; 6 pixels above him, or 4 below him if it goes up
        jnz     KnowHeight
        mvi     a,32
KnowHeight:
        call    AddSmall
        dcx     h
        dcx     h
        mov     a,b
        rrc
        jc      IsUpright
        mvi     a,-32&$ff        ; and 6 behind him
        call    HisWay
        call    AddSmall
IsUpright:
        dcx     h
        xchg
        mov     l,c
        mvi     h,0
        dad     h
        lxi     b,Strokes-2
        dad     b
        mov     a,m
        stax    d
        dcx     d
        dcx     d
        inx     h
        mov     a,m
        stax    d
        ret
Strokes .db     ISBLADE+1,16
        .db     ISBLADE+ANOTHER+ANOTHER+2,10
        .db     ISBLADE+3,13

; From FlyShot, with the shot in ThisShot.
FlyBlade:
        .do     HASPIECES
        cpi     ISNEMESIS
        jnc     FlyNemesis
        .fi
        .do     OUTER
        cpi     ISBEAM
        jnc     FlyBeam
        .fi
        lda     ShotWay
        cpi     BURSTS
        jz      StrikesAbout
        lxi     h,GunTime        ; nobody else needs that now
        mvi     a,154            ; three frames in five it is two half tiles
        add     m
        mov     m,a
        mvi     a,1
        aci     0
        jmp     NextStep
StrikesAbout:
        lxi     h,ThisShot
        dcr     m
        jz      Spent
        call    Random
        mov     c,a
        lxi     h,ThisShot+SHOTSPARK
        mov     b,m
        mov     m,a
        lxi     h,ShotX+1
        call    Elsewhere
        lxi     h,ShotY+1
        call    Elsewhere
        call    HitThings
        jmp     ShotFlown
; The half tiles at HL go from where the low half of B put them to where that of C does. Then the other halves of both are the low ones.
Elsewhere:
        mvi     d,15
        mov     a,b
        ana     d
        mov     e,a
        mov     a,c
        ana     d
        sub     e
        add     m
        mov     m,a
        mov     a,b
        rrc
        rrc
        rrc
        rrc
        mov     b,a
        mov     a,c
        rrc
        rrc
        rrc
        rrc
        mov     c,a
        ret

; From HitThings, with its level and what goes with that in A: how far it reaches.
BladeReach:
        .do     HASPIECES
        cpi     ISNEMESIS
        jnc     NemesisReach
        .fi
        .do     OUTER
        cpi     ISBEAM
        jnc     BeamReach
        .fi
        ani     3
        lxi     b,8*256+8
        dcr     a
        jz      GoesAcross
        lxi     b,10*256+10
        dcr     a
        jz      GoesAcross
        lda     ShotWay
        cpi     BURSTS
        lxi     b,8*256+8
        jz      GoesAcross
        lxi     b,12*256+12      ; he strikes about him on his way
        jmp     GoesAcross
; Me loses 15 of its life, or 6 three times, to Me or to another, or 12, and 6 whenever King's place is where it is.
BladeHits:
        mov     b,a
        .do     HASPIECES
        cpi     ISNEMESIS
        jnc     NemesisHits
        .fi
        ani     3
        dcr     a
        mvi     c,15
        lxi     h,EndShot
        jz      BladeHarms
        mvi     c,6
        dcr     a
        jz      ThreeTimes
        lxi     h,JustReturns
        lda     ShotWay
        cpi     BURSTS
        jz      BladeHarms
        mvi     c,12
        push    h
        lxi     h,BURSTS*256+STRIKESFOR+1
        shld    ThisShot
        mvi     a,$88
        sta     ThisShot+SHOTSPARK
        mvi     a,1              ; it goes no further in this frame
        sta     StepsLeft
        jmp     HarmMe
ThreeTimes:
        mov     a,b
        sui     ANOTHER
        cpi     ISBLADE
        jc      BladeHarms
        sta     ShotLevel
        lxi     h,HitThings
BladeHarms:
        push    h
        jmp     HarmMe
JustReturns:
        ret

; From DrawShot, with HL at its level.
DrawBlade:
        mov     a,m
        .do     HASPIECES
        cpi     ISNEMESIS
        jnc     DrawNemesis
        .fi
        .do     OUTER
        cpi     ISBEAM
        jnc     DrawBeam
        .fi
        ani     3
        cpi     3
        jz      DrawKing
        add     a
        add     a
        mov     b,a
        lda     FrameCount
        ani     3
        ora     b                ; 4 to 7, or 8 to 11
        lxi     d,BladePictures-32
        jmp     HaveBlade
DrawKing:
        dcx     h
        mov     a,m
        inx     h
        cpi     BURSTS
        mvi     a,8
        lxi     d,BladePictures
        jz      HaveBlade
        dcx     h
        mov     a,m
        inx     h
        ora     a
        mvi     a,FACESRIGHT/2
        jnz     KnowMirror
        sta     Mirror           ; to the left
KnowMirror:
        lda     KIND61*KINDSIZE+KindTable+2 ; as he stands there, his first picture
        lxi     d,ThingPictures-8
        call    TakesPicture
        xra     a
        sta     Mirror
        ret
HaveBlade:
        jmp     TakesPicture

BladePictures:
        .db     $80,$40,$20,$10,$08,$05,$02,$05
        .db     $00,$00,$04,$7e,$04,$00,$00,$00
        .db     $05,$02,$05,$08,$10,$20,$40,$80
        .db     $10,$10,$10,$10,$10,$38,$10,$00
        .db     $c0,$60,$38,$1c,$0e,$07,$03,$01
        .db     $18,$18,$18,$18,$18,$18,$18,$18
        .db     $03,$06,$1c,$38,$70,$e0,$c0,$80
        .db     $00,$00,$00,$ff,$ff,$00,$00,$00
        .db     $01,$02,$06,$0c,$18,$30,$40,$80
BladeText .az   "Blade, level "
