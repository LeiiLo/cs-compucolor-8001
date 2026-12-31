; The Missile Launcher, from chapter 2 on. A missile is a shot, with other things in its slot:
; how many frames it has left; its way, or BURSTS; $80 with its level times 32 and how much
; faster it gets every frame; its place; its speed, in 1/128 of a tile a frame, which takes
; the place of the spark. A burst has as much left as it still takes from whoever is near.
BURSTS  .eq     4
SHOTSPEED .eq   7
FASTEST .eq     128              ; 16 pixels a frame
GAINS   .eq     20               ; at levels 1 and 2, and the last of three
GAINSLESS .eq   10               ; the first two of three

; A or S: the other weapon. The two change places, so that GunLevel and GunEnergy are always
; those of the one in his hand. From chapter 3 on there are three, and they go round: GunLevel,
; ShellLevel and FireLevel are of the one in his hand, the next and the one after that.
; The Blade is the fourth, after the Fireball. As long as it is in his hand the Fireball's are where the Blade's were, and the others stay.
ChangeWeapon:
        lda     ChangesNow
        ora     a
        rz
        .do     CHAPTER>2
        rrc
        mvi     b,1              ; S: on to the next
        jnc     KnowTurns
        inr     b                ; A: on by two, which is back by one
        .do     HASBLADE
        lda     BladeLevel       ; or by three if he has the Blade. Or it is that of the Fireball, and the Blade is in his hand
        mov     c,a
        lda     Armed
        sui     3
        jz      BackByThree
        mov     a,c
        ora     a
        jz      KnowTurns
BackByThree:
        inr     b
        .fi
KnowTurns:
        .fi
        lda     NoControl
        ora     a
        rnz
        .do     CHAPTER>2
        lda     FireLevel
        lxi     h,ShellLevel
        ora     m
        .do     HASBLADE
        lxi     h,BladeLevel
        ora     m
        .fi
        rz                       ; he has only one
OnToNext:
        .do     OUTER
        call    Unload
        .fi
        mov     c,b
        .do     MAZE
        call    GoesRound
        jmp     IsItThere
; C weapons further, whether he has them or not.
        .fi
GoesRound:
        .do     HASBLADE
        lda     Armed
        cpi     2
        jc      TurnsRound       ; to one of the other three
        lhld    BladeLevel
        jnz     PutsItAway
        mov     a,l
        ora     a
        jz      TurnsRound       ; he has none
PutsItAway:
        xchg
        lhld    GunLevel
        shld    BladeLevel
        xchg
        shld    GunLevel
        lxi     h,Armed
        mvi     a,5              ; 3 for 2, or 2 for 3
        sub     m
        mov     m,a
        cpi     3
        jz      NotRound
TurnsRound:
        .fi
        lhld    GunLevel
        xchg
        lhld    ShellLevel
        shld    GunLevel
        lhld    FireLevel
        shld    ShellLevel
        xchg
        shld    FireLevel
        lxi     h,Armed
        inr     m
        mov     a,m
        sui     3
        jnz     NotRound
        mov     m,a
NotRound:
        dcr     c
        jnz     GoesRound
        .do     MAZE
        ret
IsItThere:
        .fi
        lda     GunLevel
        ora     a
        jz      OnToNext         ; that one he has not
        .el
        lhld    ShellLevel
        mov     a,l
        ora     a
        rz                       ; he has only one
        xchg
        lhld    GunLevel
        shld    ShellLevel
        xchg
        shld    GunLevel
        lxi     h,Armed
        mov     a,m
        xri     1
        mov     m,a
        .fi
        mvi     a,SND4
        .do     MAZE
        lda     Message          ; the shop changes it as well
        ora     a
        rnz
        .fi
        jmp     PanelStatus

; C = level.
ShootMissile:
        mov     a,c              ; one at a time, or two, or two times three
        cpi     3
        jnz     KnowMost
        inr     c
KnowMost:
        lxi     h,STARSHOTS*SHOTSIZE+Shots
        lxi     d,SHOTSIZE
        mvi     b,MISSILES
CountFlying:
        mov     a,m
        ora     a
        jz      NotFlying
        dcr     c
        rz
NotFlying:
        dad     d
        dcr     b
        jnz     CountFlying
        lxi     h,Shells
        mov     a,m
        ora     a
        mvi     a,SND37
        rz
        dcr     m
        lda     Message
        ora     a
        cz      ShowShells
        lxi     h,FromAcross
        lda     GunLevel
        cpi     3
        jz      Launch           ; three of them
        mvi     a,1
Launch:
        sta     Volley
        push    h
        lxi     h,STARSHOTS*SHOTSIZE+Shots
        lxi     d,SHOTSIZE
FindFree:
        mov     a,m
        ora     a
        jz      FoundFree
        dad     d
        jmp     FindFree
FoundFree:
        lda     GunLevel
        mov     c,a
        call    FreeShot         ; as the other gun does. Then HL = its SHOTSPEED, B = its way
        xthl
        push    h
        mov     a,b
        rrc
        jnc     FliesAcross
        lxi     d,FromUpright-FromAcross
        dad     d
FliesAcross:
        mov     e,m
        inx     h
        mov     d,m
        lda     Facing
        ora     a
        jz      MirroredX
        xra     a
        sub     e
        mov     e,a
MirroredX:
        mov     a,b
        cpi     3
        jnz     MirroredY
        xra     a
        sub     d
        mov     d,a
MirroredY:
        pop     h
        xthl
        dcx     h
        dcx     h
        mov     a,d
        call    AddSmall
        dcx     h
        dcx     h
        mov     a,e
        call    AddSmall
        dcx     h
        lda     Volley
        dcr     a
        mov     b,a
        mvi     a,GAINS
        jz      KnowGain
        mvi     a,GAINSLESS
KnowGain:
        mov     d,a
        mov     a,c              ; level
        rrc
        rrc
        rrc
        add     d
        adi     $80
        mov     m,a
        dcx     h
        dcx     h
        mov     a,c              ; it lasts 16, 22 or 28 frames
        add     a
        add     c
        add     a
        adi     11
        mov     m,a
        pop     h
        inx     h
        inx     h
        mov     a,b
        ora     a
        jnz     Launch
        ret

; Where each begins, in 1/8 of a pixel, from a step before a shot of the Polar Star: forwards
; and down for one that flies to a side, then ahead of him and down for one that flies up.
FromAcross:
        .db     64,-24&$ff,16,-88&$ff,-16&$ff,-32&$ff
FromUpright:
        .db     0,-64&$ff,16,0,-32&$ff,0

; A = an even place, from a random number. HL = the word to add it to.
Scatter:
        ani     $f0
        xri     $80
; Add 4 times A, which is signed, to the word at HL. Changes only A.
AddSmall:
        push    d
        push    h
        mov     l,a
        ral
        sbb     a
        mov     h,a
        dad     h
        dad     h
        xchg
        pop     h
        mov     a,m
        add     e
        mov     m,a
        inx     h
        mov     a,m
        adc     d
        mov     m,a
        dcx     h
        pop     d
        ret

; From FlyShot, with the shot in ThisShot.
FlyMissile:
        lxi     h,ThisShot
        lda     ShotWay
        cpi     BURSTS
        jz      Bursting
        dcr     m
        jz      Spent
        lda     ShotLevel
        ani     31
        lxi     h,ThisShot+SHOTSPEED
        add     m
        cpi     FASTEST
        jc      StillFaster
        mvi     a,FASTEST
StillFaster:
        mov     m,a
        call    MissileStep      ; at most half a tile, so that it meets every wall
        lda     ThisShot
        ora     a
        jz      ShotFlown
        lda     ShotWay
        cpi     BURSTS
        cnz     MissileStep
        jmp     ShotFlown
Spent:
        call    EndShot
        jmp     ShotFlown

; Three of its harm in every frame, as one in each of the original's ticks.
Bursting:
        mvi     b,3
        .do     HASBOOST
        call    OfSuper          ; twice as much
        .fi
        mov     a,m
        sub     b
        jnc     MoreToCome
        add     b
        mov     b,a
        xra     a
MoreToCome:
        mov     m,a
        mov     a,b
        sta     BurstHarm
        call    HitThings
        jmp     ShotFlown

MissileStep:
        lxi     h,ShotX
        lda     ShotWay
        mov     b,a
        rrc
        jnc     AlongX
        lxi     h,ShotY
AlongX:
        lda     ThisShot+SHOTSPEED
        rrc                      ; it is even
        mov     c,a
        mov     a,b
        cpi     2
        mov     a,c
        lxi     d,64             ; how far off its front is, as in ShotStep
        jnc     Onwards
        cma
        inr     a
        lxi     d,-64
Onwards:
        call    AddSmall
        mov     a,b
        rrc
        lxi     b,0
        jnc     Stepped
        mov     b,d
        mov     c,e
        lxi     d,0
        jmp     Stepped

; It has met a wall or something else: 10, 15 or 5 of harm, by its level.
Burst:
        mvi     a,SND44
        .do     CHAPTER>5
        sta     HasBurst         ; Omega shuts then, and Armadillos draw in their heads
        .fi
        lda     ShotLevel
        rlc
        rlc
        rlc
        ani     3
        mov     b,a
        add     a
        add     a
        add     b
        adi     5
        cpi     20
        jnz     KnowBurst
        mvi     a,5
KnowBurst:
        .do     HASBOOST
        mov     b,a
        call    OfSuper
        .fi
        sta     ThisShot
        mvi     a,BURSTS
        sta     ShotWay
        xra     a
        sta     ThisShot+SHOTSPEED
        ret

; From HitThings: how far a missile reaches, and a burst.
MissileReach:
        lxi     b,3*256+3
        lda     ShotWay
        cpi     BURSTS
        jnz     GoesAcross
        lxi     b,16*256+16
        jmp     GoesAcross
; Me is in reach. A burst goes on to the next.
MissileHits:
        lda     ShotWay
        cpi     BURSTS
        jz      BurstHits
        pop     b
        pop     h
        jmp     Burst
BurstHits:
        lxi     h,NotThisOne
        push    h
        lda     Armoured
        ani     SHOOTABLE
        rz
        lda     BurstHarm
        mov     c,a
        jmp     HarmMe

; From DrawShot, with its way in A and HL at its level.
DrawMissile:
        cpi     BURSTS
        jz      DrawBurst
        adi     MISSILEPICTURE
        jmp     HaveShot
; Two puffs somewhere in its reach.
DrawBurst:
        call    DrawPuff
DrawPuff:
        push    h
        inx     h
        lxi     d,PuffX
        mvi     b,1
        call    CopyFour
        call    Random
        mov     b,a
        lxi     h,PuffX
        call    Scatter
        mov     a,b
        rlc
        rlc
        rlc
        rlc
        inx     h
        inx     h                ; PuffY
        call    Scatter
        lxi     h,PuffX-1
        mov     a,b
        ani     1
        adi     MISSILEPICTURE+4
        call    HaveShot
        pop     h
        ret
