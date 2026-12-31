; The Snake, from chapter 5 on: he can have it for the Polar Star and the Fireball. It is in the Fireball's place then, and flag arms1
; says so. It takes the slots of the balls too. Such a slot holds how many of the original's ticks it has left and 1; its way; ISBALL,
; ISSNAKE and its level; its place; and, in the place of the spark, how many ticks its wave still goes to one side, negative for up
; or left. No wall stops it.
ISSNAKE .eq     $10
SNAKEWAVE .eq   64               ; 2 pixels a tick to the side
SNAKESTRAIGHT .eq 96             ; the first level goes 3 a tick, the others 1 and a quarter, and a quarter more in each

; NZ if he has it.
HasSnake:
        mvi     a,FLAGARMS1
; NZ if flag A is set. Both change only A.
Owns:
        push    h
        push    d
        push    b
        call    TestFlag
        pop     b
        pop     d
        pop     h
        ret

; NZ if what he holds needs as much energy as the Machine Gun.
NeedsMuch:
        call    HisMachine
        rnz
        lda     Armed
        cpi     2
        jnz     NotHis
        jmp     HasSnake

; From ShootBall, after FreeShot: HL = its SHOTSPARK, B = its way.
BeginSnake:
        lxi     d,SnakeTurn      ; from the second tick on it goes to the other side than this one says
        ldax    d
        ori     1
        xri     $fe
        stax    d
        mov     m,a
        dcx     h
        dcx     h
        mov     a,b
        lxi     d,64*256+$f8     ; D = how much farther ahead than FreeShot says it begins, E = farther down, both by 4
        rrc
        jnc     SnakeBegins
        lxi     d,16*256+176
        rrc
        jnc     SnakeBegins
        mvi     e,80
SnakeBegins:
        mov     a,e
        call    AddSmall
        dcx     h
        dcx     h
        mov     a,d
        call    HisWay
        call    AddSmall
        dcx     h
        mov     a,m
        adi     ISBALL+ISSNAKE
        mov     m,a
        dcx     h
        dcx     h
        call    SnakeTime
        mov     m,a
        ret
; For how many ticks level A flies, and 1.
SnakeTime:
        ani     3
        cpi     2
        mvi     a,21
        rc
        mvi     a,24
        rz
        mvi     a,31
        ret

; From FlyBall.
FlySnake:
        lda     ThisShot         ; 3 ticks a frame, and in one of five frames 4
        ani     15
        cpi     15
        mvi     a,3
        jnz     SnakeGoesOn
        inr     a
SnakeGoesOn:
        sta     StepsLeft
        lxi     h,ThisShot
        dcr     m
        jz      Spent
        call    SnakeTick
        call    HitThings
        lda     ThisShot
        ora     a
        jz      ShotFlown
        lda     StepsLeft
        dcr     a
        jnz     SnakeGoesOn
        jmp     ShotFlown

; HL = ThisShot.
SnakeTick:
        lda     ShotLevel
        call    SnakeTime
        sub     m
        dcr     a
        rz                       ; in the first it stays where it begins
        mov     l,a
        mvi     h,0
        dad     h
        dad     h
        dad     h
        lxi     d,32
        dad     d
        lda     ShotLevel
        ani     2
        jnz     SnakeWaves
        lxi     h,SNAKESTRAIGHT
        jmp     SnakeAhead
SnakeWaves:
        push    h
        lxi     h,ThisShot+SHOTSPARK
        lxi     d,SNAKEWAVE
        mov     a,m
        ora     a
        jm      WavesBack
        dcr     m
        jnz     WaveGoes
        mvi     m,-5
        jmp     WaveTurns
WavesBack:
        inr     m
        jnz     WaveTurns
        mvi     m,5
        jmp     WaveGoes
WaveTurns:
        lxi     d,-SNAKEWAVE
WaveGoes:
        lda     ShotWay
        xri     1
        call    SnakeMoves
        pop     h
SnakeAhead:
        lda     ShotWay
        ani     2
        cz      Negate
        xchg
        lda     ShotWay
; DE farther to the right, or down if A is odd.
SnakeMoves:
        rrc
        lxi     h,ShotX
        jnc     AddToWord
        lxi     h,ShotY
AddToWord:
        mov     a,m
        add     e
        mov     m,a
        inx     h
        mov     a,m
        adc     d
        mov     m,a
        ret

        .do     GIANT
; Super Missiles for his missiles: they are in his hand then, at level 1. Who has none gets none.
OnTAM:
        mvi     c,1
        lda     Armed
        dcr     a
        jz      TradesShells
        call    GoesRound
        jmp     OnTAM
TradesShells:
        lxi     h,GunLevel
        ora     m
        mov     b,c
        jz      OnToNext
        lxi     h,1
        shld    GunLevel         ; and no energy
        jmp     StatusChanged
        .fi

        .do     HASBOOST
; Twice B if he has them.
OfSuper:
        mvi     a,FLAG766
        call    Owns
        mov     a,b
        rz
        add     a
        mov     b,a
        ret
        .fi

        .do     CLINIC+NEST
; The Polar Star and the Fireball for it. It is in his hand then.
OnTAM:
        mvi     a,FLAGARMS1
        call    SetFlag
        lxi     h,STARSHOTS+MISSILES*SHOTSIZE+Shots
        lxi     d,SHOTSIZE
        lxi     b,BALLS*256
NoMoreBalls:
        mov     m,c
        dad     d
        dcr     b
        jnz     NoMoreBalls
LooksForBalls:
        lda     Armed
        cpi     2
        jz      TradesBoth
        mvi     c,1              ; who came without a record of the first parts may have none
        call    GoesRound
        jmp     LooksForBalls
TradesBoth:
        lxi     h,1
        shld    GunLevel         ; and no energy
        dcx     h
        shld    ShellLevel       ; what comes next was the Polar Star
        jmp     StatusChanged
        .fi
SnakeText .az   "Snake, level "
