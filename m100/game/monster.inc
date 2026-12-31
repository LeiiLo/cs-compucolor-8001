; Monster X, at the end of the hall. He is nine things, one right after the other: his four treads, upper left and right, lower left and
; right, then his middle, which sees to the time and to all of him, and four eyes. His doors, wings and ports are only drawn: see DrawMonster.
; Times are frames, and places those of thing.inc. What the original does in ticks is in docs of tools/oracle/monster.py.
TREADS  .eq     4
EYES    .eq     4
WINDSIZE .eq    2                ; Winds holds the slots of the treads that he is near
MOSTWINDS .eq   TREADS
FIRSTTREAD .eq  -TREADS*THINGSIZE
MIDDLEY .eq     12*512+256
EYELIFE .eq     100              ; of the lower two. The upper have what their record says
EYESBY  .eq     32*4             ; how far his doors open for the eyes, in quarters of a pixel, and
HATCHBY .eq     20*4             ; for the hatch
DOORSPEED .eq   13               ; a frame
; What the middle does.
SLEEPS  .eq     0
WAKES   .eq     1                ; what the script tells him
RUNSLEFT .eq    2
RUNSRIGHT .eq   3
STOPS   .eq     4
LOOKS   .eq     5                ; the eyes are open
LOOKSNOT .eq    6
GIANTGAPES   .eq     7                ; the hatch is open
GAPESNOT .eq    8
GIANTBURSTS  .eq     9
GIANTISGONE  .eq     10
; For how long, in frames.
WAKING  .eq     32
RUNS    .eq     38
STOPPING .eq    16
LOOKING .eq     94
BURSTTIME .eq   32
QUAKING .eq     16
OPENLOSS .eq    50               ; of his life, while the hatch is open: a quarter of what it is there
; Every tenth tick another eye shoots, and every thirtieth another port, first 40 and 30 after it is open.
EYEFIRST .eq    200              ; in fifths of a tick
EYETIME .eq     50
PORTTIME .eq    150
TIMEGOES .eq    16               ; a frame

ActMonster:
        call    PeekKeys         ; all his parts take 50 ms
        lhld    Slot
        shld    Monster
        lxi     h,MIDDLEY
        shld    MyY
        lda     MyAct
        ora     a
        jnz     MonsterWoke
        sta     DoorsAt          ; he may have died in the fight before
        sta     DoorsTo
        sta     DoorsFor
        jmp     EyesFollow
MonsterWoke:
        call    SeeRival
        call    ShowBoss
        call    MovesOn
        call    MovesDoors
        call    DoorsShoot
        lda     MyLife
        ora     a
        jnz     MonsterLives
        lda     MyAct
        cpi     GIANTBURSTS
        jnc     MonsterLives
        lxi     h,GIANTBURSTS
        shld    MyAct            ; and MyTimer
        mvi     a,TREADSTOPS     ; all of them run out
        call    OrderTreads
MonsterLives:
        call    MonsterActs
EyesFollow:
        xra     a
        sta     MyPicture
        lhld    Slot
        lxi     d,THINGSIZE+THINGX
        dad     d
        lxi     b,EyePlaces
NextEye:
        push    h
        ldax    b
        call    BesideHim
        xchg
        pop     h
        inx     b
        mov     m,e
        inx     h
        mov     m,d
        inx     h
        ldax    b
        inx     b
        mov     m,a
        inx     h
        ldax    b
        inx     b
        mov     m,a
        lxi     d,THINGSIZE-3
        dad     d
        mov     a,c
        cpi     #EyePlaces+12
        jnz     NextEye
; They can be hurt while the doors are open for them, and he while the hatch is.
        lda     DoorsFor
        mov     b,a
        cpi     EYESBY
        mvi     a,BUSY
        jnz     EyesSafe
        mvi     a,BUSY+SHOOTABLE+2
EyesSafe:
        sta     KindTable+EYEFLAGS
        mov     a,b
        cpi     HATCHBY
        mvi     a,BUSY
        jnz     HatchSafe
        mvi     a,BUSY+SHOOTABLE+4
HatchSafe:
        sta     KindTable+MONSTERFLAGS
        ret
EyePlaces:
        .db     -22&$ff          ; pixels across, and how high
        .dw     MIDDLEY-512
        .db     28
        .dw     MIDDLEY-512
        .db     -15&$ff
        .dw     MIDDLEY+448
        .db     17
        .dw     MIDDLEY+448
EYEFLAGS .eq    KINDSIZE*KIND1202+KINDFLAGS
MONSTERFLAGS .eq KINDSIZE*KIND1200+KINDFLAGS
; HL = the place A pixels, which has a sign, beside Me.
BesideHim:
        mov     l,a
        ral
        sbb     a
        mov     h,a
        dad     h
        dad     h
        dad     h
        dad     h
        dad     h
        xchg
        lhld    MyX
        dad     d
        ret

MonsterActs:
        lda     MyAct
        dcr     a
        jz      GiantWaking
        dcr     a
        jz      RunningLeft
        dcr     a
        jz      RunningRight
        dcr     a
        jz      GiantStopping
        dcr     a
        jz      GiantLooking
        dcr     a
        jz      GiantShutting
        dcr     a
        jz      GiantGaping
        dcr     a
        jz      GiantShutting
        dcr     a
        jz      GiantBursting
; The ground quakes, and all of him is gone but one.
        mvi     b,QUAKING
        call    MyTime
        jc      ShakeHouse
        lxi     h,0
        shld    Monster
        lhld    Slot
        lxi     d,FIRSTTREAD
        dad     d
        lxi     b,TREADS+1+EYES*THINGSIZE        ; whole, for one may hold what an eye has left
        call    ClearBytes
        pop     h                ; the eyes do not follow any more
        lhld    MyY
        lxi     d,-24*32
        dad     d
        shld    MyY
        mvi     a,KIND159
        jmp     BecomeKind

; He is drawn to the middle of his treads: a sixteenth of the way in each tick, 3/16 a frame.
MovesOn:
        lxi     h,0
        push    h
        lhld    Slot
        lxi     d,FIRSTTREAD+THINGX
        dad     d
        mvi     c,TREADS
NextMean:
        mov     e,m
        inx     h
        mov     d,m
        push    h
        lhld    MyX
        xchg
        call    Subtract
        xchg
        pop     h
        xthl                     ; the sum is under it
        dad     d
        xthl
        lxi     d,THINGSIZE-1
        dad     d
        dcr     c
        jnz     NextMean
        pop     h                ; four times the way
        mov     d,h
        mov     e,l
        dad     h
        dad     d
        mov     a,h              ; and HL = 3/64 of that
        ral
        sbb     a
        dad     h
        ral
        dad     h
        ral
        mov     l,h
        mov     h,a
        xchg
        lhld    MyX
        dad     d
        shld    MyX
        ret

; The doors open and shut. DoorsAt is how far they are, DoorsTo where they go, and DoorsFor how far they were when they last stood
; open. What is behind them can be hurt until they are shut again.
MovesDoors:
        lxi     h,DoorsAt
        lda     DoorsTo
        mov     b,a
        cmp     m
        rz
        mov     a,m
        jc      DoorsShut
        adi     DOORSPEED
        cmp     b
        jc      DoorsMove
        mov     m,b
        mov     a,b
        sta     DoorsFor         ; it begins now
        cpi     EYESBY
        lxi     h,EYEFIRST*256
        jz      FirstShot
        lxi     h,PORTTIME*256
FirstShot:
        shld    NextPort         ; and PortTimer
        ret
DoorsShut:
        sui     DOORSPEED
        jz      AreShut
        jnc     DoorsMove
AreShut:
        xra     a
        sta     DoorsFor
DoorsMove:
        mov     m,a
        ret

; Behind the open doors one after the other shoots: an eye at him, or a port one of the fish.
DoorsShoot:
        lda     DoorsFor
        ora     a
        rz
        cpi     EYESBY
        mvi     b,EYETIME
        jz      KnowTime
        mvi     b,PORTTIME
KnowTime:
        lxi     h,PortTimer
        mov     a,m
        sui     TIMEGOES
        mov     m,a
        rnc
        add     b
        mov     m,a
        dcx     h                ; NextPort
        mov     a,m
        inr     m
        ani     3
        mov     c,a
        lda     DoorsFor
        cpi     EYESBY
        jnz     PortShoots
        mov     a,c              ; the eye C, if it is there
        call    ThingAfter
        mov     a,m
        cpi     KIND1202
        rnz
        inx     h
        inx     h
        xchg
        lhld    MyX
        push    h
        lhld    MyY
        push    h
        lxi     h,MyX
        xchg
        mvi     b,4
        call    CopyBytes
        mvi     a,KIND156        ; as the Gaudis do
        call    ShootAtHim
        pop     h
        shld    MyY
        pop     h
        shld    MyX
        ret
PortShoots:
        mov     a,c
        push    psw
        call    ThingAfter       ; the tread before that
        lxi     d,FIRSTTREAD-THINGSIZE+THINGX
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        lhld    MyX              ; the wing is halfway to its tread
        dad     d
        mov     a,h
        rar
        mov     h,a
        mov     a,l
        rar
        mov     l,a
        push    h
        call    StoreMe
        pop     h
        shld    MyX
        pop     psw
        push    psw
        rar
        mvi     a,-30&$ff
        jnc     AtLeftPort
        mvi     a,30
AtLeftPort:
        call    BesideHim
        shld    MyX
        lxi     h,MIDDLEY-704
        pop     psw
        mov     c,a
        cpi     2
        jc      UpperPort
        lxi     h,MIDDLEY+704
UpperPort:
        shld    MyY
        mvi     b,0
        lxi     h,PortWays
        dad     b
        mov     e,m
        mvi     d,0
        mvi     b,KIND158
        call    SendStored
        mvi     a,SND39
        ret
PortWays:
        .db     $60,$20,$a0,$e0
; HL = the thing A+1 after Me.
ThingAfter:
        inr     a
        add     a
        add     a
        add     a
        add     a
        mov     e,a
        mvi     d,0
        lhld    Slot
        dad     d
        ret

GiantWaking:
        mvi     b,WAKING
        call    MyTime
        rc
; To the side where he is.
RunsAtHim:
        call    FaceHim
        >WHICHWAY
        jnz     RunsToRight
RunsToLeft:
        lxi     h,RUNSLEFT
        mvi     a,TREADLEFT
        jmp     BeginsRun
RunsToRight:
        lxi     h,RUNSRIGHT
        mvi     a,TREADRIGHT
BeginsRun:
        shld    MyAct            ; and MyTimer
        lxi     h,MyCount
        inr     m
; The treads do A, one after the other.
OrderTreads:
        mov     c,a
        lhld    Slot
        lxi     d,FIRSTTREAD+THINGYM
        dad     d
        lxi     d,OrderTimes
NextOrder:
        ldax    d
        ora     a
        rz
        mov     m,a
        inx     h
        inx     h
        mov     m,c              ; MyCount
        inx     d
        mvi     a,THINGSIZE-2
        call    AddToHL
        jmp     NextOrder
OrderTimes:
        .db     1,2,3,3,0
AddToHL:
        add     l
        mov     l,a
        rnc
        inr     h
        ret
RunningLeft:
        call    RunIsOver
        rc
        mvi     a,TREADSTOPS
        jz      StopsNow
        call    FaceHim
        >WHICHWAY
        rz                       ; he is still ahead
        jmp     RunsToRight
RunningRight:
        call    RunIsOver
        rc
        mvi     a,TREADSTOPS+1
        jz      StopsNow
        call    FaceHim
        >WHICHWAY
        rnz
        jmp     RunsToLeft
; Carry until the time is over. Then Z if this was the third or a later one.
RunIsOver:
        lxi     h,MyTimer
        mov     a,m
        cpi     RUNS
        jnc     HasRun
        inr     m
        ret
HasRun:
        lda     MyCount
        cpi     3
        sbb     a                ; with carry until the third
        ora     a
        ret
StopsNow:
        lxi     h,STOPS
        shld    MyAct
        jmp     OrderTreads
GiantStopping:
        mvi     b,STOPPING
        call    MyTime
        rc
        lda     MyLife
        sta     HadLife
        call    HasEyes
        lxi     h,LOOKS
        mvi     a,EYESBY
        jc      TellDoors
        lxi     h,GIANTGAPES
        mvi     a,HATCHBY
TellDoors:
        shld    MyAct
        sta     DoorsTo
        ret
; Carry if there is an eye left.
HasEyes:
        lhld    Slot
        lxi     d,THINGSIZE
        mvi     b,EYES
AnyEye:
        dad     d
        mov     a,m
        cpi     KIND1202
        stc
        rz
        dcr     b
        jnz     AnyEye
        ora     a
        ret
GiantLooking:
        call    HasEyes
        jnc     ShutsDoors
        jmp     StaysOpen
GiantGaping:
        lda     HadLife
        lxi     h,MyLife
        sub     m
        cpi     OPENLOSS+1
        jnc     ShutsDoors
StaysOpen:
        mvi     b,LOOKING
        call    MyTime
        rc
ShutsDoors:
        xra     a
        sta     MyCount
        mov     h,a
        lda     MyAct
        inr     a
        mov     l,a
        mov     a,h
        jmp     TellDoors
GiantShutting:
        mvi     b,STOPPING
        call    MyTime
        rc
        jmp     RunsAtHim

GiantBursting:
        mvi     a,2
        sta     Shake
        lda     MyTimer
        ani     3
        mvi     a,SND52
        call    StoreMe          ; smoke somewhere in him
        call    Random
        ani     127
        sui     64
        call    BesideHim
        shld    MyX
        call    Random
        ani     15
        lxi     h,MyY+1
        adi     MIDDLEY/256-8
        mov     m,a
        lxi     d,0
        mvi     b,KIND4
        call    SendStored
        mvi     b,BURSTTIME
        call    MyTime
        rc
        lxi     h,GIANTISGONE
        shld    MyAct
        mvi     a,SND26
        ret

        .in     game/smoke.inc

; What is left of him trembles, and falls.
WRECKSHAKES .eq 16
WRECKFALLS .eq  10
ActWreck:
        xra     a
        call    ShowPicture
        lxi     h,MyTimer
        inr     m
        mov     a,m
        push    psw
        ani     7
        cz      SmokeHere
        pop     psw
        cpi     WRECKSHAKES
        jnc     GiantWreckFalls
        rar
        mvi     a,8
        jc      WreckTrembles
        mvi     a,-8&$ff
WreckTrembles:
        lxi     h,MyX
        jmp     DriftAlong
GiantWreckFalls:
        mvi     a,-13&$ff
        sta     MyXM
        lxi     h,MyYM
        mov     a,m
        adi     WRECKFALLS
        jm      FallsFast
        mov     m,a
FallsFast:
        call    Drift
        lda     MyY+1
        cpi     20*2
        rc
        jmp     RemoveMe

; A tread. It begins what the middle tells it after a while, gets faster, and lifts its end while it does. Me+MyCount is what it is to do,
; and MyYM how long until then. Its speed is in 2 units of a place.
TREADLEFT .eq   1
TREADRIGHT .eq  2
TREADSTOPS .eq  3                ; to the right until it stands, and 4: to the left
TREADFAST .eq   102
TREADGAINS .eq  10
TILTS   .eq     10               ; frames, and always when it stops
TREADHARM .eq   10
UPPERTREAD .eq  9*512
LOWERTREAD .eq  15*512+256       ; 8 pixels higher than in the original, but as far up and down: so both are alike
ActTread:
        xra     a
        sta     MyPicture
        lxi     h,LOWERTREAD
        lda     MyY+1
        cpi     UPPERTREAD/256+4
        jnc     GiantKnowHeight
        lxi     h,UPPERTREAD
GiantKnowHeight:
        shld    MyY
        lxi     h,MyYM
        mov     a,m
        ora     a
        jz      TreadRuns
        dcr     m
        jnz     TreadRuns
        lda     MyCount
        mov     l,a
        mvi     h,0
        shld    MyAct            ; and MyTimer
TreadRuns:
        lda     MyAct
        ora     a
        jz      TreadNear
        lxi     h,MyTimer
        inr     m
        jnz     StillTime
        dcr     m
StillTime:
        lxi     b,TREADFAST*256+TREADGAINS
        dcr     a
        jz      TreadToLeft
        cpi     TREADSTOPS
        jnz     TreadToRight
TreadToLeft:
        mvi     c,-TREADGAINS&$ff
TreadToRight:
        call    HastenRight
        mov     b,a
        lda     MyAct
        cpi     TREADSTOPS
        jc      TreadMoves
        mov     a,b
        jz      StopsFromLeft
        cma
StopsFromLeft:
        ral
        jc      TreadMoves
        lxi     h,0              ; it stands
        shld    MyAct
        mov     a,h
        sta     MyXM
TreadMoves:
        mvi     b,30             ; does he stand on it?
        lxi     d,17*256+$f4
        call    HeIsNear
        push    psw
        lda     MyXM
        mov     l,a
        ral
        sbb     a
        mov     h,a
        dad     h
        xchg
        lhld    MyX
        dad     d
        shld    MyX
        pop     psw
        jnc     TreadNear
        lda     Touching
        ani     FLOOR
        jz      TreadNear
        call    IsTilted
        jc      TreadNear
        lhld    SelfX
        dad     d
        shld    SelfX
        lxi     d,OffsetX
        call    PutHim
TreadNear:
        lda     Hidden
        ora     a
        rnz
        lxi     d,36*256+28      ; what the treads reach, and he in a frame
        mvi     b,46
        call    HeIsNear
        rnc
        lxi     h,WindCount      ; for TreadsHold
        mov     a,m
        inr     m
        add     a
        mov     e,a
        mvi     d,0
        lxi     h,Winds
        dad     d
        xchg
        lhld    Slot
        xchg
        mov     m,e
        inx     h
        mov     m,d
        ret
; Carry if it lifts its end: who is on it then is thrown up.
IsTilted:
        lda     MyAct
        ora     a
        rz
        cpi     TREADSTOPS
        cmc
        rc
        lda     MyTimer
        cpi     TILTS
        ret

; After each of his ticks: the treads that he is near push him, hold him, or throw him up, as JudgeHitMyCharNPC of the original does.
TreadsHold:
        lda     WindCount
        ora     a
        rz
        lxi     h,Winds
NextHold:
        push    psw
        mov     e,m
        inx     h
        mov     d,m
        inx     h
        push    h
        xchg
        mov     a,m              ; there may be another room by now
        cpi     KIND1201
        jnz     HasHeld
        shld    Slot
        call    LoadMe
        call    PlaceSelf
        call    TreadHolds
HasHeld:
        pop     h
        pop     psw
        dcr     a
        jnz     NextHold
        ret
; B = how many pixels he is to the right of it, and C below.
TreadHolds:
        lhld    MyX
        xchg
        lhld    SelfX
        call    PixelsFrom
        mov     b,a
        lhld    MyY
        xchg
        lhld    SelfY
        call    PixelsFrom
        mov     c,a
        adi     12
        cpi     33
        jnc     NotBesideTread
        lhld    PlayerXM
        mov     a,b
        sui     5
        cpi     28
        jnc     MaybeLeftOfIt
        lxi     d,-$200
        dad     d
        mov     a,h
        ral
        jnc     HeldFromLeft     ; he goes away from it as fast
        lxi     d,$400
        dad     d
        shld    PlayerXM
HeldFromLeft:
        mvi     a,WALLLEFT
        call    NowTouching
        lda     MyXM
        cma
        jmp     MaybeRunOver
MaybeLeftOfIt:
        mov     a,b
        adi     32
        cpi     28
        jnc     NotBesideTread
        lxi     d,$200
        dad     d
        mov     a,h
        ral
        jc      HeldFromRight
        lxi     d,-$400
        dad     d
        shld    PlayerXM
HeldFromRight:
        mvi     a,WALLRIGHT
        call    NowTouching
        lda     MyXM
MaybeRunOver:                    ; M if it runs at him
        ral
        jnc     NotBesideTread
        lda     MyAct
        ora     a
        jz      NotBesideTread
        lda     MyY+1            ; at the height of its middle in the original
        cpi     UPPERTREAD/256+4
        mov     a,c
        jc      KnowMiddle
        sui     8
KnowMiddle:
        adi     3
        cpi     7
        jnc     NotBesideTread
        push    b
        mvi     a,TREADHARM
        call    HarmHim
        pop     b
NotBesideTread:
        mov     a,b
        adi     29
        cpi     59
        rnc
        mov     a,c
        sui     8
        cpi     16
        jnc     MaybeOnTread
        lxi     h,PlayerYM+1
        mov     a,m
        ora     a
        jp      TreadOverHim
        lxi     h,0
        shld    PlayerYM
TreadOverHim:
        mvi     a,CEILING
        jmp     NowTouching
MaybeOnTread:
        mov     a,c
        adi     16
        cpi     11
        rnc
        call    IsTilted
        jnc     StandsOnTread
        lxi     h,-$200
        shld    PlayerYM
        jmp     HasFloor
StandsOnTread:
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
        lhld    MyY
        lxi     d,-15*32
        dad     d
        lxi     d,OffsetY
        call    PutHim
HasFloor:
        mvi     a,FLOOR
NowTouching:
        lxi     h,Touching
        ora     m
        mov     m,a
        ret
; A = the pixels from DE to HL, with their sign. They are near.
PixelsFrom:
        call    Subtract
        dad     h
        dad     h
        dad     h
        mov     a,h
        ret

; A fish turns to him by 1 of 256 in each tick, and swims through everything. MyCount is its way: 0 is to the right, 64 down.
FISHTURNS .eq   3
ActSwims:
        lda     Monster+1
        ora     a
        jz      RemoveMe
        lxi     h,MyAct
        mov     a,m
        ora     a
        jnz     FishSwims
        inr     m
        lda     MyXM
        sta     MyCount
FishSwims:
        lda     MyCount
        call    FishSine
        sta     MyYM
        lda     MyCount
        adi     64
        call    FishSine
        sta     MyXM
        call    Drift
; Is he to its right or its left? The sign of its speed across times his way down less its speed down times his way across.
        lxi     h,SelfY
        lxi     d,MyY
        call    HowFar
        mov     c,a
        lda     MyXM
        call    Times
        push    h
        lxi     h,SelfX
        lxi     d,MyX
        call    HowFar
        mov     c,a
        lda     MyYM
        call    Times
        xchg
        pop     h
        call    Subtract
        mov     a,h
        ral
        lda     MyCount
        jc      TurnsLeft
        adi     2*FISHTURNS
TurnsLeft:
        sui     FISHTURNS
        sta     MyCount
; Its pictures: to the right, down to the right, down, up, up to the right. The others are these the other way round.
        adi     16
        rlc
        rlc
        rlc
        ani     7
        mov     c,a
        mvi     b,0
        lxi     h,FishLooks
        dad     b
        mov     a,m
        push    psw
        ani     $10
        call    FaceRight
        pop     psw
        ani     7
        jmp     ShowPicture
FishLooks:
        .db     $10,$11,$12,$01,$00,$03,$14,$13
; A = 51 times the sine of A.
FishSine:
        mov     c,a
        ani     $7f
        cpi     $40
        jc      SineRises
        cma
        adi     $81
SineRises:
        rrc
        rrc
        ani     $1f
        mov     e,a
        mvi     d,0
        lxi     h,FishSines
        dad     d
        mov     a,c
        ral
        mov     a,m
        rnc
        cma
        inr     a
        ret
FishSines:
        .db     0,5,10,15,20,24,28,32,36,39,42,45,47,49,50,51,51
        .in     game/times.inc

; The two walls of the fight: each is six tiles, that hurt, and go away when the script sets WALLGOES.
WALLROWS .eq    6
WALLGOES .eq    20
ActWalls:
        lxi     h,MyAct
        mov     a,m
        mvi     b,TILESHIELD
        cpi     WALLROWS
        jc      WallChanges
        jz      WallStands
        mvi     b,TILEEMPTY
        sui     WALLGOES
        rc
        cpi     WALLROWS
        jnc     RemoveMe
WallChanges:
        inr     m
        mov     c,a
        push    b
        lda     MyY+1
        ora     a
        rar
        add     c
        mov     c,a
        lda     MyX+1
        ora     a
        rar
        mov     h,a
        pop     d
        mov     a,d              ; the tile
        mov     b,h
        jmp     SetTile
WallStands:
        lda     Touching
        ani     WALLLEFT+WALLRIGHT
        rz
        mvi     b,14
        lxi     d,15*256+95
        call    HeIsNear
        mvi     a,1
        jc      HarmHim
        ret

; An eye. The lower two have more life.
ActEye:
        xra     a
        sta     MyPicture
        lxi     h,MyAct
        ora     m
        rnz
        inr     m
        lda     MyY+1
        cpi     MIDDLEY/256
        rc
        mvi     a,EYELIFE
        sta     MyLife
        ret

; He, or the rock, is drawn before all things. His parts are opaque, and lie at whole pages or half of one, so that is fast. What is on top comes last.
WINGWIDE .eq    36
WINGASIDE .eq   3*64             ; they reach further to his middle than away from it
TREADWIDE .eq   36
DOORWIDE .eq    24
FACEWIDE .eq    32
TREADTILTS .eq  2*TREADWIDE      ; behind the flat picture is the tilted
TAKENASIS .eq   $23              ; INX H
TURNEDROUND .eq $2b              ; DCX H
DrawMonster:
        lhld    Monster
        mov     a,h
        ora     a
        jnz     HeIsHere
        ora     l
        rz
        jmp     DrawRock
HeIsHere:
        inx     h
        inx     h
        mov     e,m
        inx     h
        mov     d,m
        xchg
        shld    MonsterX
        xra     a
NextWing:
        push    psw
        call    ItsTread
        lhld    MonsterX
        dad     d
        mov     a,h
        rar
        mov     h,a
        mov     a,l
        rar
        mov     l,a
        pop     psw
        push    psw
        ani     1
        mvi     a,TAKENASIS
        lxi     d,WINGASIDE
        jz      WingWay
        mvi     a,TURNEDROUND
        lxi     d,-WINGASIDE
WingWay:
        dad     d
        sta     PartStep
        mvi     a,WINGWIDE
        call    PlacePart
        pop     psw
        push    psw
        cpi     2
        lxi     h,HIGHWING
        lxi     b,10*256
        jc      GiantHighWing
        lxi     h,LOWWING
        mvi     b,13
GiantHighWing:
        call    PartRow
        call    PartRow
        pop     psw
        inr     a
        cpi     TREADS
        jnz     NextWing
        xra     a
NextTread:
        push    psw
        call    ItsTread
        push    d
        lxi     d,THINGACT-THINGX-1
        dad     d
        mov     a,m              ; as IsTilted
        mov     b,a
        ora     a
        jz      TreadIsFlat
        cpi     TREADSTOPS
        jnc     TreadIsTilted
        inx     h
        mov     a,m
        cpi     TILTS
        jc      TreadIsTilted
        lda     FrameCount       ; its chain runs
        ani     1
        mvi     c,0
        jmp     KnowTilt
TreadIsFlat:
        xra     a
        mov     c,a
        jmp     KnowTilt
TreadIsTilted:
        mov     a,b              ; 1 and 4 one way, 2 and 3 the other
        rrc
        ani     1
        mvi     c,TREADTILTS
KnowTilt:
        ora     a
        mvi     a,TAKENASIS
        jz      TreadWay
        mvi     a,TURNEDROUND
TreadWay:
        sta     PartStep
        pop     h
        push    b
        mvi     a,TREADWIDE
        call    PlacePart
        pop     b
        pop     psw
        push    psw
        cpi     2
        lxi     h,HIGHTREAD
        jc      GiantHighTread
        lxi     h,LOWTREAD
GiantHighTread:
        mov     e,c
        mvi     d,0
        dad     d
        lxi     b,8*256+$0f
        lxi     d,0
        cpi     2
        jc      BothPages
        lxi     b,15*256
        mvi     e,$f0
BothPages:
        push    d
        call    PartRow
        pop     d
        mov     c,e
        call    PartRow
        pop     psw
        inr     a
        cpi     TREADS
        jnz     NextTread
        lda     DoorsAt
        ora     a
        jz      DoorsHide
        mvi     a,TAKENASIS
        sta     PartStep
        lhld    MonsterX
        mvi     a,FACEWIDE
        call    PlacePart
        lxi     h,MONSTERFACE
        lxi     b,11*256
        call    PartRow
        call    PartRow
        call    PartRow
        xra     a
NextLook:
        push    psw
        adi     TREADS+1
        call    ItsTread
        dcx     h
        dcx     h
        dcx     h
        mov     a,m
        cpi     KIND1202
        jnz     HasLooked
        xchg
        mvi     a,8
        call    PlacePart
        pop     psw
        push    psw
        mvi     b,11
        cpi     2
        jc      HighEye
        mvi     b,13
HighEye:
        mvi     c,0
        lxi     h,MONSTEREYE
        call    PartRow
HasLooked:
        pop     psw
        inr     a
        cpi     EYES
        jnz     NextLook
DoorsHide:
        mvi     a,TAKENASIS
        call    DoorPlace
        xchg
        lhld    MonsterX
        call    Subtract
        call    DrawDoor
        mvi     a,TURNEDROUND
        call    DoorPlace
        xchg
        lhld    MonsterX
        dad     d
DrawDoor:
        mvi     a,DOORWIDE
        call    PlacePart
        lxi     h,MONSTERDOOR
        lxi     b,11*256
        call    PartRow
        call    PartRow
        jmp     PartRow
; HL = how far a door is beside him.
DoorPlace:
        sta     PartStep
        lda     DoorsAt
        adi     24*4
        mov     l,a
        mvi     h,0
        dad     h
        dad     h
        dad     h
        ret
; DE = the place across of the thing that is A after his first tread. HL points at its last byte.
ItsTread:
        add     a
        add     a
        add     a
        add     a
        lhld    Monster
        lxi     d,FIRSTTREAD+THINGX
        dad     d
        mov     e,a
        mvi     d,0
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        ret

        .in     game/part.inc

; Draw its columns at HL in page B of the room, and keep the lines in C of what is there. HL and B are the next afterwards, and C is 0.
PartRow:
        push    b
        push    h
        lda     PartCount
        ora     a
        jz      RowDrawn
        lda     CameraY
        cma
        inr     a
        add     b
        cpi     8
        jnc     RowDrawn
        push    h
        mov     l,a
        add     a
        add     l
        add     a
        add     a
        add     l                ; 13 times that
        mov     l,a
        mvi     h,0
        dad     h
        dad     h
        dad     h
        lxi     d,Frame
        dad     d
        lda     PartAt
        mov     e,a
        mvi     d,0
        dad     d
        xchg
        pop     h
        lda     PartFirst
        call    AddToHL
        mov     b,c
        lda     PartCount
        mov     c,a
        mov     a,b
        ora     a
        jnz     GiantNextColumn
        ora     c                ; two at a time
        inr     a
        rar
        mov     c,a
        jnc     PartOdd
PartTwo:
        mov     a,m
        stax    d
        inx     d
PartStepA:
        inx     h
PartOdd:
        mov     a,m
        stax    d
        inx     d
PartStepB:
        inx     h
        dcr     c
        jnz     PartTwo
        jmp     RowDrawn
GiantNextColumn:
        ldax    d
        ana     b
        ora     m
        stax    d
        inx     d
PartStep:
        inx     h
        dcr     c
        jnz     GiantNextColumn
RowDrawn:
        pop     h
        lda     PartWide
        call    AddToHL
        pop     b
        inr     b
        mvi     c,0
        ret
