; What flies and floats in Grasstown. Each routine moves Me by a frame, as in enemies.inc. Speeds are in
; eighths of an original pixel a frame. In an act with GLIDES a routine has its turn in every second frame, so it speeds
; up by twice as much as in a frame, and it counts turns.

        .do     CHAPTER<6+RIVER
FLYSPEED .eq    26

; The numbers in which two kinds that do the same differ.
JUMPS   .eq     0                ; how fast it leaves the ground
PULLS .eq     1
FLIESAT .eq     2                ; so fast it falls when it begins to fly
CRUSHES .eq     3                ; how much it hurts when it falls on him
LANDS   .eq     4                ; the sound
SHAKES  .eq     5                ; how long the ground does
FlyingNumbers:                   ; a Critter with wings
        .db     -64,10,8,3,SND23,0
        .do     WEST
PowerNumbers:
        .db     -78,5,24,12,SND26,9
        .fi

; A = the number that stands behind the call, of Me. Keeps B and C.
OfKind:
        xthl
        mov     e,m
        inx     h
        xthl
        mvi     d,0
        lxi     h,FlyingNumbers
        .do     WEST
        lda     MyKind
        cpi     KIND28
        jz      HasNumbers
        lxi     h,PowerNumbers
HasNumbers:
        .fi
        dad     d
        mov     a,m
        ret

; HL = where the point is that floors and ceilings stop: the middle of Me, but the queen is so wide that they stop her sides, in
; turns. Keeps DE.
FootX:
        lhld    MyX
        .do     WEST
        lda     MyKind
        cpi     KIND94
        rnz
        push    d
        lxi     d,15*32
        lda     FrameCount
        rrc
        jc      ThisSide
        lxi     d,-15*32
ThisSide:
        dad     d
        pop     d
        .fi
        ret

; They sit and crouch like a Critter. Then they rise, fly after him for a while, and fall.
FLYTIME .eq     16
COMESDOWN .eq   33               ; of MyAct
FLIES3  .eq     GLIDES+3
LeapsUp:
        call    InMidAir
        jnz     Landed
        call    OfKind
        .db     FLIESAT
        mov     b,a
        lda     MyYM
        ora     a
        rm
        cmp     b
        rc
        lxi     h,FLIES3
        shld    MyAct            ; and MyTimer
KeepRow:
        call    MyRow
        sta     MyCount
        ret
Flies:
        mvi     b,3
        call    Flaps
        mvi     c,10
        call    Pursue
        lxi     h,MyTimer
        inr     m
        ani     WALL+CEILING
        jnz     Drops
        mov     a,m
        cpi     FLYTIME
        rc
Drops:
        lxi     h,COMESDOWN
        shld    MyAct
        call    HalfSpeed
        call    OfKind
        .db     CRUSHES
        sta     MyCount
        ret
ComesOver:
        call    InMidAir
        rz
Landed:
        call    OfKind
        .db     LANDS
        call    OfKind
        .db     SHAKES
        ora     a
        jz      NoShake
        sta     Shake
NoShake:
        lxi     h,0
        shld    MyAct
        mov     a,l
        sta     MyXM
        jmp     ShowPicture
; NZ if it touches the floor.
InMidAir:
        mvi     a,2
        call    ShowPicture
        call    OfKind
        .db     PULLS
        mov     c,a
        .fi
FallTo:
        call    FallMe
        ani     FLOOR
        ret
        .do     EAST
FacesHow:
        lda     MyBits
        ani     FACESRIGHT
        ret
        .fi

        .do     CHAPTER<6+RIVER+RUIN  ; from here to BeganAt is for what flies, hangs and hops in Grasstown
; Two pictures in turn, from the one numbered B.
Flaps:
        lda     FrameCount
        rrc
        ani     1
        add     b
        jmp     ShowPicture
        .fi
        .do     CHAPTER<6+RIVER
HalfSpeed:
        lda     MyXM
        rlc
        rrc                      ; carry is its sign
        rar
        sta     MyXM
        ret

; A = how far down Me is, in pixels, or in the Waterway, which has more of them, in twos.
MyRow:
        lhld    MyY
        dad     h
        .do     RIVER
        .el
        dad     h
        .fi
        mov     a,h
        ret

; Fly after him, faster by C in every turn, and up and down about the row MyCount. A = what it touched. It bounces off floors
; and ceilings.
Pursue:
        call    FaceHim
        mvi     b,FLYSPEED
        call    HastenBy
        call    UpAndDown
        call    MoveInTurns
        mov     b,a
        ani     FLOOR
        mvi     a,-FLYSPEED&$ff
        jnz     Bounces2
        mov     a,b
        ani     CEILING
        mvi     a,FLYSPEED
        jz      NoBounce
Bounces2:
        sta     MyYM
NoBounce:
        mov     a,b
        ret

; Like MoveMe, but it looks for walls in one turn, and for floors and ceilings in the next.
MoveInTurns:
        lda     FrameCount
        ani     2
        jz      WallsNow
        lda     MyXM
        lxi     h,MyX
        call    DriftAlong
        xra     a
        sta     Hits
        jmp     MoveDown
WallsNow:
        lda     MyYM
        lxi     h,MyY
        call    DriftAlong
        call    MovesMeAcross
        lda     Hits
        ret

; Change MyYM by 5 a turn towards the row MyCount, but to no more than B.
UpAndDown:
        mvi     c,5
        call    MyRow
        lxi     h,MyCount
        cmp     m
        cmc
        lxi     h,MyYM
; Change the speed at HL by C: less if carry, else more. To no more than B either way.
PullBack:
        push    b
        jnc     PullsOn
        mov     a,c
        cma
        inr     a
        mov     c,a
PullsOn:
        mov     a,m
        call    Quicken
        mov     m,a
        pop     b
        ret
        .do     CHAPTER=4
        .el
; C = 2.5 on average.
Gently:
        lda     FrameCount
        ani     1
        adi     2
        mov     c,a
        ret
        .fi

; Keep where it is in MyCount and MyAct, for BeganAt.
KeepPlace:
        call    KeepRow
        lhld    MyX
        lxi     d,64             ; to the nearest
        dad     d
        dad     h
        mov     a,h
        ani     31
        ori     GLIDES
        sta     MyAct
        ret
; Carry if Me is where it began or to the right of it. It never goes further than 4 tiles. The parts of a room begin at every
; eighth column, so this holds over a seam, too.
BeganAt:
        lhld    MyX
        dad     h
        lda     MyAct
        sub     h
        cma
        inr     a
        ani     31
        cpi     16
        ret

        .do     RIVER
        .el
; A bat swings about its place, through walls. When he comes below it, it dives.
HOVERS  .eq     19               ; turns before it may dive
DIVES   .eq     $80              ; of MyTimer
ActHovers:
        lxi     h,MyTimer
        mov     a,m
        ora     a
        jm      Dives1
        jnz     Hovers1
        inr     m
        call    KeepPlace
        call    SomeSpeed
        sta     MyXM
        call    SomeSpeed
        sta     MyYM
Hovers1:
        mvi     b,0
        call    Flaps
        call    FaceHim
        mvi     b,FLYSPEED
        call    UpAndDown
        call    BeganAt
        lxi     h,MyXM
        call    PullBack
        lxi     h,MyTimer
        mov     a,m
        cpi     HOVERS
        jnc     MayDive
        inr     m
        jmp     Drift
MayDive:
        mvi     b,8
        lxi     d,96
        call    HeIsNear
        jnc     Drift
        mvi     a,DIVES
        sta     MyTimer
        xra     a
        sta     MyYM
        lxi     h,MyAct
        mov     a,m
        ani     31
        mov     m,a
        jmp     HalfSpeed
Dives1:
        mvi     a,2
        call    ShowPicture
        mvi     c,10
        >FALLSTO
        rz
        lxi     h,MyXM
        mov     a,m
        add     a
        mov     m,a
        mvi     a,1
        sta     MyTimer
        lxi     h,MyAct
        mov     a,m
        ori     GLIDES
        mov     m,a
        ret
; A = from 16 to 31, or the same backwards.
SomeSpeed:
        call    Random
        ani     15
        adi     16
        dad     h
        rnc
        cma
        ret
        .fi

; A bat that hangs lets him pass below it. Then it falls, and flies after him.
ActHangs:
        lda     MyAct
        dcr     a
        jz      LetsPass
        dcr     a
        jz      FallsOff
        cpi     FLIES3-2
        jz      FliesAfter
        mvi     b,8
        lxi     d,8*256+96
        call    HeIsNear
        mvi     a,SITS
        jnc     KeepAct
        mvi     a,1
KeepAct:
        sta     MyAct
        ret
LetsPass:
        mvi     b,20
        lxi     d,100*256+100
        call    HeIsNear
        jnc     LetsGo
        lda     MyShock
        ora     a
        rz
LetsGo:
        lxi     h,2
        shld    MyAct            ; and MyTimer
        ret
FallsOff:
        mvi     b,1
        call    Flaps
        mvi     c,5
        call    FallMe
        lxi     h,MyTimer
        inr     m
        ani     FLOOR
        mvi     a,-FLYSPEED&$ff
        jnz     FromFloor
        mov     a,m
        cpi     7
        rc
        lda     MyY+1            ; a tile above him
        adi     2
        lxi     h,SelfY+1
        cmp     m
        rc
        lda     MyYM
FromFloor:
        sta     MyYM
        mvi     a,FLIES3
        sta     MyAct
        jmp     KeepRow
FliesAfter:
        mvi     b,1
        call    Flaps
        mvi     c,5
        jmp     Pursue
        .fi

        .do     WEST+RIVER
; A jelly draws itself together, shoots up and to the side where it began, and sinks.
JELLYWAITS .eq  6                ; turns
JELLYSPEED .eq  13
ActJelly:
        lxi     h,MyTimer
        mov     a,m
        ora     a
        jnz     Pulses
        call    KeepPlace
        call    Random
        ani     7
        adi     JELLYWAITS
        sta     MyTimer
        mvi     a,-JELLYSPEED&$ff
        jmp     GoAhead
Pulses:
        dcr     m
        jnz     StillSinks
        inr     m
        call    MyRow
        inr     a                ; about
        lxi     h,MyCount
        cmp     m
        jc      StillSinks
        mvi     a,JELLYWAITS
        sta     MyTimer
StillSinks:
        lda     MyTimer
        sui     2
        push    psw
        cpi     2
        mvi     a,0
        ral
        call    ShowPicture
        lxi     b,FLYSPEED*256+10
        lda     MyYM
        call    Quicken
        sta     MyYM
        pop     psw
        jnz     Floats
        mvi     a,-FLYSPEED&$ff
        sta     MyYM
        call    BeganAt
        mvi     a,-JELLYSPEED&$ff
        jc      ShootsLeft
        mvi     a,JELLYSPEED
ShootsLeft:
        sta     MyXM
Floats:
        call    MoveSlowed
        ani     FLOOR
        rz
        mvi     a,-FLYSPEED&$ff
        sta     MyYM
        ret

        .do     WEST
; Their queen sleeps until she is hit. She goes about his way and rises again and again, and a hit makes her reel. MyAct
; counts how long she has gone this way, MyCount how long she has been hurt.
QUEENWAY .eq    16
QUEENSPEED .eq  38
ActQueen:
        lxi     h,MyAct
        mov     a,m
        ora     a
        jnz     IsAwake
        lda     MyShock
        ora     a
        mvi     a,3
        jz      ShowPicture
        mvi     m,QUEENWAY
IsAwake:
        inr     m
        mov     a,m
        cpi     QUEENWAY+1
        jc      SameWay
        mvi     m,1
        call    FaceHim
SameWay:
        mvi     a,JELLYSPEED
        call    GoAhead
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     25
        jc      InPulse
        xra     a
        mov     m,a
InPulse:
        push    psw
        call    Gently
        mov     e,c
        pop     psw
        mvi     d,QUEENSPEED
        mvi     b,0              ; the picture
        cpi     13
        jc      QueenSinks
        inr     b
        cpi     18
        jc      QueenSinks
        inr     b
        mvi     a,-16
        sta     MyYM
        mvi     e,0
QueenSinks:
        lda     MyShock
        ora     a
        lxi     h,MyCount
        jnz     QueenHurts
        mov     m,a
        jmp     NotReeling
QueenHurts:
        inr     m
        mov     a,m
        cpi     4
        jc      NotReeling
        mvi     b,3
        mvi     e,8
        mvi     a,9
        sta     MyTimer
NotReeling:
        push    b
        mov     b,d
        mov     c,e
        lda     MyYM
        call    Quicken
        sta     MyYM
        pop     psw
        push    psw
        call    ShowPicture
        call    MoveMe
        mov     b,a
        ani     FLOOR
        jz      QueenFloats
        mvi     a,-QUEENSPEED&$ff
        sta     MyYM
QueenFloats:
        mov     a,b
        ani     WALL
        jz      NoTurn
        lxi     h,MyBits
        mov     a,m
        xri     FACESRIGHT
        mov     m,a
        mvi     a,1
        sta     MyAct
NoTurn:
        pop     psw
        cpi     3
        rnz
        pop     h                ; reeling, she is no target
        call    TouchThing
        call    StoreMe
        jmp     TooFar
        .fi
        .fi

        .do     CHAPTER=3+RUIN
; It blows him up, once the power is on.
ActFan:
        >WHICHWAY
        rz
        mvi     b,0
        call    Flaps
        mvi     b,8
        lxi     d,96*256
        call    HeIsNear
        rnc
        lhld    PlayerYM
        lxi     d,-435           ; $88 a tick
        dad     d
        shld    PlayerYM
        ret
        .fi

        .do     SANDY+PIGNONS+UNDEAD+ORB
        .el
; A chest that somebody leaves, whose bit to face right is set, hops, falls, and lies there to
; be opened.
CHESTHOP .eq    26
ActChest:
        >WHICHWAY
        rz
        lxi     h,MyAct
        mov     a,m
        mvi     m,1
        ora     a
        jnz     ChestFalls
        mvi     a,-CHESTHOP&$ff
        sta     MyYM
        lxi     h,MyBits
        mov     a,m
        ori     RUNSONDOWN
        mov     m,a
ChestFalls:
        mvi     c,CRITTERFALL
        >FALLSTO
        rz
        mvi     a,SITS
        sta     MyAct
        ret
        .fi

        .do     WEST
; Santa and Chaco. They look at him who comes near. 3: they walk, by a pixel of the original's a
; tick. With any other act Santa sees to his fire, and Chaco sleeps.
; In part C also Kazuma and Booster. 1: they stand as they are, 5: the last picture, 7: he comes out of nothing.
FADESIN .eq     20               ; frames
ActPerson:
        lda     MyAct
        ora     a
        jz      LooksAtHim
        .do     CHAPTER=5
        rar
        cpi     3
        jz      OutOfNothing
        cpi     1
        .el
        cpi     3
        mvi     a,2
        .fi
        jnz     ShowPicture
        call    TakesTurns
        lda     FrameCount
        ani     1
        adi     25
        call    GoAhead
        jmp     Drift
        .do     CHAPTER=5
OutOfNothing:
        mvi     a,FADESIN        ; so he is there and not there
        sta     MyShock
        mvi     a,1
        sta     MyAct
        ret
        .fi
LooksAtHim:
        call    ShowPicture
        mvi     b,32
        lxi     d,32*256+16
        call    HeIsNear
        jc      FaceHim
        ret
        .fi
