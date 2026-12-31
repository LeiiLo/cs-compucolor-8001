; Chapter 11 C: the Heavy Press as it falls down the shaft, the four statues, and Ballos as a man, with what he throws.
; Times are the original's ticks, 3.2 in a frame, and speeds eighths of its pixels in a frame.
        .in     game/hellacts.inc

; The Heavy Press is made of the map's tiles: five columns and eight rows of them. 0: it is not there, 1: it falls a row every 4 ticks and breaks
; the floors, 2: it has long since come down, 3: it lies there and smokes. MyCount = its lowest row.
WRECKLEFT .eq   8
WRECKWIDE .eq   5
WRECKHIGH .eq   8
WRECKSTOPS .eq  29
ActWreck:
        lda     MyAct
        ora     a
        rz
        cpi     2
        jz      WreckIsThere
        jnc     WreckLies
        lda     MyCount
        ora     a
        mvi     c,WRECKHIGH-1
        jz      WreckBegins
        mvi     c,4
        call    TicksGo
        rc
        lxi     h,MyCount
        inr     m
        mov     c,m
        mvi     a,TILEWRECK
        call    WreckRow
        lda     MyCount
        sui     WRECKHIGH
        mov     c,a
        mvi     a,TILEEMPTY
        call    WreckRow
        lda     MyCount
        sui     22               ; the four floors are rows 22, 24, 26 and 28
        rc
        push    psw
        rrc
        cnc     WreckBreaks
        pop     psw
        cpi     WRECKSTOPS-22
        rnz
        mvi     a,3
        call    ToAct
        mvi     a,SND44
        call    SmokeHere
        call    SmokeHere
        call    SmokeHere
        jmp     SmokeHere
WreckBreaks:
        lda     MyCount
        add     a
        sta     MyY+1
        call    SmokeHere
        call    SmokeHere
        call    ShakeHouse
        mvi     a,SND12
        ret
WreckIsThere:
        mvi     a,3
        call    ToAct
        mvi     a,WRECKSTOPS-3*2
        sta     MyY+1
        mvi     c,WRECKSTOPS
WreckBegins:
        mov     a,c
        sta     MyCount
        mvi     b,WRECKHIGH
NextWreckRow:
        push    b
        mvi     a,TILEWRECK
        call    WreckRow
        call    PeekKeys
        pop     b
        dcr     c
        dcr     b
        jnz     NextWreckRow
        ret
; Row C of it are tiles A.
WreckRow:
        mvi     b,WRECKLEFT
NextOfWreck:
        push    psw
        push    b
        call    SetTile
        pop     b
        pop     psw
        inr     b
        push    psw
        mov     a,b
        cpi     WRECKLEFT+WRECKWIDE
        jz      WreckRowDone
        pop     psw
        jmp     NextOfWreck
WreckRowDone:
        pop     psw
        ret
WreckLies:
        mvi     c,16
        call    TicksGo
        rc
        jmp     SmokeHere

; Which statue it is follows from its column, and how it looks from its flag too. A hundred of damage, and the stone is gone.
STATUEFROM .eq  7*2              ; half tiles
STATUESAPART .eq 3*2
STATUEBREAKS .eq 100
ActStatue:
        lda     MyAct
        ora     a
        jnz     StatueStands
        lda     MyX+1
        sui     STATUEFROM
        mvi     b,-1&$ff
WhichStatue:
        inr     b
        sui     STATUESAPART
        jnc     WhichStatue
        mov     a,b
        sta     MyCount
        lhld    MyX              ; it is two tiles wide and high
        inr     h
        shld    MyX
        lhld    MyY
        inr     h
        inr     h
        shld    MyY
        call    ActComes
        lda     MyFlag
        call    TestFlag
        cnz     StatueIsBroken
StatueStands:
        lda     MyCount
        call    ShowPicture
        lda     MyCount
        cpi     4
        rnc
        lda     MyLife
        cpi     STATUEBREAKS+1
        rnc
        lda     MyFlag
        call    SetFlag
        call    StatueIsBroken
        call    SmokeHere
        call    SmokeHere
        call    SmokeHere
        mvi     a,SND44
        ret
StatueIsBroken:
        lxi     h,MyCount
        mov     a,m
        adi     4
        mov     m,a
        lxi     h,MyBits
        mov     a,m
        ori     UNTOUCHED
        mov     m,a
        ret

; What Misery has sent flickers for 50 ticks once it has spoken, and is gone.
ActGhost:
        lda     MyAct
        ora     a
        rz
        lda     MyTimer
        ora     a
        mvi     a,SND29
        call    Flickers
        mvi     c,51
        call    TicksGo
        rc
        jmp     RemoveMe
Flickers:
        lda     FrameCount
        ani     1
        sta     MyPicture
        rz
        xra     a
        jmp     ShowPicture

; Where lightning will strike in 20 ticks: at his height. 0: it is to come, 1: it has come.
ActMark:
        call    Flickers
        lda     MyAct
        ora     a
        jnz     MarkFades
        lda     MyTimer
        ora     a
        mvi     a,SND103
        mvi     c,20
        call    TicksGo
        rc
        call    ActComes
        call    StoreMe
        lxi     h,296*32         ; the lowest two rows of his room
        shld    MyY
        lxi     d,0
        mvi     b,KIND1146
        jmp     SendStored
MarkFades:
        mvi     c,20
        call    TicksGo
        rc
        jmp     RemoveMe

; Lightning is seven things one above the other. The lowest waits for 10 ticks and brings the others, which have a speed.
ActStrike:
        lda     MyYM
        ora     a
        jnz     StrikesDown
        call    IsHarmless
        xra     a                ; it does not show yet, and its bits are in A
        sta     MyPicture
        mvi     c,11
        call    TicksGo
        rc
        mvi     a,SND101
        mvi     b,6
NextAbove:
        push    b
        call    StoreMe
        pop     b
        push    b
        mov     a,b
        add     a
        add     a
        mov     c,a
        lxi     h,MyY+1
        mov     a,m
        sub     c
        mov     m,a
        lxi     d,$100
        mvi     b,KIND1146
        call    SendStored
        pop     b
        dcr     b
        jnz     NextAbove
        call    DoesHarm
        lxi     h,MyYM           ; 0 until now
        inr     m
        xra     a
        sta     MyTimer
StrikesDown:
        lda     FrameCount
        ani     1
        call    ShowPicture
        mvi     c,12
        call    TicksGo
        rc
        lda     MyY+1
        cpi     36
        cnc     SmokeHere
        jmp     RemoveMe

        .in     game/shocks.inc
; Ballos. MyCount = how often he has begun to dash since he last waved, or how often he has called lightning. HisTurn = what he does next: four times he
; dashes, then he flies. The numbers of the original's acts are at each.
DASHES  .eq     102
GAINSBY .eq     10               ; so much faster he gets in the air
FLIESAT .eq     51
FLIESHIGH .eq   176*32
RISESTO .eq     48*32
CALLS   .eq     8                ; so often he calls lightning onto him
CALLSALL .eq    10               ; and then all along the room
SHUT    .eq     0                ; his pictures
HALFOPEN .eq    1
STANDSUP  .eq     2
WAVES   .eq     3
ISSET   .eq     5
HOVERS  .eq     6
RAISES  .eq     8
FLIES   .eq     10
SHOOTSUP   .eq     12
DIVES   .eq     13
CRIES   .eq     14
ActBallos:
        lxi     h,BallosActs
        lda     MyAct
        call    ActsBy
        lda     MyAct
        cpi     2
        rc
        cpi     15
        cc      ShowBoss
        ret
BallosActs:
        .dw     HeStands,HeWakes,HeWaves,HeGathers,HeGathersUp,HeDashes,HeHitWall,HeRises,HeHangs,HeDives,HeHasLanded,HeFalls
        .dw     HeLands,HeFlies,HeCallsAll,HeIsBeaten,HeSinks,HeKneels,HeStandsUp,HeLeaves,HeIsGone
HeStands:                        ; 0
        lxi     h,MyCount
        mov     a,m
        ora     a
        jnz     HeStaysSo
        inr     m
        lhld    MyY
        lxi     d,-6*32
        dad     d
        shld    MyY
HeStaysSo:
        call    IsHarmless
        ori     UNTOUCHED
        mov     m,a
        xra     a
        jmp     ShowPicture
HeWakes:                         ; 11
        lda     MyTimer
        mvi     b,SHUT
        cpi     50
        jc      EyesOpen
        inr     b
        cpi     56
        jc      EyesOpen
        inr     b
EyesOpen:
        mov     a,b
        call    ShowPicture
        mvi     c,101
        call    TicksGo
        rc
        xra     a
        sta     HisTurn
        lxi     h,MyBits
        mov     a,m
        ani     $ff-UNTOUCHED
        mov     m,a
        mvi     b,0
; He waves for 150 ticks, of which he has waited B already.
WavesAgain:
        push    b
        lda     MyLife
        sta     HisLife
        call    DoesHarm
        mvi     a,2
        call    ToAct
        pop     b
        mov     a,b
        sta     MyTimer
        ret
HeWaves:                         ; 111
        lda     FrameCount
        rrc
        rrc
        ani     1
        adi     WAVES
        call    ShowPicture
        lxi     h,MyLife
        lda     HisLife
        sub     m
        cpi     13               ; more than 50 of a thousand, or 150 ticks
        jnc     HeBegins
        mvi     c,151
        call    TicksGo
        rc
HeBegins:
        call    FaceHim
        xra     a
        sta     MyCount
        lxi     h,HisTurn
        mov     a,m
        inr     m
        cpi     4
        jnz     IsReady
        mvi     m,0
        xra     a
        call    FaceRight        ; to the left
        lhld    SelfX
        shld    HisGoal
        mvi     a,-FLIESAT&$ff
        sta     MyYM
        mvi     a,13
        jmp     ToAct
; 201: he gets ready for the next dash: to the side if he stands still, else up or down.
IsReady:
        lxi     h,MyCount
        inr     m
        call    DoesHarm
        mvi     a,ISSET
        call    ShowPicture
        lda     MyXM
        ora     a
        mvi     a,3
        jz      ToAct
        inr     a
        jmp     ToAct
HeGathers:                       ; 202
        call    FaceHim
        call    HeSlows
        rc
        call    FaceHim
        xra     a
        sta     MyYM
        mvi     a,5
DashSound:
        call    ToAct
        mvi     a,SND25
        ret
HeGathersUp:                     ; 203
        call    HeSlows
        rc
        xra     a
        sta     MyXM
        call    FaceRight        ; to the left
        lhld    MyY
        lxi     d,12*32
        dad     d
        xchg
        lhld    SelfY
        call    Subtract
        mvi     a,7
        jc      DashSound
        mvi     a,9
        jmp     DashSound
; Both speeds lose a ninth in each tick, for 20 ticks. Carry until then.
HeSlows:
        lxi     h,MyXM
        call    Slower
        inx     h
        call    Slower
        call    MoveMe
        mvi     a,ISSET
        call    ShowPicture
        mvi     c,21
        jmp     TicksGo
Slower:
        mov     a,m
        call    Quarter
        mov     b,a
        call    Quarter
        add     b
        cma
        inr     a
        add     m
        mov     m,a
        ret
; While he dashes he does more harm than his kind.
HurtsHard:
        call    IsHarmless
        call    Touches
        mvi     a,10
        cc      HarmHim
        ret
; Carry if he has dashed fewer than 4 times, and HL - DE is less than 16 pixels either way.
IsBeside:
        call    Subtract
        lxi     d,16*32
        dad     d
        lda     MyCount
        cpi     4
        rnc
        mov     a,h
        cpi     4
        ret
HeDashes:                        ; 211
        call    HurtsHard
        mvi     a,DASHES
        call    LooksSpeed
        mov     a,e
        sta     MyXM
        lda     FrameCount
        ani     1
        adi     FLIES
        call    ShowPicture
        call    MoveMe
        ani     WALL
        jnz     MeetsWall
        lhld    MyX
        xchg
        lhld    SelfX
        call    IsBeside
        rnc
        lhld    MyX
        xchg
        lhld    SelfX
        lda     MyXM
        call    StopsBeside
        shld    MyX
        jmp     IsReady
MeetsWall:
        mvi     a,6
HasStruck:
        call    ToAct
        call    DoesHarm
        lxi     h,0
        shld    MyXM             ; and MyYM
        jmp     ShakeHouse
HeHitWall:                       ; 212
        mvi     a,FLIES
        jmp     DashEnds
HeHangs:                         ; 222
        mvi     a,SHOOTSUP
DashEnds:
        call    ShowPicture
        mvi     c,31
        call    TicksGo
        rc
        lda     MyCount
        cpi     4
        jc      IsReady
        mvi     a,11
        jmp     ToAct
HeRises:                         ; 221
        call    HurtsHard
        mvi     a,SHOOTSUP
        call    ShowPicture
        mvi     a,-DASHES&$ff
        sta     MyYM
        call    MoveMe
        lhld    MyY
        lxi     d,-RISESTO
        dad     d
        jnc     MeetsCeiling
        jmp     StopsLevel
MeetsCeiling:
        lxi     h,RISESTO
        shld    MyY
        mvi     a,8
        call    HasStruck
        lxi     h,-12*32
        jmp     SendsShocks
StopsLevel:
        lhld    MyY
        xchg
        lhld    SelfY
        call    IsBeside
        rnc
        lhld    MyY
        xchg
        lhld    SelfY
        lda     MyYM
        call    StopsBeside
        shld    MyY
        jmp     IsReady
; HL = where he comes to, on the way with speed A from DE past HL: the original looks in every tick, and is still 7 pixels short of the other, or 8
; further than he was a frame ago if that is more.
SHORTBY .eq     7*32
SOFAR   .eq     5*32
StopsBeside:
        ora     a
        jm      StopsBack
        lxi     b,-SHORTBY
        dad     b
        xchg
        lxi     b,-SOFAR
        dad     b
        xchg
        call    Subtract
        jc      IsFurther
        dad     d
        ret
IsFurther:
        xchg
        ret
StopsBack:
        lxi     b,SHORTBY
        dad     b
        xchg
        lxi     b,SOFAR
        dad     b
        xchg
        call    Subtract
        jnc     IsFurther
        dad     d
        ret
HeDives:                         ; 231
        call    HurtsHard
        mvi     a,DIVES
        call    ShowPicture
        mvi     a,DASHES
        sta     MyYM
        call    MoveMe
        ani     FLOOR
        jnz     MeetsFloor
        jmp     StopsLevel
MeetsFloor:
        mvi     a,10
        call    HasStruck
        call    FaceHim
        lxi     h,12*32
; Two of them, 12 pixels to either side of him and HL below him.
SendsShocks:
        push    h
        call    SmokeHere
        call    SmokeHere
        pop     h
        push    h
        lxi     d,-12*32
        mvi     c,-51&$ff
        call    SendsShock
        pop     h
        lxi     d,12*32
        mvi     c,51
SendsShock:
        push    b
        push    d
        push    h
        call    StoreMe
        pop     d
        lhld    MyY
        dad     d
        shld    MyY
        pop     d
        lhld    MyX
        dad     d
        shld    MyX
        pop     d                ; E = its speed
        mvi     d,0
        mvi     b,KIND332
        jmp     SendStored
HeHasLanded:                     ; 232
        mvi     a,ISSET
        call    ShowPicture
        mvi     c,31
        call    TicksGo
        rc
        lda     MyCount
        cpi     4
        jc      IsReady
        mvi     b,32
        jmp     WavesAgain
HeFalls:                         ; 241
        xra     a
        call    FaceRight
        mvi     b,HOVERS
        call    ShowsTwo
        mvi     c,20
        call    FallMe
        ani     FLOOR
        rz
        call    FaceHim
        mvi     a,12
        jmp     ToAct
HeLands:                         ; 242
        mvi     a,ISSET
        call    ShowPicture
        mvi     c,11
        call    TicksGo
        rc
        mvi     b,11
        jmp     WavesAgain
ShowsTwo:
        lda     FrameCount
        ani     1
        add     b
        jmp     ShowPicture
; 310: he flies towards where the other was as he began. After 200 ticks he calls lightning down on him, eight times.
HeFlies:
        lhld    MyX
        xchg
        lhld    HisGoal
        lxi     b,MyXM
        call    PullsHim
        lhld    MyY
        xchg
        lxi     h,FLIESHIGH
        lxi     b,MyYM
        call    PullsHim
        call    MoveMe
        lda     MyCount
        ora     a
        mvi     b,HOVERS
        jz      ShowsFlight
        lda     MyTimer
        cpi     20
        jnc     ShowsFlight
        mvi     b,RAISES
ShowsFlight:
        call    ShowsTwo
        lda     MyCount
        ora     a
        mvi     c,201
        jz      CallsLater
        mvi     c,40
CallsLater:
        call    TicksGo
        rc
        lhld    SelfX
        call    CallsAt
        lxi     h,MyCount
        inr     m
        mov     a,m
        cpi     CALLS
        rc
        mvi     m,0
        lxi     h,0
        shld    MyXM             ; and MyYM
        mvi     a,14
        jmp     ToAct
; The speed at BC gets faster towards HL from DE.
PullsHim:
        call    Subtract
        ldax    b
        mvi     d,GAINSBY
        jnc     PullsOn
        mvi     d,-GAINSBY&$ff
PullsOn:
        add     d
        jm      PullsBack
        cpi     FLIESAT
        jc      HasPulled
        mvi     a,FLIESAT
        jmp     HasPulled
PullsBack:
        cpi     -FLIESAT&$ff
        jnc     HasPulled
        mvi     a,-FLIESAT&$ff
HasPulled:
        stax    b
        ret
; Lightning is to strike at column HL.
CallsAt:
        push    h
        call    StoreMe
        pop     h
        shld    MyX
        lhld    SelfY
        shld    MyY
        lxi     d,0
        mvi     b,KIND333
        jmp     SendStored
; 320: and then all along the room.
HeCallsAll:
        mvi     b,RAISES
        call    ShowsTwo
        lda     MyCount
        ora     a
        mvi     c,51
        jz      CallsNext
        mvi     c,10
CallsNext:
        call    TicksGo
        rc
        lda     MyCount
        add     a
        add     a
        add     a
        adi     2*2              ; column 2, 6, 10 and so on
        mov     h,a
        mvi     l,0
        call    CallsAt
        lxi     h,MyCount
        inr     m
        mov     a,m
        cpi     CALLSALL
        rc
        mvi     a,11
        jmp     ToAct
HeIsBeaten:                      ; 1000
        call    IsHarmless
        ori     UNTOUCHED
        mov     m,a
        xra     a
        sta     MyXM
        lhld    MyX
        shld    HisGoal
        call    SmokeHere
        call    SmokeHere
        call    SmokeHere
        call    SmokeHere
        mvi     a,SND72
        call    ActComes
HeSinks:                         ; 1001
        call    HeTrembles
        mvi     c,5
        call    FallMe
        ani     FLOOR
        jnz     ActComes
        ret
HeTrembles:
        lda     FrameCount
        rrc
        lxi     d,32
        jc      TremblesSo
        lxi     d,-32
TremblesSo:
        lhld    HisGoal
        dad     d
        shld    MyX
        mvi     a,CRIES
        jmp     ShowPicture
HeKneels:                        ; 1002
        call    HeTrembles
        mvi     c,151
        call    TicksGo
        jnc     ActComes
        ret
HeStandsUp:                      ; 1003
        mvi     a,ISSET
        call    ShowPicture
        mvi     c,31
        call    TicksGo
        rc
        mvi     a,-127&$ff
        sta     MyYM
        xra     a
        call    FaceRight
        jmp     ActComes
HeLeaves:                        ; 1004: through whatever is above him
        mvi     a,SHOOTSUP
        call    ShowPicture
        call    Drift
        lda     MyY+1
        cpi     3
        rnc
        mvi     a,SND29
        lxi     h,0
        shld    MyXM             ; and MyYM
        call    ActComes
HeIsGone:
        xra     a
        sta     MyPicture
        ret

        .in     game/hercurly.inc
