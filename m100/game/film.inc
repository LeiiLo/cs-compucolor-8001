; Chapter 11 E, the end: nobody plays here, everything is as the scripts have it. The walls close in, Balrog comes through the ceiling and
; flies off with the two, and then the names go by at the right while one sees again whom he has met.
; Times are the original's ticks, 3.2 in a frame, and speeds eighths of its pixels in a frame.
        .in     game/hellacts.inc
MOSTSHOTS .eq   1                ; nobody shoots
SHOTSIZE .eq    8
SHOCKTIME .eq   5                ; as in weapon.inc
FULLROUNDS .eq  100
; Carry if A and the byte at HL, both half tiles, are 3 or less apart.
IsClose:
        sub     m
        adi     3
        cpi     7
        ret

; The names. RollOn: they go by. A row every 32 ticks, as fast as the original's. When the last is there it is over: RollOn is 0 again.
ROLLTICKS .eq   32
RollCredits:
        lda     RollOn
        ora     a
        rz
        lxi     h,RollTime
        lda     TicksNow
        add     m
        mov     m,a
        sui     ROLLTICKS
        rc
        mov     m,a
        lxi     h,Panel
        lxi     d,Panel+WIDE
        mvi     b,HIGH-1*WIDE
RollCell:
        ldax    d
        call    SetCell
        inx     d
        inx     h
        dcr     b
        jnz     RollCell
        mvi     b,WIDE
        call    ClearCells
        lhld    RollAt
        mvi     c,HIGH-1
        call    PanelText
        lhld    TextEnded
        shld    RollAt
        sui     OPEND
        rnz
        sta     RollOn
        ret

; It lets the names begin: 5. 9: a script that waits goes on when they are over. 11: how long it took him, on the last page.
ActRoller:
        lda     MyAct
        cpi     5
        jz      RollBegins
        cpi     9
        jz      RollHolds
        cpi     11
        rnz
        xra     a
        sta     MyAct
        lxi     h,0
        shld    ClockShown
        jmp     ShowClock
RollBegins:
        xra     a
        sta     MyAct
        call    PanelClear
        lxi     h,CreditText
        shld    RollAt
        mvi     a,1
        sta     RollOn
        sta     Message          ; the panel is not for anything else
        ret
RollHolds:
        lda     RollOn
        ora     a
        rz
        mvi     a,30
        sta     ScriptCount
        ret

; He. 0: he stands, 2: he looks up, 40: he holds on to the wall, 50: he falls, and runs on where he is.
RUNSAT  .eq     50
ActQuote:
        lda     MyAct
        cpi     RUNSAT
        jnc     QuoteFalls
        ora     a
        jz      StandsThere
        cpi     40
        mvi     a,4
        jz      StandsThere
        mvi     a,1
StandsThere:
        call    ShowPicture
FallsDown:
        xra     a
        sta     MyXM
        mvi     c,FILMFALLS
        jmp     FallMe
FILMFALLS .eq   10
QuoteFalls:
        call    FallsDown
        ani     FLOOR
        mvi     a,2
        jz      ShowPicture
        lda     FrameCount
        rrc
        rrc
        ani     1
        adi     2
        jmp     ShowPicture

; Curly. 20: she looks up, 30: she goes back for 32 ticks, and does not turn round.
GOESBACK .eq    13
ActHer:
        lda     MyAct
        cpi     30
        jz      StepsBack
        cpi     20
        mvi     a,3
        jz      StandsThere
        xra     a
        jmp     StandsThere
StepsBack:
        call    LooksBack
        lda     FrameCount
        rrc
        ani     1
        call    ShowPicture
        mvi     c,FILMFALLS
        jmp     FallMe
LooksBack:
        mvi     a,GOESBACK
        call    LooksSpeed
        call    Negate8
        sta     MyXM
        ret
Negate8:
        mov     a,e
        cma
        inr     a
        ret

; A wall. 10: it begins to close in, a column every 130 ticks: the original's take 100, but the words before Balrog comes do not take so long there.
WALLHIGH .eq    20
WALLEVERY .eq   130
ActWall:
        lda     MyAct
        ora     a
        rz
        cpi     10
        jnz     WallWaits
        inr     a
        call    ToAct
WallWaits:
        mvi     c,WALLEVERY
        call    TicksGo
        rc
        mvi     a,6
        sta     Shake
        lda     MyX+1
        rrc
        ani     $7f
        mov     b,a
        lda     MyY+1
        rrc
        ani     $7f
        mov     c,a
        mvi     d,WALLHIGH
WallTile:
        push    b
        push    d
        mvi     a,TILEWALL
        call    SetTile
        pop     d
        push    d
        mov     a,d
        ani     3
        cz      PeekKeys
        pop     d
        pop     b
        inr     c
        dcr     d
        jnz     WallTile
        >WHICHWAY
        lxi     d,512
        jnz     WallGoesOn
        lxi     d,-512
WallGoesOn:
        lhld    MyX
        dad     d
        shld    MyX
        ret

; Balrog. 9 of the original's kinds falls through the ceiling, and lands.
FALLSTHROUGH .eq 13              ; frames before anything stops him
LANDSFAST .eq  5
SPRINGS .eq     1
DUCKS   .eq     2
FLIGHT  .eq     410              ; a frame, in the units of a place
ActArrives:
        lxi     h,MyAct
        mov     a,m
        ora     a
        jnz     HasLanded
        mvi     a,SPRINGS
        call    ShowPicture
        lxi     h,MyTimer
        mov     a,m
        cpi     FALLSTHROUGH
        jnc     FallsOnFloor
        inr     m
        lxi     h,MyYM
        mov     a,m
        adi     LANDSFAST
        mov     m,a
        jmp     Drift
FallsOnFloor:
        mvi     c,LANDSFAST
        call    FallMe
        ani     FLOOR
        rz
        call    ActComes
        jmp     ShakeHouse
HasLanded:
        lxi     h,MyTimer
        mov     a,m
        cpi     5
        mvi     a,0
        jnc     ShowPicture
        inr     m
        mvi     a,DUCKS
        jmp     ShowPicture
; 20: he crouches for 20 ticks, 21: he goes up through the rock with the two, and is gone.
ActBalrog:
        lxi     h,BalrogActs
        lda     MyAct
        sui     20
        jnc     ActsBy
        xra     a
        jmp     ShowPicture
BalrogActs:
        .dw     Crouches,TakesOff
Crouches:
        mvi     a,DUCKS
        call    ShowPicture
        mvi     c,20
        call    TicksGo
        rc
        call    ActComes
        mvi     a,KIND150        ; he has them now
        call    TakesAlong
        mvi     a,KIND117
        call    TakesAlong
        lxi     b,0*256+2
        call    TwoRiders
TakesOff:
        mvi     a,SPRINGS
        call    ShowPicture
        call    CarriesThem
        lhld    MyY
        lxi     d,-FLIGHT
        dad     d
        shld    MyY
        mov     a,h
        ora     a
        jm      RemoveMe
        rrc
        ani     $7f
        mov     c,a
        lxi     h,MyCount        ; the row that he broke last
        cmp     m
        rz
        mov     m,a
        cpi     ROCKENDS
        rnc
        mvi     a,3
        sta     Shake
        mvi     a,SND44
        call    SmokeHere
        lda     MyX+1
        rrc
        ani     $7f
        dcr     a
        mov     b,a
        lda     MyCount
        mov     c,a
        mvi     d,3
BreaksTile:
        push    b
        push    d
        mvi     a,TILEEMPTY
        call    SetTile
        pop     d
        pop     b
        inr     b
        dcr     d
        jnz     BreaksTile
        ret
ROCKENDS .eq    35-8             ; the rows before this one are rock: the map begins with the eighth

; All things of kind A are gone.
TakesAlong:
        mov     c,a
        lxi     h,Things
        lxi     d,THINGSIZE
        mvi     b,MOSTTHINGS
IsTaken:
        mov     a,m
        cmp     c
        jnz     NotTaken
        mvi     m,0
        push    h
        inx     h
        mvi     m,0
        push    d
        lxi     d,5
        dad     d
        mvi     m,0
        inx     h
        inx     h
        mvi     m,0
        pop     d
        pop     h
NotTaken:
        dad     d
        dcr     b
        jnz     IsTaken
        ret

; Two hold on to him, C = whose places these are.
TwoRiders:
        mvi     c,0
MoreRiders:
        push    b
        call    StoreMe
        pop     b
        push    b
        mov     e,c
        mvi     d,0
        mvi     b,KIND355
        call    SendStored
        pop     b
        inr     c
        mov     a,c
        ani     1
        jnz     MoreRiders
        ret
CarriesThem:
        lhld    MyX
        shld    CarrierX
        lhld    MyY
        shld    CarrierY
        ret
; One of them. 0 and 1: he and she at Balrog's sides, 2 and 3: on his head.
ActRider:
        lda     MyXM             ; it goes nowhere by itself, so that says which one it is
        add     a
        add     a
        mov     e,a
        mvi     d,0
        lxi     h,RiderPlaces
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        inx     h
        push    h
        lhld    CarrierX
        dad     d
        shld    MyX
        pop     h
        mov     e,m
        inx     h
        mov     d,m
        lhld    CarrierY
        dad     d
        shld    MyY
        lda     MyXM
        ani     1
        jmp     ShowPicture
RiderPlaces:
        .dw     -14*32,10*32,14*32,10*32,-7*32,-19*32,4*32,-19*32

; Balrog in the air, with the two on his head: he goes up and down a little. 20: he flies off to the right.
HOVERFAST .eq   26
ActFlies:
        lxi     h,MyAct
        mov     a,m
        ora     a
        jz      TakesPlace
        cpi     20
        jz      FliesAway
        lxi     h,MyCount        ; up and down about its height
        lda     MyY+1
        cmp     m
        mvi     b,2
        jm      FliesHow
        mvi     b,-2&$ff
FliesHow:
        lda     MyYM
        add     b
        mov     c,a
        jp      IsDown
        cma
        inr     a
IsDown:
        cpi     HOVERFAST
        jnc     ShowsFlight
        mov     a,c
        sta     MyYM
        jmp     ShowsFlight
FliesAway:
        lxi     h,MyXM
        mov     a,m
        cpi     100
        jnc     ShowsFlight
        adi     3
        mov     m,a
        lxi     h,MyYM
        dcr     m
ShowsFlight:
        call    Drift
        call    CarriesThem
        lda     FrameCount
        rrc
        ani     1
        jz      ShowPicture
        mvi     a,SPRINGS
        jmp     ShowPicture
TakesPlace:
        mvi     m,1
        lda     MyY+1
        sta     MyCount
        call    CarriesThem
        mvi     c,2
        jmp     MoreRiders

; Clouds come in at the right. Each is far or near, that is small and slow or not.
CLOUDEVERY .eq  5
ActClouds:
        lxi     h,MyTimer
        dcr     m
        rp
        mvi     m,CLOUDEVERY-1
        call    StoreMe
        lda     MapWidth
        add     a
        inr     a
        mov     h,a
        mvi     l,0
        shld    MyX
        call    Random
        ani     31
        mov     h,a
        mvi     l,0
        shld    MyY
        call    Random
        mov     c,a
        ani     3
        mov     e,a
        mvi     d,0
        lxi     h,CloudSpeeds
        dad     d
        mov     e,m
        mvi     d,0
        cpi     2
        mvi     b,KIND295
        jnc     SendStored
        mvi     b,KIND1295
        jmp     SendStored
CloudSpeeds .db -26&$ff,-51&$ff,-51&$ff,-102&$ff
ActCloud:
        lda     MyX+1
        dcr     a
        jm      RemoveMe
        jmp     Drift

; Who lies and sits in the clinic. 0: he sits, 10: he lies there, 20: he does, and blinks.
ActGaudi:
        lda     MyAct
        ora     a
        jz      ShowPicture
        cpi     10
        mvi     a,1
        jz      ShowPicture
        lda     FrameCount
        rrc
        rrc
        ani     1
        inr     a
        jmp     ShowPicture
; Who blinks now and then.
ActBlinks:
        lda     MyAct
        ora     a
        jnz     EyesShut
        call    Random
        cpi     6
        mvi     a,0
        jnc     ShowPicture
        mvi     a,1
        sta     MyAct
EyesShut:
        mvi     a,1
        call    ShowPicture
        mvi     c,8
        call    TicksGo
        rc
        xra     a
        sta     MyAct
        ret
; Two pictures in turns.
ActPlays:
        lda     FrameCount
        rrc
        ani     1
        jmp     ShowPicture
; Malco's four. 20: one has power, 22: it goes up in smoke.
ActPowers:
        lda     MyAct
        ora     a
        jz      ShowPicture
        cpi     22
        jz      BecomesSmoke
        lda     FrameCount
        rrc
        ani     1
        inr     a
        inr     a
        jmp     ShowPicture
BecomesSmoke:
        mvi     b,4
ManySmokes:
        push    b
        call    SmokeHere
        pop     b
        dcr     b
        jnz     ManySmokes
        jmp     RemoveMe

; Itoh, and Sue, who faces right: in the machine they turn back into what they were. After 80 ticks there are but shadows, for 50, and one comes out
; and falls to the floor.
ActCured:
        lda     MyAct
        ora     a
        jz      InMachine
        dcr     a
        jz      IsShadow
        mvi     a,3
        call    ShowCured
        jmp     FallsDown
InMachine:
        call    ShowCured
        mvi     c,80
        call    TicksGo
        rc
        jmp     ActComes
IsShadow:
        lda     FrameCount
        ani     1
        inr     a
        call    ShowCured
        mvi     c,90
        call    TicksGo
        rc
        jmp     ActComes
; Picture A of him, or that of her.
ShowCured:
        mov     b,a
        push    b
        >WHICHWAY
        pop     b
        mov     a,b
        jz      ShowPicture
        adi     4
        cpi     6
        jc      ShowPicture
        dcr     a                ; she has only one shadow
        jmp     ShowPicture

; Misery on the statue. 10: she turns round.
ActMisery:
        lda     FrameCount
        rrc
        ani     1
        mov     b,a
        lda     MyAct
        ora     a
        mov     a,b
        jz      ShowPicture
        adi     2
        jmp     ShowPicture

; Who comes down in the end: his place says who it is.
FIRSTLAST .eq   11
ActLastly:
        lda     MyKind
        cpi     KIND1352
        mvi     a,0
        jz      StandsThere
        lda     MyX+1
        rrc
        ani     $7f
        sui     FIRSTLAST
        mov     e,a
        mvi     d,0
        lxi     h,LastLooks
        dad     d
        mov     a,m
        jmp     StandsThere
LastLooks .db   0,1,0,2,0,3,4,5
