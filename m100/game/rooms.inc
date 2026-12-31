; What moves in the rooms of the east. Times are frames, 3.2 of the original's ticks.

        .do     CHAPTER=4        ; in part C it is out of the ground
; Malco in the ground. 10: it has power now. It rattles, is still, trembles and springs out, and at last it
; speaks. 21: Balrog comes down on it. Then it faces right, as it does later when he comes back.
RATTLES .eq     32
TREMBLES1 .eq   48
SPRINGSAT .eq   64
SPEAKS  .eq     111
HASSPOKEN .eq   142
SMASHED .eq     4
ActMalco:
        lda     MyAct
        cpi     21
        jnz     NotSmashed
        call    FaceRight        ; A is not 0
        xra     a
        sta     MyAct
NotSmashed:
        ora     a
        jnz     HasPower
        >WHICHWAY
        rz
        mvi     a,SMASHED
        jmp     ShowPicture
HasPower:
        call    MyTime
        cpi     RATTLES
        jc      ItRattles
        cpi     TREMBLES1
        rc
        cpi     SPRINGSAT
        jc      ItTrembles
        jz      SpringsUp
        cpi     SPEAKS
        rc
        cpi     HASSPOKEN
        mvi     b,2
        jc      ItSpeaks
        xra     a
        sta     MyAct
SpringsUp:
        mvi     a,2
        call    ShowPicture
InSmoke:
        call    SmokeHere
        call    SmokeHere
        call    SmokeHere
        mvi     a,SND12
        ret
ItRattles:
        mvi     b,0
ItSpeaks:
        lda     FrameCount
        rrc
        ani     1
        add     b
        push    b
        call    ShowPicture
        pop     b
        dcr     b
        mvi     a,SND43
        jm      AtTimes
        jmp     Creaks
ItTrembles:
        lda     FrameCount
        ani     1
        lxi     h,MyX            ; whole pixels, so there is no carry
        mvi     b,32
        jz      ToTheRight
        mvi     b,-32&$ff
ToTheRight:
        mov     a,m
        add     b
        mov     m,a
Creaks:
        mvi     a,SND11
AtTimes:
        mov     b,a
        lda     FrameCount
        ani     3
        rnz
        mov     a,b
        ret
        .fi

        .do     CHAPTER<6
; Pulled out it blinks, and looks at him who comes near.
ActMended:
        lxi     h,MyAct
        mov     a,m
        mvi     m,0
        .do     CHAPTER=4
        ora     a
        cnz     InSmoke
        .fi
        call    Random
        cpi     8
        mvi     a,0
        ral
        .do     CHAPTER=5
        jmp     LooksAtHim
        .el
        call    ShowPicture
        mvi     b,32
        lxi     d,32*256+16
        call    HeIsNear
        jc      FaceHim
        ret
        .fi
        .fi

        .do     CHAPTER=5        ; the press and the Ravil are in two rooms that part C has not. A press is in the Sand Zone, too
        .el
        .do     CHAPTER>6+RUIN
        .el
; The press rests on what is below it. When that breaks it falls, and kills who is under it.
PRESSFALL .eq   5
PRESSHARM .eq   127
ActPress:
        mvi     c,PRESSFALL
        call    FallMe
        lxi     h,MyAct
        ani     FLOOR
        jz      PressFalls
        mov     a,m
        mvi     m,0
        ora     a
        cnz     HitsGround
        xra     a
        call    ShowPicture
        jmp     TakesPlace
        .do     CHAPTER>5
HitsGround:
        call    SmokeHere
        call    SmokeHere
        jmp     ShakeHouse
        .in     game/smoke.inc
        .fi
PressFalls:
        mvi     m,1
        mov     a,m
        call    ShowPicture
PressKills:
        lhld    MyY
        xchg
        lhld    SelfY
        call    Subtract
        jc      TakesPlace       ; he is above it
        call    Touches
        mvi     a,PRESSHARM
        jc      HarmHim
        ret
        .fi

        .do     MAZE-RUIN-CLIFF  ; it has its own, see maze.inc
        .el
; From WindBlows, after each tick of his, with its place at Point: it stops him at its sides, and he can stand on it.
STANDSON .eq    20*32
        .do     CHAPTER>5
; Here it is anything solid, with the box of its kind, which is A. He lands on it when he falls and his feet are above its middle.
PressHolds:
        call    FindKind
        lxi     d,KINDBOX
        dad     d
        mov     a,m
        adi     5
        mov     b,a
        inx     h
        mov     c,m              ; how far up it reaches
        push    b
        mov     c,b
        call    NextPoint
        xchg
        lhld    SelfX
        call    IsWithin
        pop     b
        jnc     PressHeld
        call    NextPoint
        xchg
        lda     Touching
        ani     FLOOR
        jnz     BesidePress
        mov     a,c
        adi     9
        push    b
        push    d
        mov     b,a
        .do     CLIFF            ; our middle of a Sandcroc is 8 higher than the original's
        mvi     c,3
        .el
        mvi     c,-5&$ff
        .fi
        lhld    SelfY
        call    IsWithin
        pop     d
        pop     b
        jnc     BesidePress
        lda     PlayerYM+1
        ora     a
        jm      PressHeld        ; he jumps
        mov     a,c
        adi     7
        mov     l,a
        call    ToUnits
        call    Negate
        dad     d
        .do     RUIN             ; where there is rock it does not lift him. The original's lifts him onto the roof
        push    h
        push    d
        push    b
        mov     a,h
        ora     a
        rar
        mov     c,a
        lda     TileX
        mov     b,a
        call    AttrAt
        cpi     SOLID
        pop     b
        pop     d
        pop     h
        jz      BesidePress
        .fi
        .el
PressHolds:
        call    NextPoint
        push    h
        xchg
        lhld    SelfX
        lxi     b,13*256+13
        call    IsWithin
        pop     d
        jnc     PressHeld
        push    d
        call    NextPoint
        push    h
        xchg
        lhld    SelfY
        lxi     b,22*256+$f0     ; from 22 to 16 above its middle
        call    IsWithin
        pop     d
        jnc     BesidePress
        pop     b
        lda     PlayerYM+1
        ora     a
        jm      PressHeld        ; he jumps
        lxi     h,-STANDSON
        dad     d
        .fi
        mov     a,h
        ora     a
        rar
        sta     TileY
        mov     a,h
        ani     1
        mov     h,a
        dad     h
        dad     h
        dad     h
        dad     h
        shld    OffsetY
        lxi     h,0
        shld    PlayerYM
        lxi     h,Touching
        mov     a,m
        ori     FLOOR
        mov     m,a
        jmp     PressHeld
BesidePress:
        .do     CHAPTER>5
        mov     a,c
        adi     5
        mov     b,a
        mvi     c,21
        lhld    SelfY
        call    IsWithin
        jnc     PressHeld
        lhld    Point            ; how far across it is
        lxi     d,-4
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        lhld    SelfX
        call    Subtract
        lxi     d,$200           ; it shoves him out of itself, unless he goes that fast
        ral
        jnc     ShovesHim
        lxi     d,-$200
ShovesHim:
        lhld    PlayerXM
        mov     a,h
        sub     d
        xra     d
        jp      PressHeld
        dad     d
        .el
        lhld    SelfY
        lxi     b,20*256+20
        call    IsWithin
        pop     d
        jnc     PressHeld
        lhld    SelfX
        call    Subtract
        lhld    PlayerXM
        xra     h
        jp      PressHeld        ; he goes away from it
        lxi     h,0
        .fi
        shld    PlayerXM
        jmp     PressHeld
        .fi

        .do     CHAPTER=4
        .in     game/ravil.inc
        .fi
        .fi
