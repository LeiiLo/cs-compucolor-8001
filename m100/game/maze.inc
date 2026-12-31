; The Labyrinth's first part. Each routine moves Me by a frame, as in enemies.inc. Speeds are in eighths of an original pixel a frame.

        .do     GIANT
; Booster lies there. 10: he falls down the shaft. 20: he flickers, and is gone.
BOOSTERFALL .eq 10
FLICKERSFOR .eq 31               ; frames
ActBooster:
        lda     MyAct
        cpi     10
        mvi     a,1
        jc      ShowPicture
        jnz     Flickers
        dcr     a
        call    ShowPicture
        mvi     c,BOOSTERFALL
        jmp     FallMe
Flickers:
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     1
        mvi     a,SND29
        mov     a,m
        cpi     FLICKERSFOR
        jnc     RemoveMe
        ani     1
        call    ShowPicture
        lda     MyTimer
        ani     1
        rnz
        sta     MyPicture        ; none
        ret
        .fi

; Who only lies or stands there.
        .do     RUIN+UNDEAD+DEPTHS+BALLOS+ORB
        .el
ActPerson:
        .do     CORE             ; Curly mostly, and the disk. 3: she walks. 20: she turns away. 30: she lies there. 40: so she does until she fights
PERSONWALKS .eq 26               ; eighths of a pixel in a frame
LIESFOR .eq     234              ; three of four frames
        lda     MyAct
        lxi     d,0              ; D = how fast, E = the picture
        cpi     3
        jnz     PersonStays
        >WHICHWAY
        mvi     d,-PERSONWALKS
        jz      PersonSteps
        mvi     d,PERSONWALKS
PersonSteps:
        lda     FrameCount
        rrc
        ani     1
        mov     e,a
        jmp     PersonIs
PersonStays:
        cpi     20
        jc      PersonIs
        mvi     e,2
        cpi     30
        jc      PersonIs
        mvi     e,4
        cpi     40
        jnz     PersonIs
        lda     FrameCount
        ani     3
        jz      PersonIs
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     LIESFOR
        jnz     PersonIs
        mvi     a,KIND180        ; she gets up, and has no time to talk any more
        sta     MyKind
        mvi     a,WAITSBY
        sta     MyAct
        lxi     h,MyBits
        mov     a,m
        ani     $ff-RUNSONDOWN
        mov     m,a
PersonIs:
        mov     a,d
        sta     MyXM
        mov     a,e
        call    ShowPicture
        mvi     c,CRITTERFALL
        jmp     FallMe
        .el
        xra     a
        jmp     ShowPicture
        .fi
        .fi

        .do     CLINIC+RIVER+PIGNONS
; Curly in her bed, or on the ground by the lake, looks up while he is beside her.
ActInBed:
        lxi     h,MyAct
        mov     a,m
        ora     a
        jnz     IsInBed
        inr     m
        lhld    MyY
        lxi     d,10*32
        dad     d
        shld    MyY
IsInBed:
        .do     RIVER            ; until she is drained her eyes stay shut
        lda     MyBits
        ani     FACESRIGHT
        jz      ShowPicture
        .fi
        mvi     b,32
        lxi     d,16*256+16
        call    HeIsNear
        mvi     a,0
        ral
        jmp     ShowPicture

        .fi

        .do     CLINIC
; Half of the big door. 10: it slides into the wall, until a script takes it away.
LEAFGOES .eq    16               ; frames until there is less of it to be seen
ActLeaf:
        lda     MyAct
        cpi     10
        rnz
        mvi     b,LEAFGOES
        call    MyTime
        push    psw
        ani     3
        mvi     a,SND26
        pop     psw
        rc
        mvi     a,1
        jmp     ShowPicture

; The blocks. They go to and fro from wall to wall, or up and down, and wait at each end until he comes near before them. 0: it waits, 1: it goes.
; In Winds are the slots of those that he may touch: after each of his ticks they hold him, as JudgeHitMyCharNPC4 of the original does.
WINDSIZE .eq    2
MOSTWINDS .eq   4
BLOCKFAST .eq   26
BLOCKGAINS .eq  5
BLOCKBESIDE .eq 25               ; pixels
BLOCKAHEAD .eq  25*16+25
BLOCKQUAKE .eq  3                ; frames
CRUSHES .eq     100
STOODON .eq     24*32            ; he is so far above its middle when he stands on it
HUNGFROM .eq    23*32
PUSHEDOFF .eq   21*32

ActUpright:
        lhld    MyY
        xchg
        lhld    SelfY
        push    h
        push    d
        lhld    MyX
        xchg
        lhld    SelfX
        jmp     GoesOrWaits
ActBlock:
        lhld    MyX
        xchg
        lhld    SelfX
        push    h
        push    d
        lhld    MyY
        xchg
        lhld    SelfY
GoesOrWaits:
        lda     MyAct
        ora     a
        jnz     BlockGoes
        lxi     b,BLOCKBESIDE*256+BLOCKBESIDE
        call    IsWithin
        pop     d
        pop     h
        jnc     BlockIsNear
        call    Subtract
        >WHICHWAY
        cz      Negate           ; so far is he ahead of it
        lxi     d,BLOCKBESIDE*32
        dad     d
        mov     a,h
        cpi     BLOCKAHEAD/8
        jnc     BlockIsNear
        lxi     h,MyAct
        inr     m
        jmp     BlockIsNear
BlockGoes:
        pop     h
        pop     h
        call    Against          ; does he stand on it?
        cpi     8
        jnz     NotOnIt
        mov     a,e
        cpi     STOODON/32
NotOnIt:
        push    psw
        lhld    MyX
        push    h
        lhld    MyY
        push    h
        call    ItsSpeed
        mvi     c,BLOCKGAINS
        >WHICHWAY
        jnz     GainsSpeed
        mvi     c,-BLOCKGAINS&$ff
GainsSpeed:
        mvi     b,BLOCKFAST
        mov     a,m
        call    Quicken
        mov     m,a
        call    MoveMe
        mov     b,a
        call    ItsSpeed
        mov     a,c
        ana     b
        jz      KeepsGoing
        mvi     m,0              ; it is there
        call    TurnRound
        xra     a
        sta     MyAct
        mvi     a,BLOCKQUAKE
        sta     Shake
KeepsGoing:
        pop     d
        lhld    MyY
        call    Subtract
        mov     b,h
        mov     c,l
        pop     d
        lhld    MyX
        call    Subtract
        pop     psw
        jnz     MayCrush
        xchg                     ; it takes him along
        lhld    SelfX
        dad     d
        shld    SelfX
        lxi     d,OffsetX
        call    PutHim
        lhld    SelfY
        dad     b
        shld    SelfY
        lxi     d,OffsetY
        call    PutHim
MayCrush:
        lda     MyAct
        ora     a
        jz      BlockIsNear
        call    Against          ; is he between it and what stops him?
        mov     b,a
        call    ItsWay           ; on which side of it that is
        cmp     b
        jnz     BlockIsNear
        rlc                      ; from its side to the bit for what he touches with his other
        rlc
        cpi     $10
        jc      KnowSide
        rrc
        rrc
        rrc
        rrc
KnowSide:
        mov     b,a
        lda     Touching
        ana     b
        mvi     a,CRUSHES
        cnz     HarmHim
BlockIsNear:
        lxi     d,60*256+60
        mvi     b,60
        call    HeIsNear
        rnc
        lxi     h,WindCount
        mov     a,m
        cpi     MOSTWINDS
        rnc
        inr     m
        add     a
        adi     #Winds
        mov     e,a
        mvi     d,/Winds
        lhld    Slot
        xchg
        mov     m,e
        inx     h
        mov     m,d
        ret
; HL = its speed, and C = the bits for what stops it.
ItsSpeed:
        lxi     h,MyXM
        mvi     c,WALL
        lda     MyKind
        cpi     KIND149
        rz
        inx     h
        mvi     c,FLOOR+CEILING
        ret
; A = on which side of it he is when it goes for him, as from Against.
ItsWay:
        call    ItsSpeed
        mov     a,c
        cpi     WALL
        mov     a,m
        jz      WayAcross
        ral
        mvi     a,2              ; down
        rnc
        mvi     a,8
        ret
WayAcross:
        ral
        mvi     a,1              ; to the right
        rnc
        mvi     a,4
        ret

; Where he touches the block Me: A = 1 at its right side, 2 from below, 4 at its left, 8 from above, or 0. E = how many pixels he is above it or
; below it.
Against:
        lhld    MyY
        xchg
        lhld    SelfY
        call    Subtract
        lxi     b,22*256+2
        jp      IsBelowIt
        call    Negate
        lxi     b,25*256+8
IsBelowIt:
        call    InPixels
        cmp     b
        jnc     NotAgainst
        mov     e,a
        push    b
        push    d
        lhld    MyX
        xchg
        lhld    SelfX
        call    Subtract
        mvi     c,1
        jp      IsRightOfIt
        call    Negate
        mvi     c,4
IsRightOfIt:
        call    InPixels
        pop     d
        cpi     PUSHEDOFF/32
        mov     b,c
        mov     d,a
        pop     h                ; L = 2 or 8
        jnc     NotAgainst
        cmp     e
        mov     a,b
        rnc                      ; more to the side than up or down
        mov     a,e
        cpi     6
        jc      NotAgainst
        mov     a,l
        ret
NotAgainst:
        xra     a
        ret
; A = the units HL as pixels, or 255.
InPixels:
        mov     a,h
        cpi     4
        mvi     a,255
        rnc
        dad     h
        dad     h
        dad     h
        mov     a,h
        ret

; After each of his ticks.
BlocksHold:
        lda     WindCount
        ora     a
        rz
        lda     Hidden
        ora     a
        rnz
        lxi     h,Winds
        lda     WindCount
NextBlock:
        push    psw
        mov     e,m
        inx     h
        mov     d,m
        inx     h
        push    h
        xchg
        mov     a,m              ; there may be another room by now
        cpi     KIND149
        jz      BlockHolds
        cpi     KIND157
        jnz     BlockHeld
BlockHolds:
        shld    Slot
        call    LoadMe
        call    PlaceSelf
        call    Against
        lxi     h,BlockHeld
        push    h
        rar
        jc      AtItsRight
        rar
        jc      UnderIt
        rar
        jc      AtItsLeft
        rar
        rnc
        lda     Touching
        ani     FLOOR
        rnz
        call    ItsFall
        call    Subtract         ; does he fall faster?
        rm
        ora     l
        rz
        xchg
        shld    PlayerYM
        mvi     b,FLOOR
        lxi     d,-STOODON
        jmp     PutBesideY
UnderIt:
        call    ItsFall
        call    Subtract
        jp      OnlyHisHead
        xchg
        shld    PlayerYM
        mvi     b,CEILING
        lxi     d,HUNGFROM
PutBesideY:
        lhld    MyY
        dad     d
        lxi     d,OffsetY
        jmp     PutAndTouch
OnlyHisHead:
        lxi     h,PlayerYM+1
        mov     a,m
        ora     a
        jp      StruckHead
        lxi     h,0
        shld    PlayerYM
StruckHead:
        mvi     b,CEILING
        jmp     NowTouches
AtItsRight:
        mvi     b,WALLLEFT
        lxi     d,PUSHEDOFF
        push    d
        call    ItsPush
        jp      PutBesideX       ; he goes away from it as fast
        xchg
        shld    PlayerXM
        jmp     PutBesideX
AtItsLeft:
        mvi     b,WALLRIGHT
        lxi     d,-PUSHEDOFF
        push    d
        call    ItsPush
        jm      PutBesideX
        xchg
        shld    PlayerXM
PutBesideX:
        pop     d
        lhld    MyX
        dad     d
        lxi     d,OffsetX
PutAndTouch:
        call    PutHim
NowTouches:
        lxi     h,Touching
        mov     a,m
        ora     b
        mov     m,a
        ret
BlockHeld:
        pop     h
        pop     psw
        dcr     a
        jnz     NextBlock
        ret
; DE = its speed in the units of his, and HL = his.
ItsFall:
        lda     MyYM
        call    AsHis
        lhld    PlayerYM
        ret
; The same across, and M if he goes further to the left than it.
ItsPush:
        lda     MyXM
        call    AsHis
        lhld    PlayerXM
        jmp     Subtract
; DE = 20 times A.
AsHis:
        mov     l,a
        ral
        sbb     a
        mov     h,a
        mov     d,h
        mov     e,l
        dad     h
        dad     h
        dad     d
        dad     h
        dad     h
        xchg
        ret
        .fi
; He is at HL, in units of a place, along OffsetX or OffsetY, which is DE.
        .do     RUIN+PIGNONS+UNDEAD+DEPTHS+BALLOS+ORB ; nobody needs that there
        .el
PutHim:
        push    h
        mov     a,h
        ani     1
        mov     h,a
        dad     h
        dad     h
        dad     h
        dad     h
        xchg
        mov     m,e
        inx     h
        mov     m,d
        inx     h
        pop     d
        mov     a,d
        ora     a
        rar
        mov     m,a
        ret
        .fi

CRITTERPULL .eq 5
        .do     CLINIC+NEST
; A Critter sits and looks up when he is near. When he comes nearer or hits it, it hops, flies for a while, shoots at him twice, and comes down.
HASFLOWN .eq    $20              ; of MyAct
FLIGHTTIME .eq  19               ; frames
ActFlies:
        lda     MyAct
        ani     7
        jz      CritterSits
        dcr     a
        jz      CritterCrouches
        dcr     a
        jz      CritterHops
        dcr     a
        jz      CritterFlies
        mvi     a,2              ; it comes down
        call    ShowPicture
        mvi     c,CRITTERPULL
        call    FallTo
        rz
        mvi     a,HASFLOWN
        sta     MyAct
        xra     a
        sta     MyTimer
        call    ShowPicture
        mvi     a,SND23
        ret
CritterSits:
        mvi     c,CRITTERPULL
        lxi     h,MyTimer
        mov     a,m
        cpi     2
        jnc     HasSat
        inr     m
        call    FallMe
        jmp     KeepsLow
HasSat:
        mvi     b,96
        lxi     d,96*256+32
        call    HeIsNear
        jnc     KeepsLow
        call    FaceHim
        mvi     a,1
        call    ShowPicture
        mvi     b,48
        lxi     d,96*256+32
        call    HeIsNear
        jc      Crouches1
        jmp     IsItHit
KeepsLow:
        xra     a
        call    ShowPicture
IsItHit:
        lda     MyShock
        ora     a
        rz
Crouches1:
        xra     a
        sta     MyTimer
        call    ShowPicture
NextAct:
        lxi     h,MyAct
        inr     m
        ret
CritterCrouches:
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     3
        rc
        mvi     a,-TOPFALL&$ff
        sta     MyYM
        call    FaceHim
        mvi     a,SND30
        call    NextAct
CritterHops:
        mvi     a,2
        call    ShowPicture
        mvi     c,CRITTERPULL
        call    FallMe
        lda     MyYM
        dcr     a
        rm
        cpi     12
        rc
        xra     a
        sta     MyTimer
        call    MyRow
        sta     MyCount
        jmp     NextAct
CritterFlies:
        call    FaceHim
        lda     FrameCount
        ani     1
        adi     3
        call    ShowPicture
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     2
        jz      CritterShoots
        cpi     11
CritterShoots:
        cz      ShootSpark
        call    MyRow            ; up and down about the row where it began
        lxi     h,MyCount
        sub     m
        mov     b,a
        lda     FrameCount       ; 2.5 a frame
        ani     1
        adi     2
        mov     c,a
        mov     a,b
        ora     a
        mov     a,c
        jm      RisesNow
        cma
        inr     a
RisesNow:
        mov     c,a
        mvi     b,26
        lda     MyYM
        call    Quicken
        sta     MyYM
        call    MoveMe
        ani     WALL+CEILING
        jnz     CritterDrops
        lda     MyTimer
        cpi     FLIGHTTIME
        rc
CritterDrops:
        lda     MyAct
        ori     HASFLOWN
        sta     MyAct
        jmp     NextAct
; A = MyY in eighths of 8 pixels, without the 4 tiles that it takes to say more.
MyRow:
        lhld    MyY
        mov     a,l
        ani     $f8
        mov     l,a
        mov     a,h
        ani     7
        ora     l
        rrc
        rrc
        rrc
        ret
ShootSpark:
        mvi     a,KIND148
        .el
        .do     UNDEAD+DEPTHS+BALLOS+ORB
        .el
NextAct:
        lxi     h,MyAct
        inr     m
        ret
        .fi
        .fi
        .do     RIVER+OUTER
        .el
; Send a thing of kind A at him.
ShootAtHim:
        push    psw
        call    AimAtHim         ; that is for 2 pixels a tick, and these make 3
        mov     a,e
        call    HalfMore
        mov     e,a
        mov     a,d
        call    HalfMore
        mov     d,a
        call    WithoutSign
        mov     b,a
        mov     a,e
        call    WithoutSign
        cmp     b                ; a little beside him: along the shorter way
        push    psw
        push    d
        call    Random
        ani     15
        sui     8
        mov     b,a
        pop     d
        pop     psw
        jc      BesideAcross
        mov     a,d
        add     b
        mov     d,a
        jmp     HasAimed
BesideAcross:
        mov     a,e
        add     b
        mov     e,a
HasAimed:
        pop     psw
        call    SendThing
        mvi     a,SND39
        ret
HalfMore:
        mov     b,a
        ral
        mov     a,b
        rar
        add     b
        ret
; What they shoot.
SPARKLASTS .eq  94               ; frames
ActSpark:
        lda     FrameCount
        ani     1
        .do     CLINIC+NEST
        mov     b,a
        lda     MyKind
        cpi     KIND148
        mov     a,b
        cnz     ShowPicture
        .el
        call    ShowPicture
        .fi
        .do     GIANT            ; so many fly beside Monster X that only its middle is tried
        call    Drift
        lhld    MyY
        xchg
        lhld    MyX
        call    IsInside
        jc      SparkEnds
        .el
        .do     CORE             ; half as fast in water
        lhld    MyXM
        push    h
        call    AmIUnder
        jnc     SparkIsDry
        lhld    MyXM
        mov     a,h
        ral
        mov     a,h
        rar
        mov     h,a
        mov     a,l
        ral
        mov     a,l
        rar
        mov     l,a
        shld    MyXM
SparkIsDry:
        call    MoveMe
        pop     h
        shld    MyXM
        .el
        call    MoveMe
        .fi
        ora     a
        jnz     SparkEnds
        .fi
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     SPARKLASTS
        rc
SparkEnds:
        .do     GIANT            ; there is no time for smoke beside him
        lda     Monster+1
        ora     a
        jnz     RemoveMe
        .fi
        lxi     h,0
        shld    MyXM
        mvi     a,KIND4
        jmp     BecomeKind

        .do     CORE
        .el
; A Gaudi. 0: it is in the air, 1: it stands, 2: it walks, 3: it has come down.
GAUDIPULL .eq  10
ActGaudi:
        lda     MyAct
        ora     a
        jz      GaudiLeaps
        dcr     a
        jz      GaudiStands
        dcr     a
        jz      GaudiWalks
        lxi     h,MyTimer
        dcr     m
        rnz
        mvi     a,1
        sta     MyAct
        ret
GaudiStands:
        call    ShowPicture
        call    Random
        cpi     7
        jc      TurnsAbout
        cpi     14
        rnc
        ani     1                ; from 25 to 100 ticks
        mov     b,a
        call    Random
        ani     22
        ora     b
        adi     8
        sta     MyTimer
        jmp     NextAct
TurnsAbout:
        lda     MyBits
        xri     FACESRIGHT
        sta     MyBits
        ret
GaudiWalks:
        lda     FrameCount
        rrc
        ani     1
        inr     a
        call    ShowPicture
        mvi     a,26
        call    GoAhead
        mvi     c,GAUDIPULL
        call    FallMe
        ani     WALL
        jnz     GaudiJumps
        lxi     h,MyTimer
        dcr     m
        rnz
        xra     a
        sta     MyXM
        inr     a
        sta     MyAct
        ret
GaudiJumps:
        mvi     a,-TOPFALL&$ff
        sta     MyYM
        xra     a
        sta     MyAct
        sta     MyTimer
        mvi     a,2
        call    ShowPicture
        mvi     a,SND30
        ret
GaudiLeaps:
        mvi     a,13
        call    GoAhead
        mvi     c,GAUDIPULL
        call    FallMe
        mov     b,a
        lxi     h,MyTimer
        ani     WALL
        jz      NoWallAhead
        inr     m
        mov     a,m
        cpi     4                ; it does not get over that
        jc      DoesItLand
        call    TurnsAbout
NoWallAhead:
        mvi     m,0
DoesItLand:
        mov     a,b
        ani     FLOOR
        rz
        xra     a
        sta     MyXM
        lxi     h,3*256+3
        shld    MyAct            ; and MyTimer
        mvi     a,SND23
        ret

; It is beaten: it falls on its back, and lies there for a while.
GaudiFalls:
        call    MyVoice
        adi     SND50
        lda     MyBits
        ani     FACESRIGHT
        sta     MyBits
        mvi     a,KIND154
        call    BecomeKind
        lxi     h,0
        shld    MyAct            ; and MyTimer
        mvi     a,-13&$ff
        call    GoAhead
        mvi     a,-26&$ff
        sta     MyYM
        ret
ActBeaten:
        mvi     a,3
        call    ShowPicture
        mvi     c,CRITTERPULL
        call    FallTo
        lxi     h,MyTimer
        jz      LiesYet
        mvi     a,1
        sta     MyAct
        lda     MyXM             ; it slides on
        ora     a
        jp      SlidesRight
        inr     a
        inr     a
        inr     a
        jm      SlidesOn
SlidesRight:
        sui     3
        jp      SlidesOn
        xra     a
SlidesOn:
        sta     MyXM
LiesYet:
        lda     MyAct
        ora     a
        rz
        inr     m
        mov     a,m
        cpi     17
        rc
        jmp     LeaveNow

; One that flies goes round in 40 frames. Its speed grows and shrinks evenly each way, and is as much to one side as to the other in all.
; MyCount is how far round it is, and MyAct how much further that is for up and down.
CIRCLE  .eq     40
ActCircles:
        lxi     h,MyAct
        mov     a,m
        ora     a
        jnz     Circles1
        call    Random
        ani     31
        inr     a
        sta     MyAct
        call    Random
        ani     31
        sta     MyCount
        call    SomeTime
Circles1:
        call    FaceHim
        call    TakesTurns
        lxi     h,MyCount
        mov     a,m
        inr     a
        cpi     CIRCLE
        jc      RoundAgain
        xra     a
RoundAgain:
        mov     m,a
        mov     b,a
        call    RoundSpeed
        sta     MyXM
        lda     MyAct
        add     b
        cpi     CIRCLE
        jc      RoundAgainY
        sui     CIRCLE
RoundAgainY:
        call    RoundSpeed
        sta     MyYM
        call    Drift
        lxi     h,MyTimer
        dcr     m
        rnz
        call    SomeTime
        mvi     a,KIND156
        jmp     ShootAtHim
; Until the next shot: 100 to 180 ticks.
SomeTime:
        call    Random
        mov     c,a
        ani     15
        mov     b,a
        mov     a,c
        rlc
        rlc
        rlc
        ani     7
        add     b
        adi     32
        sta     MyTimer
        ret
; A = the speed when it is A frames round: from -25 to 25 in the first half, and back in the second.
RoundSpeed:
        cpi     CIRCLE/2
        jc      FirstHalf
        cma
        adi     CIRCLE
FirstHalf:
        sui     CIRCLE/4
        jp      RoundsUp
        cma
        call    RoundsUp
        cma
        inr     a
        ret
RoundsUp:
        mov     c,a
        add     a
        add     c
        mov     c,a              ; three times, less a quarter of a time
        rrc
        rrc
        rrc
        ani     3
        cma
        inr     a
        add     c
        inr     a
        ret
        .fi
        .fi
