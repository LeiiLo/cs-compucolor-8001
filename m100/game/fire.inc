; The Fireball, from chapter 3 on. A ball is a shot too, with other things in its slot: how many ticks
; it has left and 1; its speed across; ISBALL with its level, and HASHIT once it has harmed something;
; its place; its speed down, which takes the place of the spark. Speeds are what it goes in one of the
; original's ticks, in units of a place, as signed bytes.
ISBALL  .eq     $40              ; from here to $7f
HASHIT  .eq     $20
BALLTIME .eq    101
BALLSPEED .eq   64               ; 2 of the original's pixels a tick, across, down, and up from the ground
THROWN  .eq     96               ; and as he throws it up or down

; C = level.
ShootBall:
        .do     MAZE
        call    HasSnake
        .fi
        lxi     h,STARSHOTS+MISSILES*SHOTSIZE+Shots
        lxi     d,SHOTSIZE
        mov     b,c              ; two at a time, or three, or four
        .do     MAZE
        jz      FindBall
        mvi     b,3              ; or always four
        .fi
FindBall:
        mov     a,m
        ora     a
        jz      FreeBall
        dad     d
        dcr     b
        jp      FindBall
        ret
FreeBall:
        call    FreeShot         ; as the gun does. Then HL = its SHOTSPEED, B = its way
        mvi     a,SND34
        .do     MAZE
        call    HasSnake
        jnz     BeginSnake
        .fi
        mov     a,b
        lxi     b,BALLSPEED*256+BALLSPEED ; B = how much farther ahead it begins, by 4, C = its speed that way
        lxi     d,-8&$ff         ; D = its speed down, E = how much farther down it begins, by 4
        rrc
        jnc     Throw
        lxi     b,24*256+8
        lxi     d,$100-THROWN*256+$100-64
        rrc
        jnc     Throw
        lxi     b,24*256
        lxi     d,THROWN*256+64
Throw:
        mov     m,d
        dcx     h
        dcx     h
        mov     a,e
        call    AddSmall
        dcx     h
        dcx     h
        mov     a,b
        call    HisWay
        call    AddSmall
        dcx     h
        mov     a,m
        adi     ISBALL
        mov     m,a
        mov     a,c
        call    HisWay
        dcx     h
        mov     m,a
        dcx     h
        mvi     m,BALLTIME
        mov     a,d
        ora     a
        rz
        xchg                     ; up and down it goes along with him
        lhld    PlayerXM
        dad     h
        dad     h
        dad     h
        dad     h
        mov     a,h              ; a sixteenth
        xchg
        inx     h
        add     m
        mov     m,a
        ret
; A = that much to where he looks. Changes only E.
HisWay:
        mov     e,a
        lda     Facing
        ora     a
        mov     a,e
        rz
        cma
        inr     a
        ret

; From FlyShot, with the shot in ThisShot. It goes as in the original, tick by tick, so that it bounces
; where it does there: 3 ticks a frame, and in one of five frames 4.
FlyBall:
        .do     MAZE
        ani     ISSNAKE
        jnz     FlySnake
        .fi
        lda     ThisShot
        ani     15
        cpi     BALLTIME&15
        mvi     a,3
        jnz     BallGoesOn
        inr     a
BallGoesOn:
        sta     StepsLeft
        lxi     h,ThisShot
        dcr     m
        jz      Spent
        call    BallTick
        lda     StepsLeft
        dcr     a
        jnz     BallGoesOn
        call    HitThings
        jmp     ShotFlown

BallTick:
        mov     a,m
        add     a
        add     a
        add     m
        ani     15
        cpi     5                ; carry in 5 of 16 ticks
        lxi     h,ThisShot+SHOTSPEED
        mov     a,m
        aci     5                ; so much faster it falls
        jm      StillRises
        cpi     BALLSPEED
        jc      StillRises
        mvi     a,BALLSPEED
StillRises:
        mov     m,a
        mov     e,a
        ral
        sbb     a
        mov     d,a
        lhld    ShotY
        dad     d
        shld    ShotY
        ani     $80              ; 2 pixels farther on that way
        adi     64
        mov     e,a
        dad     d
        xchg
        lda     ShotWay
        mov     c,a
        ral
        sbb     a
        mov     b,a
        lhld    ShotX
        dad     b
        shld    ShotX
; Up again from the ground.
        call    IsInside
        jnc     TryWall
        lda     Kind
        cpi     NET
        jz      TryWall
        ani     $14              ; a slope that is a floor, or a ceiling
        cpi     $10
        lda     Surface
        jz      BallUnder
        jnc     BallOn
        lda     ThisShot+SHOTSPEED ; a block: 0 for its top, 255 for its bottom
        ral
        sbb     a
        jnz     BallUnder
BallOn:
        mov     b,a
        mvi     a,-BALLSPEED
        sta     ThisShot+SHOTSPEED
        call    BallSounds
        mov     a,b
        lxi     d,-64
BallAt:
        mov     l,a
        mvi     h,0
        dad     h
        mov     a,c
        add     a
        dcr     a                ; the top of that tile
        add     h
        mov     h,a
        dad     d
        shld    ShotY
        ret                      ; and what is beside it counts from the next tick on
BallUnder:
        lxi     d,64             ; there it stays until it falls
        call    BallAt
; And back from a wall, if that is there a pixel higher and a pixel lower as well.
TryWall:
        push    b
        lda     ShotWay
        ral
        sbb     a
        mov     b,a
        mvi     c,128            ; 4 pixels on, or with B = $ff back
        lhld    ShotX
        dad     b
        xchg
        lhld    ShotY
        lxi     b,-32
        dad     b
        xchg
        pop     b
        mov     a,h
        inr     a
        ora     a
        rar
        cmp     b
        jnz     NextTile
        mov     a,d
        inr     a
        ora     a
        rar
        cmp     c
        rz                       ; the tile it has just been found in
NextTile:
        call    IsWall
        rnc
        dcr     h                ; as it was before IsInside
        push    h
        lxi     h,64-256
        dad     d
        xchg
        pop     h
        call    IsWall
        rnc
        lda     ShotWay
        ora     a
        lxi     d,$fe00+$100-BALLSPEED ; from the right: a tile is 2 high bytes wide, and its middle at an even one
        jp      FromWall
        lxi     d,1*256+BALLSPEED
FromWall:
        mov     a,e
        sta     ShotWay
        mov     a,b
        add     a
        add     d
        mov     h,a
        mvi     l,128
        shld    ShotX
BallSounds:
        mvi     a,SND34
        ret
; As IsInside, but slopes and nets are no walls.
IsWall:
        call    IsInside
        rnc
        lda     Kind
        cpi     NET
        rz
        cpi     $50
        ret

; From HitThings, with its level and what goes with that in A: how far it reaches.
BallReach:
        .do     MAZE
        mov     c,a
        ani     ISSNAKE
        mov     a,c
        lxi     b,4*256+4
        jnz     GoesAcross
        .fi
        ani     3
        dcr     a
        lxi     b,8*256+16
        jz      GoesAcross
        lxi     b,4*256+4
        jmp     GoesAcross
; Me loses 2 or 3 of its life. The ball does that twice, to Me or to another.
BallHits:
        .do     MAZE
        mov     c,a
        ani     ISSNAKE
        mov     a,c
        jz      NoSnakeHits
        ani     3
        inr     a
        add     a                ; 4, 6 or 8, once
        jmp     KnowHarm
NoSnakeHits:
        .fi
        lxi     h,EndShot
        xri     HASHIT
        sta     ShotLevel
        mov     c,a
        ani     HASHIT
        jz      HitTwice
        lxi     h,HitThings
HitTwice:
        push    h
        mov     a,c
        ani     3
        mvi     c,2
        dcr     a
        jz      HarmMe
        inr     c
        jmp     HarmMe

; From DrawShot, with HL at its level. It has two pictures small and two large, which take turns.
DrawBall:
        .do     MAZE
        cpi     ISBALL+ISSNAKE+1
        mvi     c,4
        jz      HasTurns
        .fi
        ani     2
        mov     c,a
HasTurns:
        dcx     h
        dcx     h
        mov     a,m
        rrc
        rrc
        ani     1
        add     c
        adi     BALLPICTURE
        inx     h
        inx     h
        jmp     HaveShot
