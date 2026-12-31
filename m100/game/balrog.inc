; The Shack: Balrog, Misery, and Toroko, who attacks him and is taken away. Each routine
; moves Me by a frame. Acts that scripts name have the original's numbers. What every boss
; needs is here too.

        .do     CHAPTER=4
FLAPPING .eq    2                ; Balrog's pictures: he stands, opens his mouth, flaps twice, and this
SPRINGS   .eq     4
DUCKS   .eq     5
SMILES  .eq     6
ISHURT  .eq     7
HOLDLASTS .eq   32
BALROGFALL .eq  5
        .fi

        .do     CHAPTER>6
        .do     GIANT
        .el
; Balrog's pictures: he stands, and these.
SPRINGS .eq     1
DUCKS   .eq     2
SMILES  .eq     3
BALROGFALL .eq  5
        .fi
        .fi

        .do     HASFIGHT
; Balrog's pictures: he stands, then two steps.
CHEWS   .eq     3                ; and the next
SPRINGS   .eq     5
DUCKS   .eq     6
SMILES  .eq     7
ISHURT  .eq     8

; The fight. He waits, charges, brakes, and begins anew. Every third charge ends in a jump. In the Boulder Chamber it is every second, and he
; jumps at a wall, too, turns to him in the air, and sends missiles after him.
; Whom he runs into he holds for a while, and throws. One who dies of it he keeps: the event
; for that comes first, and nothing moves in it.
FIGHTWAIT .eq   10               ; frames
CHARGELASTS .eq 24
        .do     GIANT
JUMPSAFTER .eq  8
JUMPSFROM .eq   2*2              ; frames at a wall, in MyCount above the bit that says which charge it is
        .el
JUMPSAFTER .eq  9
        .fi
CATCHESFROM .eq 3
HOLDLASTS .eq   32
THROWLASTS .eq  15
        .do     GIANT
CHARGESPEED .eq 38
        .el
CHARGESPEED .eq 51
        .fi
BALROGFALL .eq  5
        .do     GIANT
BALROGHARM .eq  5                ; and twice that in a leap
        .el
BALROGHARM .eq  2
        .fi
THROWSPEED .eq  $5ff             ; in the units of player.inc
ActFights:
        call    SeeRival
        call    ShowBoss
        lda     MyAct
        ora     a
        jz      FightBegins
        dcr     a
        jz      FightWaits
        sui     2
        jz      Charges
        dcr     a
        jz      InTheLeap
        sui     5
        jz      Brakes
        dcr     a
        jz      Catches
        dcr     a
        jz      Holds
; 21: he has thrown him.
        mvi     a,SPRINGS
        call    ShowPicture
        mvi     b,THROWLASTS
        call    MyTime
        jc      FallHeavily
        xra     a
        sta     MyAct
        jmp     FallHeavily
FightBegins:
        call    FaceHim
        lxi     h,1
        shld    MyAct            ; and MyTimer
FightWaits:
        xra     a
        call    ShowPicture
        mvi     b,FIGHTWAIT
        call    MyTime
        jc      FallHeavily
        lxi     h,MyCount
        .do     GIANT
        mov     a,m
        xri     1
        mov     m,a
        .el
        inr     m
        mov     a,m
        sui     3
        jnz     NotTheThird
        mov     m,a
NotTheThird:
        .fi
        lxi     h,3
        shld    MyAct            ; and MyTimer
Charges:
        lda     MyTimer
        inr     a
        ani     3                ; a step, stand, the other step, stand
        rar
        inr     a
        jnc     StandsStill
        push    psw
        mvi     a,SND23
        pop     psw
        jmp     TakesStep
StandsStill:
        xra     a
TakesStep:
        call    ShowPicture
        call    MySpeed
        mov     b,a
        .do     GIANT
        adi     5
        .el
        lda     FrameCount       ; 2.5 a frame
        ani     1
        adi     2
        add     b
        .fi
        cpi     CHARGESPEED
        jc      SpeedsUp
        mvi     a,CHARGESPEED
SpeedsUp:
        call    GoAhead
        call    FallHeavily
        sta     Hits
        call    MyTime
        call    TryCatch
        rc
        lda     Hits
        ani     WALL
        .do     GIANT
        lxi     h,MyCount
        jnz     AtTheWall
        mov     a,m
        ani     1
        mov     m,a
        jmp     NoWallThere
AtTheWall:
        inr     m
        inr     m
        mov     a,m
        cpi     JUMPSFROM
        jnc     LeapsNow
NoWallThere:
        .el
        jnz     StopsCharge
        .fi
        lda     MyTimer
        cpi     CHARGELASTS
        jnc     StopsCharge
        mov     b,a
        lda     MyCount
        .do     GIANT
        rar
        rc
        .el
        ora     a
        rnz
        .fi
        mov     a,b
        cpi     JUMPSAFTER
        rc
        .do     GIANT
LeapsNow:
        lxi     h,4
        shld    MyAct            ; and MyTimer
        .el
        mvi     a,4
        sta     MyAct
        .fi
        .do     GIANT
        mvi     a,-TOPFALL&$ff
        .el
        mvi     a,-CHARGESPEED-1&$ff
        .fi
        sta     MyYM
        ret
StopsCharge:
        lxi     h,9
        shld    MyAct            ; and MyTimer: the picture while he brakes
        ret
InTheLeap:
        mvi     a,SPRINGS
        call    ShowPicture
        .do     GIANT
        call    FaceHim
        call    MyTime
        cpi     MISSILESFOR
        jnc     NoMissile
        ani     1
        jz      NoMissile
        mvi     a,KIND170
        call    SendThing
NoMissile:
        .fi
        call    FallHeavily
        ani     FLOOR
        jnz     HasLeapt
        .do     GIANT            ; there is no beam in that room
        .el
; MoveMe tries only the middle of his head, but he is wide and there are beams.
        lda     MyYM
        ora     a
        jp      TryCatch
        lxi     d,11*32
        call    IsCorner
        lxi     d,-11*32
        cnc     IsCorner
        jnc     TryCatch
        lda     MyYM             ; back, and down
        call    ToPlace
        xchg
        lhld    MyY
        call    Subtract
        shld    MyY
        xra     a
        sta     MyYM
        .fi
        jmp     TryCatch
        .do     GIANT
MISSILESFOR .eq 10               ; frames
        .el
; Carry if the ceiling is DE beside the middle of his head.
IsCorner:
        lhld    MyX
        dad     d
        push    h
        lhld    MyY
        lxi     d,-11*32
        dad     d
        xchg
        pop     h
        jmp     IsInside
        .fi
HasLeapt:
        call    ShakeHouse
        lxi     h,DUCKS*256+9
        shld    MyAct            ; and MyTimer
        jmp     TryCatch
Brakes:
        lda     MyTimer
        call    ShowPicture
        call    MySpeed
        jnz     Brake
        sta     MyAct
        jmp     FallHeavily
Catches:
        mvi     a,CHEWS
        call    ShowPicture
        call    MySpeed
        jnz     BrakeWithHim
        lxi     h,11
        shld    MyAct            ; and MyTimer
BrakeWithHim:
        call    Brake
; He is where I am, and nothing holds him up.
HoldHim:
        lxi     d,OffsetX
        lhld    MyX
        call    PutAlong
        lhld    MyY
        call    PutAlong
        xra     a
        sta     Touching
        ret
Holds:
        lda     FrameCount
        ani     1
        adi     CHEWS
        call    ShowPicture
        call    FallHeavily
        call    HoldHim
        mvi     b,HOLDLASTS
        call    MyTime
        rc
        xra     a
        sta     Hidden
        call    TurnRound
        lxi     h,21
        shld    MyAct            ; and MyTimer
        push    psw
        mvi     a,SND25
        pop     psw
        ani     FACESRIGHT       ; A = MyBits
        lxi     b,4*32
        lxi     h,THROWSPEED
        jnz     ThrowsRight
        lxi     b,-4*32
        lxi     h,-THROWSPEED
ThrowsRight:
        shld    PlayerXM
        xri     FACESRIGHT
        sta     Facing
        lxi     h,-$200
        shld    PlayerYM
        lxi     d,OffsetX
        lhld    MyX
        dad     b
        call    PutAlong
        lhld    MyY
        lxi     b,-8*32
        dad     b
; Put him at the place HL along one axis: its offset and tile are at DE, and the other's follow.
PutAlong:
        mov     a,h
        ora     a
        rar
        push    psw              ; the tile
        mov     a,h
        ani     1
        mov     h,a
        dad     h
        dad     h
        dad     h
        dad     h
        mov     a,l
        stax    d
        inx     d
        mov     a,h
        stax    d
        inx     d
        pop     psw
        stax    d
        inx     d
        ret

; Carry if he is caught now.
TryCatch:
        lda     MyTimer
        cpi     CATCHESFROM
        cmc
        rnc
        mvi     b,12
        lxi     d,12*256+8
        call    HeIsNear
        rnc
        .do     GIANT
        lxi     h,MyAct
        mov     a,m
        cpi     3                ; or 4, or 9 already if he lands with it
        mvi     a,BALROGHARM
        jz      CatchHurts
        add     a
CatchHurts:
        mvi     m,10
        lxi     h,Hidden
        mvi     m,1
        .el
        mvi     a,10
        sta     MyAct
        mvi     a,1
        sta     Hidden
        mvi     a,BALROGHARM
        .fi
        call    HarmHim
        stc
        ret
; Less speed: five eighths of A, the way he faces. Carry is clear.
Brake:
        rar
        mov     b,a
        ora     a
        rar
        ora     a
        rar
        add     b
        call    GoAhead
        .fi
        .do     BALROG
FallHeavily:
        mvi     c,BALROGFALL
        jmp     FallMe
        .fi

        .do     HASSPEED
; A = how fast it goes to a side. Clears carry, and sets Z.
MySpeed:
        lda     MyXM
        ora     a
        rp
        cma
        inr     a
        ora     a
        ret
        .fi
        .do     CHAPTER=3
        .el
        .do     UNDEAD+DEPTHS+BALLOS+ORB
        .el
; Count a frame. Carry if there were fewer than B.
MyTime:
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cmp     b
        ret
        .fi
        .do     CHAPTER=5
        .el
QUAKES  .eq     10
ShakeHouse:
        mvi     a,QUAKES
        sta     Shake
        ret

; The view stays between the two.
        .do     RUIN+PIGNONS+UNDEAD+DEPTHS+BALLOS+ORB ; nobody needs that there
        .el
SeeRival:
        lhld    MyX
        shld    RivalX
        ret
        .fi
        .fi
        .fi

FLIGHT  .eq     410              ; a frame, in the units of a place: Balrog's, and Misery's
        .do     BALROG
; What scripts have Balrog do. 0 is to stand.
; 10: he crouches, and flies off through the ceiling. 20: he is beaten. 30: he smiles.
CROUCHLASTS .eq 10
SMILELASTS .eq  32
ActBalrog:
        .do     CHAPTER=8
        lda     MyAct            ; 8: he goes in smoke. 18 to 20: see Roles
        cpi     8
        jz      ActPlays
        cpi     18
        jc      HisOwnActs
        cpi     30
        jnz     ActPlays
HisOwnActs:
        .fi
        call    SeeRival
        lda     MyAct
        sui     10
        jc      JustStands
        jz      BeginsCrouch
        dcr     a
        jz      WillFly
        dcr     a
        jz      FliesOff
        .do     CHAPTER<5
        sui     8
        jz      IsBeaten
        dcr     a
        jz      Trembles
        .fi
        .do     CHAPTER=4
        cpi     40-21
        jnc     IsFrightened
        .fi
        .do     GIANT            ; 40: he strains, 50: he holds the rock, 60: he walks to it
        sui     40-12
        jnc     AtTheRock
        .fi
        mvi     a,SMILES
        call    ShowPicture
        mvi     b,SMILELASTS
        call    MyTime
        rc
        xra     a
        sta     MyAct
JustStands:
        xra     a
        jmp     ShowPicture
        .do     GIANT
AtTheRock:
        mvi     c,CHEWS
        jz      Strains
        cpi     60-40
        mvi     a,0
        jnz     ComesToRest
        lda     FrameCount
        rar
        ani     1
        mov     c,a
        mvi     a,26
ComesToRest:
        push    b
        call    GoAhead
        pop     b
        mov     a,c
        call    ShowPicture
        jmp     FallHeavily
Strains:
        lda     FrameCount
        ani     1
        add     c
        jmp     ShowPicture
        .fi
BeginsCrouch:
        lxi     h,11
        shld    MyAct            ; and MyTimer
WillFly:
        mvi     a,DUCKS
        call    ShowPicture
        mvi     b,CROUCHLASTS
        call    MyTime
        rc
        lxi     h,12
        shld    MyAct
        ret
FliesOff:
        mvi     a,SPRINGS
        call    ShowPicture
        lxi     d,-FLIGHT
        call    MoveUpBy
        rp
        jmp     ShakeHouse
        .do     CHAPTER<5
IsBeaten:
        lxi     h,21
        shld    MyAct            ; and MyTimer
        mvi     a,SND72
Trembles:
        mvi     a,ISHURT
        call    ShowPicture
        lda     FrameCount
        ani     1
        lxi     d,32
        jz      TrembleRight
        lxi     d,-32
TrembleRight:
        lhld    MyX
        dad     d
        shld    MyX
        call    FallHeavily
        ani     FLOOR
        rz
        mvi     b,HOLDLASTS
        call    MyTime
        rc
        jmp     BeginsCrouch
        .fi

        .do     CHAPTER=4
; 40: he sees what will become of him. 42: it does.
IsFrightened:
        ani     2                ; of 19 or 21
        jnz     HisFace
        lda     FrameCount
        ani     1
        sta     MyPicture        ; 0 for none
        rz
HisFace:
        mvi     a,ISHURT
        jmp     ShowPicture
        .fi
        .do     CHAPTER>3
; He falls through the ceiling, and lands.
FALLSTHROUGH .eq 13              ; frames before anything stops him
ActArrives:
        call    SeeRival
        lda     MyAct
        ora     a
        jnz     HasLandedHere
        mvi     a,SPRINGS
        call    ShowPicture
        mvi     b,FALLSTHROUGH
        call    MyTime
        jnc     FallsOnFloor
        lxi     h,MyYM
        mov     a,m
        adi     BALROGFALL
        mov     m,a
        jmp     Drift
FallsOnFloor:
        call    FallHeavily
        .el
; He bursts in, hops, and lands.
ActArrives:
        lda     MyAct
        ora     a
        jnz     HasArrived
        inr     a
        sta     MyAct
        lhld    MyY
        lxi     d,10*32
        dad     d
        shld    MyY
        mvi     a,-14&$ff
        sta     MyYM
        call    ShakeHouse
        mvi     a,1
HasArrived:
        dcr     a
        jnz     HasLandedHere
        mvi     a,SPRINGS
        call    ShowPicture
        lda     FrameCount
        ani     1
        adi     2
        mov     c,a
        call    FallMe
        .fi
        ani     FLOOR
        rz
        lxi     h,2
        shld    MyAct            ; and MyTimer
        jmp     ShakeHouse
HasLandedHere:
        mvi     b,5
        call    MyTime
        mvi     a,DUCKS
        jc      ShowPicture
        dcr     m                ; it does not go on counting
        xra     a
        jmp     ShowPicture
        .fi

        .do     CHAPTER=1
; Misery appears and hovers. 13: she comes down. 15: she lifts her hand, and a bubble
; comes out of it. 20: she flies off.
APPEARLASTS .eq 10
LIFTSFOR .eq    16
BUBBLEAFTER .eq 9
ActMisery:
        lda     MyAct
        ora     a
        jz      FadesIn
        dcr     a
        jz      IsFadingIn
        sui     10
        jz      Hovers
        sui     2
        jz      ComesDown
        dcr     a
        rz                       ; 14: she stands
        dcr     a
        jz      LiftsHand
        dcr     a
        jz      HandIsUp
        call    FlyUp            ; 20
        rm
        xra     a
        jmp     ShowPicture
FadesIn:
        inr     a
        sta     MyAct
        lda     MyY+1
        sta     MyCount
        mvi     a,APPEARLASTS
        sta     MyShock          ; so that she blinks
        mvi     a,13
        sta     MyYM
IsFadingIn:
        lda     MyShock
        ora     a
        mvi     a,0
        jnz     ShowPicture
        mvi     a,11
        sta     MyAct
Hovers:
        xra     a
        call    ShowPicture
        lda     FrameCount
        ani     1
        adi     2
        mov     c,a
        mvi     b,13
        jmp     SwingBack
ComesDown:
        mvi     c,CRITTERFALL
        >FALLSTO
        rz
        mvi     a,SND23
HandDown:
        mvi     a,14
        sta     MyAct
        mvi     a,1
        jmp     ShowPicture
LiftsHand:
        lxi     h,16
        shld    MyAct            ; and MyTimer
        mvi     a,2
        call    ShowPicture
HandIsUp:
        mvi     b,LIFTSFOR
        call    MyTime
        jnc     HandDown
        cpi     BUBBLEAFTER
        rnz
        mvi     a,SND21
        call    StoreMe
        lhld    Slot
        push    h
        lxi     h,31*THINGSIZE+Things ; free in this room, which has 11
        shld    Slot
        lhld    MyY
        lxi     d,-512
        dad     d
        shld    MyY
        xra     a
        sta     MyEvent
        mvi     a,KIND66
        call    BecomeKind
        call    StoreMe
        pop     h
        shld    Slot
        jmp     LoadMe

; The bubble goes to Toroko, a quarter of the way each frame, and takes her along.
FLOATS  .eq     12               ; an act of the two
DIPS    .eq     15               ; how fast they go down at first
ActBubble:
        lda     MyAct
        ora     a
        jnz     FloatOff
        lxi     h,Things
        lxi     d,THINGSIZE
        mvi     a,KIND60
FindToroko:
        cmp     m
        jz      TorokoFound
        dad     d
        jmp     FindToroko
TorokoFound:
        push    h
        inx     h
        inx     h
        lxi     d,MyX
        mvi     c,2              ; C = 0 once it is there in both ways
        call    GoQuarter
        call    GoQuarter
        pop     h
        mov     a,c
        ora     a
        rnz
        push    h                ; the same place for both, and the same act
        inx     h
        inx     h
        lxi     d,MyX
        mvi     c,4
CopyPlace:
        mov     a,m
        stax    d
        inx     h
        inx     d
        dcr     c
        jnz     CopyPlace
        pop     h
        lxi     d,THINGACT
        dad     d
        mvi     a,FLOATS
        mov     m,a
        sta     MyAct
        lxi     d,THINGYM-THINGACT
        dad     d
        mvi     a,DIPS
        mov     m,a
        sta     MyYM
        ret
; Bring the place at DE nearer to that at HL. C = one less if it was within 4 pixels.
; Both go on to the next.
GoQuarter:
        push    h
        push    d
        mov     a,m
        inx     h
        mov     h,m
        mov     l,a
        xchg
        mov     a,m
        inx     h
        mov     h,m
        mov     l,a
        xchg
        call    Subtract         ; HL = how far it is
        mov     a,l
        adi     128
        mov     a,h
        aci     0
        jnz     StillFar
        dcr     c
StillFar:
        call    Halve
        call    Halve
        dad     d
        xchg
        pop     h
        mov     m,e
        inx     h
        mov     m,d
        inx     h
        xchg
        pop     h
        inx     h
        inx     h
        ret
        .fi
Halve:
        mov     a,h
        ral
        mov     a,h
        rar
        mov     h,a
        mov     a,l
        rar
        mov     l,a
        ret
        .do     CHAPTER=1

; Toroko and the bubble rise to the left, and Misery straight up.
FloatOff:
        lda     MyYM
        call    ToPlace
        call    Halve
        xchg
        lhld    MyX
        dad     d
        shld    MyX
FlyUp:
        lda     MyYM
        sui     BALROGFALL
        jp      NotYetFast
        cpi     -TOPFALL&$ff
        jnc     NotYetFast
        mvi     a,-TOPFALL&$ff
NotYetFast:
        sta     MyYM
        call    ToPlace
        xchg
        .fi
        .do     CHAPTER=2
        .el
        .do     WEST
        .el
; Add DE to my height. Under the roof, where he does not see it, I am gone, and M.
        .do     RUIN+PIGNONS+UNDEAD+DEPTHS+BALLOS+ORB ; nobody needs that there
        .el
MoveUpBy:
        lhld    MyY
        dad     d
        shld    MyY
        mov     a,h
        cpi     2
        rnc
        call    RemoveMe
        ori     $80
        ret
        .fi
        .fi
        .fi

        .do     CHAPTER=1
; Toroko comes out of the floor with a stick and runs to and fro. The first shot that hits her
; after a while makes her fall. Then he can talk to her.
JUMPSOUT .eq    46
FALLSBACK .eq   49
HITFROM .eq     11               ; frames
TURNSAT .eq     16
TURNSAGAIN .eq  13
FALLS   .eq     10               ; acts of kind 60, after those that scripts name
LIES    .eq     11
ActAttacks:
        call    TakesTurns
        mvi     a,255            ; no shot takes life from her
        sta     MyLife
        lxi     h,MyAct
        mov     a,m
        ora     a
        jnz     IsOut
        inr     m
        mvi     a,-JUMPSOUT&$ff
        sta     MyYM
IsOut:
        lda     MyAct
        cpi     3
        jz      RunsAbout
        mvi     a,13
        call    GoAhead
        lda     MyYM
        ora     a
        jp      ComesOut
        push    psw              ; as long as she rises nothing stops her
        call    ToPlace
        xchg
        call    MoveUpBy
        lda     MyXM
        call    ToPlace
        xchg
        lhld    MyX
        dad     d
        shld    MyX
        pop     psw
        adi     CRITTERFALL
        sta     MyYM
        ret
ComesOut:
        mvi     c,CRITTERFALL
        >FALLSTO
        jz      NotHitYet
        lxi     h,3
        shld    MyAct            ; and MyTimer
NotHitYet:
        xra     a
        sta     MyShock
        ret
RunsAbout:
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     TURNSAT
        jc      GoesOn
        mvi     m,TURNSAGAIN
        call    TurnRound
GoesOn:
        call    MySpeed
        adi     CRITTERFALL
        cpi     CHARGESPEED
        jc      RunsFaster
        mvi     a,CHARGESPEED
RunsFaster:
        call    WalkOnly
        lda     MyTimer
        cpi     HITFROM
        jc      NotHitYet
        lda     MyShock
        ora     a
        rz
        mvi     a,KIND60
        call    BecomeKind
        lxi     h,FALLS
        shld    MyAct            ; and MyTimer
        mvi     a,-FALLSBACK&$ff
        sta     MyYM
        jmp     ShowFallen
; Go A forward, and fall.
WalkOnly:
        call    GoAhead
        mvi     c,CRITTERFALL
        jmp     FallMe

; More acts of kind 60, from ActKnocked. A = the act, from 8 on. 8: Toroko hops.
HOPSBY  .eq     29
TorokoActs:
        cpi     8
        jnz     NoNewHop
        inr     a
        sta     MyAct
        mvi     a,-HOPSBY&$ff
        sta     MyYM
        mvi     a,9
NoNewHop:
        cpi     LIES
        rz
        jnc     FloatOff
        cpi     FALLS
        jz      FallsDown
        mvi     a,1
        call    ShowPicture
        mvi     c,CRITTERFALL
        >FALLSTO
        rz
        xra     a
        sta     MyAct
        jmp     ShowPicture
FallsDown:
        mvi     a,13
        call    WalkOnly
        ani     FLOOR
        jz      ShowFallen
        mvi     a,LIES
        sta     MyAct
        lda     MyBits
        ori     RUNSONDOWN
        sta     MyBits
ShowFallen:
        mvi     a,2
        jmp     ShowPicture
        .fi

        .do     UNDEAD+DEPTHS+ORB
        .el
; The Shack's door. The way it faces says whether it is open. In the Shelter it bursts.
ActOpens:
        .do     CHAPTER=5
        lda     MyAct
        ora     a
        jnz     DoorBursts
        .fi
        >WHICHWAY
        jz      ShowPicture
        mvi     a,1
        jmp     ShowPicture

        .fi
        .do     WEST
        .el
        .do     CHAPTER=7+NEST+VILLAGE+HASPIECES-DEPTHS-BALLOS-ORB ; nobody has that much of it there
        .el
; Balrog's life on the panel, a star for every 3, or half of Igor's, one for every 8, or one for every 12 in
; Grasstown. BossShown is what it shows.
BOSSLINE .eq    6
BOSSSTARS .eq   20
        .do     CHAPTER=1
STARWORTH .eq   3
        .fi
        .do     CHAPTER=2
STARWORTH .eq   8
        .fi
        .do     CHAPTER=4
STARWORTH .eq   12
        .fi
        .do     CHAPTER=6
STARWORTH .eq   10               ; half of Omega's
        .fi
        .do     CHAPTER=8
STARWORTH .eq   13               ; half of Toroko's
        .fi
        .do     CHAPTER=9
STARWORTH .eq   8                ; half of the ghost's
        .fi
        .do     GIANT
STARWORTH .eq   10               ; a quarter of either's
        .fi
        .do     CORE
STARWORTH .eq   9                ; a quarter of the Core's
        .fi
        .do     RIVER
STARWORTH .eq   5                ; a quarter of Ironhead's
        .fi
        .do     RUIN
STARWORTH .eq   13               ; half of the Sisters'
        .fi
        .do     DEPTHS
STARWORTH .eq   9                ; a quarter of the Heavy Press's
        .fi
        .do     BALLOS
STARWORTH .eq   13               ; and of his
        .fi
        .do     ORB
STARWORTH .eq   10               ; a quarter of his now
        .fi
ShowBoss:
        .do     CHAPTER=4
        lda     MyLife
; The same for a life of A.
ShowLife:
        mov     b,a
        lda     ScriptOn
        ora     a
        rnz
        lxi     h,BossShown
        mov     a,b
        .el
        lda     ScriptOn
        ora     a
        rnz
        lxi     h,BossShown
        lda     MyLife
        .fi
        cmp     m
        rz
        mov     m,a
        push    psw
        lxi     h,BossText
        .do     CHAPTER=6
        lda     MyKind
        cpi     KIND118
        jnz     IsOmega
        lxi     h,CurlyText
IsOmega:
        .fi
        .do     GIANT
        lda     Monster+1
        ora     a
        jnz     IsMonsterX
        lxi     h,BalrogText
IsMonsterX:
        .fi
        mvi     c,BOSSLINE
        call    PanelText
        mvi     c,BOSSLINE+1
        call    GoToLine
        pop     psw
        mov     c,a
        mvi     b,BOSSSTARS
BossStar:
        mov     a,c
        .do     CHAPTER=1
        dcr     a
        mvi     a,32
        jm      ShowStar
        mov     a,c
        sui     STARWORTH
        .el
        ora     a                ; more than 127 is no negative number
        mvi     a,32
        jz      ShowStar
        mov     a,c
        sui     STARWORTH
        jnc     MoreStars
        xra     a
MoreStars:
        .fi
        mov     c,a
        mvi     a,42             ; *
ShowStar:
        call    PrintLetter
        dcr     b
        jnz     BossStar
        ret
        .fi
        .fi
        .do     CHAPTER=1        ; that of chapter 2 is in tools/corridor.py
BossText .az    "Balrog"
        .fi
