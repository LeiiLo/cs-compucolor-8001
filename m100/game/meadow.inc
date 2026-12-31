; What is only in the east of Grasstown. Each routine moves Me by a frame, as in enemies.inc.

; A fan. Where he lands depends on every tick in which it blows him, so it only takes its place in Winds, for WindBlows.
; Nowhere are there more than two near him.
WINDSIZE .eq    5                ; its kind, across, down
MOSTWINDS .eq   2+MAZE           ; or three of the Labyrinth's blocks
        .do     WINDY
ActWind:
        >WHICHWAY
        rz                       ; without power
        mvi     b,0
        call    Flaps
        mvi     b,108
        lxi     d,108*256+20
        call    HeIsNear
        rnc
        .fi
TakesPlace:
        lxi     h,WindCount
        mov     a,m
        cpi     MOSTWINDS
        rnc
        inr     m
        .do     MAZE
        mov     e,a
        add     a
        add     a
        add     e
        adi     #Winds
        mov     e,a
        mvi     d,/Winds
        .el
        ora     a
        lxi     d,Winds
        jz      FirstWind
        lxi     d,Winds+WINDSIZE
FirstWind:
        .fi
        lda     MyKind
        stax    d
        inx     d
        lxi     h,MyX
        mvi     b,WINDSIZE-1
        jmp     CopyBytes        ; and MyY

; After each tick of his: each fan that he is before gives him $88. It is 96 pixels far and 16 wide.
BLOWS   .eq     $88
WindBlows:
        .do     WINDY
        xra     a
        sta     Blown
        .fi
        lda     WindCount
        ora     a
        rz
        mov     b,a
        push    b
        call    PlaceSelf
        lxi     h,Winds
NextWind:
        mov     a,m
        inx     h
        shld    Point
        push    h
        .do     CHAPTER=4
        cpi     KIND114
        jz      PressHolds
        .fi
        .do     SHYDOG
        cpi     KIND99
        jnz     PressHolds
        call    NextPoint
        xchg
        lhld    SelfX
        lxi     b,8*256+8
        call    IsWithin
        jnc     PressHeld
        call    NextPoint
        xchg
        lhld    SelfY
        lxi     b,96
        call    IsWithin
        jnc     PressHeld
        lhld    PlayerYM
        lxi     d,BLOWS
        dad     d
        shld    PlayerYM
        jmp     PressHeld
        .fi
        .do     CHAPTER>5
        .do     SHYDOG
        .el
        jmp     PressHolds
        .fi
        .el
        cpi     KIND97
        push    psw              ; which way: zero up, carry left
        lxi     b,8*256+8
        lxi     d,96*256
        jz      HasBox
        lxi     d,8*256+8
        lxi     b,96*256
        jc      HasBox
        lxi     b,96
HasBox:
        push    d
        call    NextPoint
        xchg
        lhld    SelfX
        call    IsWithin
        pop     b
        jnc     PastWind
        call    NextPoint
        xchg
        lhld    SelfY
        call    IsWithin
PastWind:
        jnc     NoWind
        pop     psw
        lxi     h,PlayerYM
        lxi     d,-BLOWS
        jz      Blow
        lxi     h,Blown          ; to a side: then he does not brake
        inr     m
        lxi     h,PlayerXM
        jc      Blow
        lxi     d,BLOWS
Blow:
        mov     a,m
        add     e
        mov     m,a
        inx     h
        mov     a,m
        adc     d
        mov     m,a
        push    psw
NoWind:
        pop     psw
        .fi
PressHeld:
        pop     h
        lxi     d,WINDSIZE-1
        dad     d
        pop     b
        dcr     b
        push    b
        jnz     NextWind
        pop     b
        ret

        .do     WINDY
; A Mannan stands still. When it is hit it throws a wave.
THROWS  .eq     7                ; frames before it can do so again
ActMannan:
        lda     MyAct
        dcr     a
        jz      HasThrown
        lda     MyShock
        ora     a
        jz      StandsAgain
        lxi     h,1
        shld    MyAct            ; and MyTimer
        mov     a,l
        call    ShowPicture
        call    MyWay
        mov     e,a
        mvi     d,0
        mvi     a,KIND103
        jmp     SendThing
HasThrown:
        call    MyTime
        cpi     THROWS
        rc
StandsAgain:
        mvi     a,STAYSHID
        sta     MyAct
        xra     a
        jmp     ShowPicture
; A = 1 if I face to the right, or -1.
MyWay:
        >WHICHWAY
        mvi     a,1
        rnz
        mvi     a,-1&$ff
        ret

; Its wave goes through walls, faster and faster, until it is out of sight.
WAVEGROWS .eq   25               ; frames, then it is as fast as can be
WAVEFAR .eq     120
ActWave:
        lxi     b,WAVEFAR*256+WAVEFAR
        lhld    EyeX
        xchg
        lhld    MyX
        call    IsWithin
        jnc     RemoveMe
        lda     MyXM
        ral
        sbb     a
        ori     1
        mov     c,a              ; the way it goes, 1 or -1
        lxi     h,MyTimer
        mov     a,m
        cpi     WAVEGROWS
        jnc     Drift
        inr     m
        ora     a
        jnz     Rolls
        lxi     h,MyX+1          ; from half a tile before the Mannan and below its middle
        mov     a,m
        add     c
        mov     m,a
        lxi     h,MyY+1
        inr     m
Rolls:
        mov     a,c
        add     a
        add     a
        add     c
        lxi     h,MyXM
        add     m
        mov     m,a
        jmp     Drift

; A Mannan that has lost 11 stays as a statue. What it is worth it leaves beside.
MannanFalls:
        call    LeavesOne
        call    LeavesOne
        call    MyVoice
        adi     SND50
        mvi     a,2
; I become picture A of my kind, and am in the way of nothing.
LiesThere:
        lhld    MyRecord
        inx     h
        inx     h
        add     m
        push    psw
        >WHICHWAY
        push    psw
        call    RemoveMe
        mvi     a,KIND21         ; like an open chest, but it looks otherwise
        sta     MyKind
        pop     psw
        sta     MyBits
        pop     psw
        sta     MyPicture
        ret
LeavesOne:
        mvi     a,KIND1
        lxi     d,0
        jmp     SendThing

; A frog sits, and leaps at him by chance or when it is hit.
FROGWAITS .eq   4
FROGFAST .eq    26
FROGRISES .eq   -TOPFALL&$ff
SMALLFAST .eq   13
SMALLRISES .eq  -38&$ff
FROGFALL .eq    20
LOOSEFOR .eq  9                ; frames until the rock is above one that the Balfrog shook loose
ActFrog:
        lda     MyAct
        ora     a
        jnz     FrogLeaps
        call    ShowPicture
        lda     MyYM
        ora     a
        jnz     FallsLoose
        lxi     h,MyTimer
        mov     a,m
        cpi     FROGWAITS
        jnc     MayLeap
        inr     m
        ret
MayLeap:
        lda     MyShock
        ora     a
        jnz     LeapsNow
        mvi     b,127            ; the original's 160 are farther than he sees
        lxi     d,64*256+64
        call    HeIsNear
        rnc
        call    Random
        cpi     16
        rnc
LeapsNow:
        call    FaceHim
        lda     MyKind
        cpi     KIND104
        lxi     b,FROGRISES*256+FROGFAST
        jz      KnowFrog
        lxi     b,SMALLRISES*256+SMALLFAST
KnowFrog:
        mov     a,b
        sta     MyYM
        mov     a,c
        call    GoAhead
        lxi     h,MyAct
        inr     m
        mov     a,m
        call    ShowPicture
        mvi     a,SND30
FrogLeaps:
        mvi     c,FROGFALL
        call    FallMe
        mov     b,a
        ani     FLOOR
        jz      InTheLeap
        lxi     h,0
        shld    MyAct            ; and MyTimer
        xra     a
        jmp     ShowPicture
InTheLeap:
        mov     a,b
; Me turns round if A has a wall.
BackFromWall:
        ani     WALL
        rz
        lxi     h,MyBits
        mov     a,m
        xri     FACESRIGHT
        mov     m,a
        lxi     h,MyXM
        mov     a,m
        cma
        inr     a
        mov     m,a
        ret
FallsLoose:
        call    Drift
        mvi     b,LOOSEFOR
        call    MyTime
        rc
        mvi     a,1
        sta     MyAct
        ret
        .fi
