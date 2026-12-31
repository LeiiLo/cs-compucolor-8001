; What moves in Egg Corridor and its rooms, and what those of Grasstown need of that. From chapter 2 on.
        .do     CHAPTER=2+RUIN

; The lift of the Observation Room waits 47 frames before each of its four ways: up two
; floors of four tiles, then down again.
LIFTWAITS .eq   47
LIFTTIME .eq    20
LIFTSTEP .eq    102              ; a place's units in a frame: 8 of the 2,048 are missing
ActLift:
        lxi     h,MyTimer
        inr     m
        lda     MyAct            ; 1 and 3 up, 5 and 7 down, the others wait
        rrc
        jc      LiftGoes
        mov     a,m
        cpi     LIFTWAITS
        jc      LiftIsHere
        jmp     NextWay
LiftGoes:
        ani     2
        lxi     d,LIFTSTEP
        jnz     LiftSinks
        lxi     d,-LIFTSTEP
LiftSinks:
        lhld    MyY
        dad     d
        shld    MyY
        lda     MyTimer
        cpi     LIFTTIME
        jc      LiftIsHere
        lxi     d,16             ; to the whole tile, which is 8 off
        dad     d
        mvi     l,0
        shld    MyY
NextWay:
        lxi     h,MyTimer
        mvi     m,0
        lxi     h,MyAct
        inr     m
        mov     a,m
        ani     7
        mov     m,a
LiftIsHere:
        lhld    MyX
        shld    LiftX
        lhld    MyY
        shld    LiftY
        lda     Aboard
        ora     a
        rz                       ; else he goes with it
; Stand him on the lift: his middle is a tile above its.
OntoLift:
        lhld    LiftY
        mov     a,h
        ora     a
        rar
        dcr     a
        sta     TileY
        mov     a,h
        ani     1
        mov     h,a
        dad     h
        dad     h
        dad     h
        dad     h
        shld    OffsetY
        ret

; After each of his steps: the lift holds him up, stops his head, and pushes him away from
; its sides, by the original's rules for things that are solid to all of him.
LiftHolds:
        xra     a
        sta     Aboard
        lda     LiftY+1
        ora     a
        rz
        call    PlaceSelf
        lhld    LiftX
        xchg
        lhld    SelfX
        lxi     b,16*256+16
        call    IsWithin
        jnc     BesideLift
        lhld    LiftY
        xchg
        lhld    SelfY
        lxi     b,17*256+$fb     ; from 17 to 5 above it
        call    IsWithin
        jnc     UnderLift
        lda     Touching
        ani     FLOOR
        rnz
        lhld    PlayerYM
        mov     a,h
        ora     a
        rm
        ora     l
        rz
        lxi     h,0
        shld    PlayerYM
        lxi     h,Touching
        mov     a,m
        ori     FLOOR
        mov     m,a
        mvi     a,1
        sta     Aboard
        jmp     OntoLift
UnderLift:
        lhld    SelfY
        lxi     d,-384           ; from 8 to 16 below it
        dad     d
        xchg
        lhld    LiftY
        xchg
        lxi     b,4*256+4
        call    IsWithin
        jnc     BesideLift
        lda     PlayerYM+1
        ora     a
        rp
        lxi     h,0
        shld    PlayerYM
        ret
BesideLift:
        lhld    LiftY
        xchg
        lhld    SelfY
        lxi     b,14*256+13
        call    IsWithin
        rnc
        lhld    LiftX
        xchg
        lhld    SelfX
        push    h
        push    d
        lxi     b,18*256+19
        call    IsWithin
        pop     d
        pop     h
        rnc
        call    Subtract
        ora     a
        lhld    PlayerXM
        jp      PushAway
        call    Negate
        call    PushAway
        lhld    PlayerXM
        call    Negate
        shld    PlayerXM
        ret
; Up to $200 faster, but not if HL is as fast as that.
PushAway:
        mov     a,h
        ora     a
        jm      PushOn
        cpi     2
        jnc     Pushed
PushOn:
        inr     h
        inr     h
Pushed:
        shld    PlayerXM
        ret

        .fi
        .do     CHAPTER=2
; ---- The enemies of the corridor.

; Behemoths walk to and fro. Shot at, one stops, and if it is shot again by the time that it
; looks up it charges.
BEHEMOTHWALK .eq 13
BEHEMOTHRUN .eq 51
BEHEMOTHSTOPS .eq 12             ; frames
BEHEMOTHRUNS .eq 63
RUNHARM .eq     5
DUST    .eq     3*32             ; how far below its middle
ActBehemoth:
        lxi     h,MyTimer
        inr     m
        mov     c,m
        lda     MyAct
        dcr     a
        jz      BehemothStopped
        jp      BehemothCharges
        lda     MyX              ; a step for every 4 of our pixels
        ral
        lda     MyX+1
        ral
        ani     3
        call    ShowPicture
        lda     MyShock
        ora     a
        lxi     h,1
        cnz     BehemothTurnsTo
        mvi     a,BEHEMOTHWALK
        jmp     WalkAlong
BehemothTurnsTo:
        shld    MyAct            ; and MyTimer
        ret
BehemothStopped:
        mov     a,c
        cpi     BEHEMOTHSTOPS
        jc      StaysPut
        lxi     h,0
        lda     MyShock
        ora     a
        jz      BehemothTurnsTo
        mvi     l,2
        jmp     BehemothTurnsTo
StaysPut:
        mvi     a,4
        call    ShowPicture
        mvi     a,BEHEMOTHWALK*2
SlowsDown:
        ora     a
        rar
        dcr     c
        jnz     SlowsDown
        jmp     WalkAlong
BehemothCharges:
        mov     a,c
        cpi     BEHEMOTHRUNS
        lxi     h,0
        jnc     BehemothTurnsTo
        ani     2
        rrc
        adi     5
        call    ShowPicture
        lda     MyTimer
        ani     3
        jnz     KeepsCharging
        mvi     a,3
        sta     Shake
        mvi     a,SND26
        lhld    MyY
        push    h
        lxi     d,DUST
        dad     d
        shld    MyY
        lxi     d,0
        mvi     a,KIND4
        call    SendThing
        pop     h
        shld    MyY
KeepsCharging:
        mvi     a,BEHEMOTHRUN
        jmp     WalkAlong

; He touches a Behemoth, which does B of harm to who is in its way. Its back throws him off.
ONITSBACK .eq   13*32
HurtsAhead:
        lhld    SelfY
        xchg
        lhld    MyY
        call    Subtract
        mov     a,h
        ora     a
        jm      NotOnBack
        lxi     d,-ONITSBACK
        dad     d
        jnc     NotOnBack
        lda     PlayerYM+1
        ora     a
        rm
        lxi     h,-$200
        shld    PlayerYM
        ret
NotOnBack:
        lhld    SelfX
        xchg
        lhld    MyX
        call    Subtract
        lda     MyXM
        ora     a
        rz
        xra     h
        rp                       ; it goes away from him
        lda     MyAct
        cpi     2
        mov     a,b
        jnz     HarmHim
        mvi     a,RUNHARM
        jmp     HarmHim

; A Beetle flies from wall to wall, and rests at each.
BEETLESPEED .eq 51
BEETLETIME .eq 19
ActBeetle:
        lxi     h,MyAct
        mov     a,m
        ora     a
        jnz     BeetleRests
        call    Flutters
        inr     a
        call    ShowPicture
        mvi     b,BEETLESPEED
        call    Hasten
        call    MoveSlowed
        ani     WALL
        rz
        lxi     h,1
        shld    MyAct            ; and MyTimer
        xra     a
        sta     MyXM
        jmp     TurnRound
BeetleRests:
        xra     a
        call    ShowPicture
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     BEETLETIME
        rc
        dcx     h
        mvi     m,0
        ret
        .fi
        .do     CHAPTER=2+RUIN
; A = 0 and 1 in turns.
Flutters:
        lda     FrameCount
        rrc
        ani     1
        ret

        .do     CHAPTER=2
; Basil runs along below him, and turns when he is far behind.
BASILSPEED .eq  77
BASILFAR .eq  192              ; pixels
BASILROW .eq    14
ActBasil:
        call    TakesTurns
        lhld    SelfX
        xchg
        lhld    MyX
        call    Subtract
        lda     MyAct            ; FOLLOWS, and 1 to the right
        ani     1
        cz      Negate
        mov     a,h
        sui     BASILFAR/8
        cpi     $80-24
        cc      BasilTurns
        lda     MyAct
        ani     1
        call    FaceRight
        lxi     b,BASILSPEED*256+10
        call    HastenBy
        ral                      ; he looks where he goes
        cmc
        sbb     a
        call    FaceRight
        call    MoveMe
        ani     WALL
        rz
        xra     a
        sta     MyXM
BasilTurns:
        lda     MyAct
        xri     1
        sta     MyAct
        ret
; He is in each part of the corridor, and where he is told by where Quote is.
PlaceBasil:
        call    FindSeams
        rc
        lxi     h,Things
        shld    Slot
        lxi     h,0
        shld    MyBits           ; and MyFlag
        lxi     h,KIND7
        shld    MyKind           ; and MyEvent
        mov     a,l
        call    BecomeKind
        mvi     a,FOLLOWS
        sta     MyAct
        lhld    SelfX
        shld    MyX
        lxi     h,BASILROW*512
        shld    MyY
        jmp     StoreMe

        .fi
; Two that are not there until he passes their place. Then they come from beyond the view and
; follow him, up and down about the height of that place.
FARAWAY .eq     $2000            ; 16 tiles
FOLLOWSPEED .eq 38
FOLLOWBOUNCE .eq 26
        .do     RUIN
FOLLOWSWING .eq 26
        .el
FOLLOWSWING .eq 13
        .fi
SHOOTSAFTER .eq 49
BLINKSAFTER .eq 38
SHOTREACH .eq 20              ; half tiles
        .do     RUIN
BASU    .eq     KIND208
BASUSHOT .eq    KIND209
        .el
BASU    .eq     KIND58
BASUSHOT .eq    KIND84
        .fi
ActFollower:
        .do     RUIN
        call    PeekKeys         ; there can be a dozen things around
        .fi
        lda     MyAct
        ani     FOLLOWS
        jnz     ItFollows
        lxi     b,16*256+16
        lhld    MyX
        xchg
        lhld    SelfX
        call    IsWithin
        jc      ComesNow
        mvi     a,UNSEEN
        sta     MyAct
        xra     a
        sta     MyPicture
        pop     h                ; neither seen nor touched
        call    StoreMe
        jmp     TooFar
ComesNow:
        lxi     h,FOLLOWS
        shld    MyAct            ; and MyTimer
        lda     MyY+1
        sta     MyCount
        mvi     a,-FOLLOWSWING&$ff
        sta     MyYM
        mvi     a,FOLLOWSPEED
        call    GoAhead
        ora     a
        lxi     d,-FARAWAY
        jp      ComesFromLeft
        lxi     d,FARAWAY
ComesFromLeft:
        lhld    SelfX
        dad     d
        shld    MyX
        ret
ItFollows:
        call    Flutters
        call    ShowPicture
        call    FaceHim
        mvi     b,FOLLOWSPEED
        call    Hasten
        lda     FrameCount       ; 1.25 a frame
        ani     3
        lxi     b,FOLLOWSWING*256+1
        jnz     SwingsBy
        inr     c
SwingsBy:
        lxi     h,MyCount
        lda     MyY+1
        cmp     m
        jc      BelowThat
        xra     a
        sub     c
        mov     c,a
BelowThat:
        lda     MyYM
        call    Quicken
        sta     MyYM
        lda     MyKind
        cpi     BASU
        jnz     DriftSlowed
; Only a Basu stops at walls, and shoots.
        call    MoveSlowed
        ani     WALL
        jz      NoWallThere
        lda     MyXM
        ora     a
        mvi     a,-FOLLOWBOUNCE&$ff
        jp      BouncesBack
        mvi     a,FOLLOWBOUNCE
BouncesBack:
        sta     MyXM
NoWallThere:
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     BLINKSAFTER
        rc
        push    h
        lda     FrameCount
        ani     1
        mvi     a,2
        cnz     ShowPicture
        pop     h
        mov     a,m
        cpi     SHOOTSAFTER
        rc
        .do     RUIN             ; twice there, and three times as fast
        jz      ShootsNow
        cpi     SHOOTSAFTER+3
        rc
        .fi
        mvi     m,0
ShootsNow:
        lhld    MyX
        xchg
        lhld    SelfX
        call    Subtract
        mov     a,h
        adi     SHOTREACH
        cpi     2*SHOTREACH
        rnc
        call    AimAtHim
        .do     RUIN
        call    Thrice
        .fi
        mvi     a,BASUSHOT
        jmp     SendThing

        .fi
        .do     WEST
        .el
        .do     CHAPTER<6+RUIN
; Its shot ends at walls, as Igor's and Balrog's do.
        .do     CHAPTER=2
SHOTLASTS .eq   60
        .el
SHOTLASTS .eq   47
        .fi
ActFlying:
        .do     CHAPTER=4
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     SHOTLASTS
        jnc     RemoveMe
; One of the frog's balls flies on until it is at a wall.
ActBall:
        call    TakesTurns
        .el
        call    TakesTurns
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     SHOTLASTS
        jnc     RemoveMe
        .fi
        call    MoveMe
        ora     a
        rz
        jmp     RemoveMe
        .fi
        .fi
        .do     FEWHIDDEN+RIVER+RUIN  ; 2, 6, 13 and 15

; An item in a wall.
ActHidden:
        mvi     a,STAYSHID
        sta     MyAct
        ret

; It had more life than ours can have, but this is how much it could lose. What falls out stays.
LeaveHidden:
        lda     MyBits
        push    psw
        call    RemoveMe
        pop     psw
        ani     FACESRIGHT
        mvi     a,KIND87
        jz      LeaveThat
        mvi     a,KIND86
LeaveThat:
        call    BecomeKind
        mvi     a,1
        jmp     FaceRight

        .fi
        .do     CHAPTER=2+RUIN
; Go faster the way it faces, by 2.5 a frame, but no faster than B.
Hasten:
        lda     FrameCount
        ani     1
        adi     2
        mov     c,a
        .fi
        .do     PIGNONS+DEPTHS+BALLOS+ORB
        .el
; The same, by C. A = MyXM.
HastenBy:
        >WHICHWAY
        jnz     HastenRight
        sub     c
        mov     c,a
HastenRight:
        lda     MyXM
        call    Quicken
        sta     MyXM
        ret
        .fi
; A = the speed A and C more, but no more than B either way.
Quicken:
        add     c
        jm      GoesBackwards
        cmp     b
        rc
        mov     a,b
        ret
GoesBackwards:
        add     b
        jp      NotSoFast
        xra     a
NotSoFast:
        sub     b
        ret

        .do     DRY-RUIN-CLIFF+PIGNONS ; parts 3B and 4A
        .el
; Move, half as far while it is hurt. A = what was touched.
MoveSlowed:
        lxi     h,MoveMe
        .do     CHAPTER=2+RUIN
        jmp     SlowedBy
; The same through walls.
DriftSlowed:
        lxi     h,Drift
        .fi
SlowedBy:
        shld    SlowedDoes+1
        lhld    MyXM             ; and MyYM
        push    h
        lda     MyShock
        ora     a
        jz      SlowedDoes
        mov     a,l
        ral
        mov     a,l
        rar
        sta     MyXM
        mov     a,h
        ral
        mov     a,h
        rar
        sta     MyYM
SlowedDoes:
        call    Drift
        pop     h
        shld    MyXM
        ret
        .fi
Drift:
        lda     MyXM
        lxi     h,MyX
        call    DriftAlong
        lda     MyYM
        lxi     h,MyY
DriftAlong:
        push    h
        call    ToPlace
GoesOnBy:                        ; what HL says, to the place whose address is on the stack
        xchg
        pop     h
        mov     a,m
        add     e
        mov     m,a
        inx     h
        mov     a,m
        adc     d
        mov     m,a
        ret

        .do     CHAPTER=3
        .el
; Put a thing of kind A where Me is, that goes with speeds E across and D down. Without a free
; slot there is none.
        .do     CHAPTER=6
        .el
SendThing:
        push    d
        push    psw
        call    StoreMe
        pop     b
        pop     d
        .fi
        .do     EAST
; The same for kind B, where Me has gone since StoreMe. Afterwards Me is again as it was stored.
SendStored:
        .fi
        lhld    Slot
        push    h
        push    d
        push    b
        call    FreeSlot
        pop     b
        pop     h
        jc      NotSent
        push    h
        lxi     h,0
        shld    MyKind           ; and MyEvent
        shld    MyBits           ; and MyFlag
        mov     a,b
        call    BecomeKind
        pop     h
        shld    MyXM
        call    StoreMe
NotSent:
        pop     h
        shld    Slot
        call    LoadMe
        lda     MyKind
        jmp     FindKind         ; and MyRecord

        .do     AIMED-DEPTHS-BALLOS-ORB
; E and D = speeds across and down towards him, 51 together, or half as fast in Grasstown, a little beside. The Red Demon's are twice as fast.
; How far he is comes from the greater of the two ways and 3 eighths of the other.
AimAtHim:
        lxi     h,SelfX
        lxi     d,MyX
        call    HowFar
        sta     AimsAcross
        push    psw
        lxi     h,SelfY
        lxi     d,MyY
        call    HowFar
        sta     AimsDown
        call    WithoutSign
        mov     c,a
        pop     psw
        call    WithoutSign
        cmp     c
        jnc     IsGreater
        mov     b,c
        mov     c,a
        mov     a,b
IsGreater:
        .do     THRONE           ; it must not hang where it is if he is there, too
        ora     a
        jnz     IsApart
        inr     a
        sta     AimsAcross
IsApart:
        .fi
        mov     b,a              ; the greater, and C the other
        mov     a,c
        rrc
        rrc
        rrc
        ani     $1f
        mov     c,a
        add     a
        add     c
        add     b
        mov     b,a
        rrc
        rrc
        ani     $3f
        add     b
        inr     a
        mov     b,a              ; 64/51 of that
        lda     AimsDown
        call    AimSpeed
        push    psw
        lda     AimsAcross
        call    AimSpeed
        mov     e,a
        pop     psw
        mov     d,a
        ret
; A = how many of our pixels, with its sign, from the place at DE to that at HL.
HowFar:
        ldax    d
        mov     c,a
        mov     a,m
        sub     c
        mov     c,a
        inx     h
        inx     d
        ldax    d
        mov     b,a
        mov     a,m
        sbb     b
        .do     CORE             ; it can be further away than this can say: as far as that goes, then
        mov     h,a
        adi     $20
        cpi     $40
        jc      IsInReach
        cpi     $a0
        mvi     a,127
        rc
        mvi     a,-127&$ff
        ret
IsInReach:
        mov     a,h
        .fi
        mov     h,a
        mov     l,c
        dad     h
        .do     THRONE           ; half as many: Misery is up to 30 tiles from him
        .el
        dad     h
        .fi
        mov     a,h
        ret
WithoutSign:
        ora     a
        rp
        cma
        inr     a
        ret
; A = 64*A/B, and from -4 to 3 more. On the Balcony and after it 102*A/B, and from -8 to 7 more. In Grasstown 32*A/B, and from -8 to 7 more, but not along the way it
; flies: so it is no faster or slower. In the ruined Egg Corridor 32*A/B, and from -4 to 3 more: a pixel a tick.
AimSpeed:
        mov     c,a
        call    WithoutSign
        .do     EAST
        mvi     d,LOWER-RUIN+MANYTHINGS+THRONE+5
        mvi     e,0
        .el
        .do     CHAPTER=2
        lxi     d,6*256
        .el
        mvi     d,6
        mvi     e,0
        .fi
        .fi
NextBit:
        add     a
        jc      BitIsSet
        cmp     b
        cmc
        jnc     BitIsKnown
BitIsSet:
        sub     b
        stc
BitIsKnown:
        mov     h,a
        mov     a,e
        ral
        mov     e,a
        mov     a,h
        dcr     d
        jnz     NextBit
        .do     LOWER-RUIN-THRONE+UNDEAD
        mvi     d,0              ; they do it well
        .el
        push    d
        call    Random
        pop     d
        .do     EAST
        ani     RUIN*-8+15
        sui     RUIN*-4+8
        mov     d,a
        mov     a,e
        cpi     42*THRONE+19     ; of 102, or of 25: across the way it flies, only
        jc      AimsBeside
        mvi     d,0
AimsBeside:
        .el
        ani     7
        sui     4
        mov     d,a
        .fi
        .fi
        mov     a,c
        ora     a
        mov     a,e
        jp      AimsForward
        cma
        inr     a
AimsForward:
        add     d
        ret
        .fi
        .fi
