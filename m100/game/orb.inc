; Chapter 11 D: Ballos as a ball. First he drops onto whoever stands there, opens his eyes and hops after him; then he goes round the room behind a ring of eight
; eyes; and in the end he hangs in a ring of plates, over a floor of spikes, and calls others.
; Ticks are the original's, 3.2 in a frame. OrbXM and OrbYM are its speeds, 512 to a pixel and tick, and what others have are eighths of its pixels in a frame.
MOSTSOLIDS .eq  14
MOSTARCHERS .eq 4                ; the original's are eight, and more than this machine can move and draw
        .in     game/hellacts.inc
        .in     game/arrow.inc
        .in     game/shocks.inc
        .in     game/hercurly.inc
        .in     game/removeall.inc

FIRSTLIFE .eq     200              ; a quarter of the original's 800
LASTLIFE .eq    300              ; and of 1200
EYESHUTS .eq    200-100          ; an eye shuts when it has lost more
ORBOVER  .eq     33               ; the act in which he is beaten
ORBBARE  .eq     25               ; from this one on all of him can be hurt
ORBOPEN .eq     9                ; OrbLid: ticks until his eyes are open

; Where he hangs, and how far he goes.
ORBFLOOR .eq    256*32
ORBLOW  .eq     225*32
ORBMID  .eq     159*32
ORBHIGH .eq     111*32
ORBLEFT .eq     111*32
ORBRIGHT .eq    513*32

ActOrb:
        call    IsHarmless
        lda     TicksNow
        ora     a
        jz      OrbStays
OrbTicks:
        push    psw
        call    OrbTick
        pop     psw
        dcr     a
        jnz     OrbTicks
OrbStays:
        call    OrbIsHurt
        lda     MyAct
        sta     OrbLastAct
        lda     FrameCount       ; the eyes' ring is turned in one turn, and that of the plates in the next
        rrc
        jnc     NoEyesYet
        lxi     h,EyesOpenNext   ; the eyes have one turn when he has two
        mov     a,m
        mvi     m,0
        sta     EyesOpen
        lda     EyesDo
        ora     a
        jz      NoEyesYet
        lhld    EyeTurn
        call    Halve
        mov     a,l
        lxi     h,EyeFar
        lxi     b,EyeRing
        call    RingOf
NoEyesYet:
        lda     FrameCount
        rrc
        jc      NoPlatesYet
        xra     a                ; what is hard is listed for two frames
        sta     SolidCount
        lhld    PlateFar
        mov     a,h
        ora     l
        jz      NoPlatesYet
        lhld    PlateTurn
        call    Halve
        call    Halve
        mov     a,l
        lxi     h,PlateFar
        lxi     b,PlateRing
        call    RingOf
NoPlatesYet:
        lhld    OrbY
        xchg
        lhld    OrbX
        call    GoesThere
        lda     FrameCount
        rrc
        jc      PartsAreAt
        call    PartsGo
        call    PlatesRide
PartsAreAt:
        call    SpikesHurt
        lda     MyAct
        dcr     a
        cpi     ORBOVER-1
        rnc
        lda     FrameCount
        rrc
        cnc     ListSolid
        lhld    OrbLife
        call    ShowsLife
        lda     MyAct
        cpi     20
        rnc
; Until the plates come something flies in from both sides, half as often as in the original.
        lda     TicksNow
        mov     b,a
        lxi     h,DevilWait
        mov     a,m
        sub     b
        mov     m,a
        rnc
        call    Random
        ani     63
        adi     12
        sta     DevilWait
        call    StoreMe
        call    Random
        mov     b,a
        ani     31
        mov     l,a              ; 1 to 32 half pixels of 256 are 8
        mvi     h,0
        dad     h
        dad     h
        dad     h
        dad     h
        dad     h
        lxi     d,112*32
        dad     d
        shld    MyY
        mov     a,b
        ral
        lxi     h,8*32
        lxi     d,1              ; which way it goes shows in its speed
        jc      DevilComes
        lxi     h,632*32
        lxi     d,$ff
DevilComes:
        shld    MyX
        mvi     b,KIND338
        jmp     SendStored

; Me goes to the place HL across and DE down, and takes along who stands on it.
GoesThere:
        push    d
        push    h
        lhld    StandsOn
        xchg
        lhld    Slot
        mov     a,h
        sub     d
        mov     b,a
        mov     a,l
        sub     e
        ora     b
        pop     h
        pop     d
        jnz     NobodyRides
        push    d
        push    h
        xchg
        lhld    MyX
        xchg
        call    Subtract
        xchg
        lhld    SelfX
        dad     d
        shld    SelfX
        call    InTiles
        sta     TileX
        shld    OffsetX
        pop     h
        pop     d
        push    d
        push    h
        lhld    MyY
        xchg
        call    Subtract
        xchg
        lhld    SelfY
        dad     d
        shld    SelfY
        call    InTiles
        sta     TileY
        shld    OffsetY
        pop     h
        pop     d
NobodyRides:
        shld    MyX
        xchg
        shld    MyY
        ret

; HL = quarters of life: 200 fill the line in the first shape, and 300 in the last.
ShowsLife:
        mov     a,h
        ora     l
        rz
        lda     MyAct
        cpi     10
        mov     a,l
        jc      ShowsThat
        call    Halve            ; 5 eighths and a little more
        mov     a,l
        rrc
        rrc
        ani     $3f
        mov     b,a
        rrc
        rrc
        ani     $3f
        add     b
        add     l
        inr     a
ShowsThat:
        mov     b,a
        lda     MyLife
        push    psw
        mov     a,b
        sta     MyLife
        call    ShowBoss
        pop     psw
        sta     MyLife
        ret

; What his parts have lost is his loss, and with the last of it his event runs.
OrbIsHurt:
        lxi     h,OrbShock
        mov     a,m
        ora     a
        jz      OrbIsCalm
        dcr     m
OrbIsCalm:
        lda     OrbDead
        ora     a
        jnz     OrbFalls
        lxi     h,OrbLost
        mov     a,m
        ora     a
        rz
        mvi     m,0
        mov     e,a
        mvi     d,0
        mvi     a,4
        sta     OrbShock
        lhld    OrbLife
        call    Subtract
        jc      OrbHasNone
        mov     a,h
        ora     l
        jz      OrbHasNone
        shld    OrbLife
        ret
OrbHasNone:
        lxi     h,0
        shld    OrbLife
        mvi     a,1
        sta     OrbDead
OrbFalls:
        lda     ScriptOn
        ora     a
        rnz
        xra     a
        sta     OrbDead
        jmp     KillMe           ; that is, his event: see RUNSONKILL

; One of the original's ticks.
OrbTick:
        lhld    OrbWait
        inx     h
        shld    OrbWait
        call    EyesTurn
        call    PlatesTurn
        call    LidsMove
        lxi     h,OrbActs
        lda     MyAct
        jmp     ActsBy
OrbActs .dw     OrbIsAbove,OrbTakesAim,OrbAims,OrbDrops,OrbLies,DoNothing
        .dw     OrbToHop,OrbCrouches,OrbSits,OrbHopsOn
        .dw     OrbIsNew,OrbSinks,DoNothing
        .dw     OrbHasEyes,OrbLifts,DoNothing,OrbGoesLeft,OrbGoesUp,OrbGoesRight,OrbGoesDown
        .dw     OrbLeaves,OrbToMiddle,OrbHasPlates,OrbSpikes,OrbBreaks
        .dw     OrbLong,OrbShort,OrbStops,OrbShort,OrbLong,OrbShort,OrbStops,OrbShort
        .dw     OrbIsBeaten,OrbBursts,OrbIsGoing,DoNothing

; The next act, or act A.
OrbOnward:
        lda     MyAct
        inr     a
OrbNow:
        sta     MyAct
        lxi     h,0
        shld    OrbWait
        ret
; Act A if this one has gone on for DE ticks.
OrbAfter:
        mov     c,a
        lhld    OrbWait
        call    Subtract
        mov     a,c
        jnc     OrbNow
        ret                      ; carry: not yet

OrbIsAbove:                      ; 0: he begins anew
        lxi     h,OrbShown
        lxi     b,PlateRing-OrbShown
        call    ClearBytes
        lxi     h,320*32
        shld    OrbX
        lxi     h,-64*32
        shld    OrbY
        lxi     h,FIRSTLIFE
        shld    OrbLife
        ret
OrbTakesAim:                     ; 100
        mvi     a,1
        sta     OrbShown
        lhld    SelfX
        shld    OrbX
        call    StoreMe
        lhld    SelfX
        shld    MyX
        lhld    SelfY
        shld    MyY
        lxi     d,0
        mvi     b,KIND333
        call    SendStored
        jmp     OrbOnward
OrbAims:                         ; 101
        lxi     d,31
        mvi     a,3
        jmp     OrbAfter
OrbDrops:                        ; 102
        lxi     d,$40
        call    OrbFallsBy
        rnc
        mvi     b,24
        call    CrushesHim
        call    OrbThuds
        jmp     OrbOnward
OrbLies:                         ; 103
        lxi     d,50
        mvi     a,5
        call    OrbAfter
        rc
        sta     OrbOpens         ; it is not 0
        ret
OrbToHop:                        ; 200
        xra     a
        sta     OrbHops
        jmp     OrbOnward
OrbCrouches:                     ; 201
        lxi     h,OrbHops        ; every third time he waits for longer
        inr     m
        mov     a,m
        sui     3
        jnz     OrbOnward
        mov     m,a
        jmp     OrbOnward
OrbSits:                         ; 203
        lda     OrbHops
        ora     a
        lxi     d,50
        jnz     OrbSitsSo
        lxi     d,150
OrbSitsSo:
        mvi     a,9
        call    OrbAfter
        rc
        lxi     h,-$c00
        shld    OrbYM
        lhld    SelfX
        xchg
        lhld    OrbX
        call    Subtract
        lxi     h,$200
        jc      OrbHopsThere
        lxi     h,-$200
OrbHopsThere:
        shld    OrbXM
        ret
OrbHopsOn:                       ; 204
        lxi     d,80*32
        lxi     h,OrbX
        call    WordLess
        lxi     h,$200
        cc      OrbTurns
        lxi     d,544*32
        lxi     h,OrbX
        call    WordLess
        lxi     h,-$200
        cnc     OrbTurns
        call    OrbAcross
        lxi     d,$55
        call    OrbFallsBy
        rnc
        mvi     b,32
        call    CrushesHim
        mvi     a,SND26
        lxi     h,0
        shld    OrbXM
        mvi     c,-51&$ff
        lxi     d,-12*32
        call    OrbShocks
        mvi     c,51
        lxi     d,12*32
        call    OrbShocks
        call    OrbThuds
        mvi     a,7
        jmp     OrbNow
OrbTurns:
        shld    OrbXM
        ret
; Something that runs along the floor from DE beside his middle, at speed C.
OrbShocks:
        push    b
        push    d
        call    StoreMe
        pop     d
        lhld    OrbX
        dad     d
        shld    MyX
        lxi     h,308*32
        shld    MyY
        pop     b
        mov     e,c
        mvi     d,0
        mvi     b,KIND332
        jmp     SendStored
OrbIsNew:                        ; 220
        lxi     h,LASTLIFE
        shld    OrbLife
        lxi     h,0
        shld    OrbXM
        xra     a
        sta     OrbOpens
        sta     OrbLost
        jmp     OrbOnward
OrbSinks:                        ; 221
        lxi     d,$40
        call    OrbFallsBy
        rnc
        call    OrbThuds
        jmp     OrbOnward
OrbHasEyes:                      ; 300
        call    OrbOnward
        lxi     h,0
        shld    EyeTurn
        lxi     h,$c0
        shld    EyeFar
        mvi     a,1
        sta     EyesDo
        lxi     b,KIND342*256+8
; C things of kind B, all in his middle. They count themselves.
OrbMakes:
        xra     a
        sta     RingCount
MakesNext:
        push    b
        call    StoreMe
        lxi     d,0
        pop     b
        push    b
        call    SendStored
        pop     b
        dcr     c
        jnz     MakesNext
        ret
OrbLifts:                        ; 301
        lxi     d,ORBLOW
        call    OrbNears
        lxi     d,51
        mvi     a,15
        jmp     OrbAfter
; He comes an eighth of the way nearer to the height DE.
OrbNears:
        lhld    OrbY
        xchg
        call    Subtract         ; the way
        mvi     a,0
        jnc     NearsBy
        dcr     a
NearsBy:
        mvi     b,3
NearsNext:
        push    psw
        ral
        mov     a,h
        rar
        mov     h,a
        mov     a,l
        rar
        mov     l,a
        pop     psw
        dcr     b
        jnz     NearsNext
        xchg
        lhld    OrbY
        dad     d
        shld    OrbY
        ret

ROUNDSBY .eq    $3aa/16
OrbGoesLeft:                     ; 311
        xra     a
        sta     OrbWay
        lxi     d,-ROUNDSBY
        lxi     h,OrbX
        call    AddsTo
        lxi     d,ORBLEFT
        call    Subtract
        rnc
        xchg
        lxi     h,ORBLEFT
        shld    OrbX
        jmp     OrbOnward
OrbGoesUp:                       ; 312
        mvi     a,1
        sta     OrbWay
        lxi     d,-ROUNDSBY
        lxi     h,OrbY
        call    AddsTo
        lxi     d,ORBHIGH
        call    Subtract
        rnc
        lxi     h,ORBHIGH
        shld    OrbY
        jmp     OrbOnward
OrbGoesRight:                    ; 313
        mvi     a,2
        sta     OrbWay
        lxi     d,ROUNDSBY
        lxi     h,OrbX
        call    AddsTo
        push    h
        lxi     d,ORBRIGHT
        call    Subtract
        pop     h
        jc      RoundsOn
        lxi     h,ORBRIGHT
        shld    OrbX
        jmp     OrbOnward
RoundsOn:                        ; with no eye left he stops in the middle
        lda     EyesOpen
        ora     a
        rnz
        lxi     d,304*32
        call    Subtract
        rc
        lxi     d,32*32
        call    Subtract
        rnc
        mvi     a,20
        jmp     OrbNow
OrbGoesDown:                     ; 314
        mvi     a,3
        sta     OrbWay
        lxi     d,ROUNDSBY
        lxi     h,OrbY
        call    AddsTo
        lxi     d,ORBLOW
        call    Subtract
        rc
        lxi     h,ORBLOW
        shld    OrbY
        mvi     a,16
        jmp     OrbNow
; The word at HL and in HL is DE more.
AddsTo:
        push    h
        call    WordFrom
        dad     d
        xchg
        pop     h
        mov     m,e
        inx     h
        mov     m,d
        xchg
        ret
WordFrom:
        mov     a,m
        inx     h
        mov     h,m
        mov     l,a
        ret
; Carry if the word at HL is less than DE.
WordLess:
        call    WordFrom
        jmp     Subtract

OrbLeaves:                       ; 400
        mvi     a,5
        sta     EyesDo
        jmp     OrbOnward
OrbToMiddle:                     ; 401
        lxi     d,ORBMID
        call    OrbNears
        lxi     d,51
        mvi     a,22
        call    OrbAfter
        rc
        lxi     h,0
        shld    PlateTurn
        lxi     h,192
        shld    PlateFar
        lxi     b,KIND346*256+8
        jmp     OrbMakes
OrbHasPlates:                    ; 410
        lxi     d,51
        mvi     a,23
        jmp     OrbAfter
OrbSpikes:                       ; 411
        mvi     a,1
        sta     SpikesCome
        lda     OrbWait
        ani     7
        mvi     a,SND26
        lxi     d,541
        mvi     a,24
        jmp     OrbAfter
OrbBreaks:                       ; 420
        mvi     a,2
        sta     OrbShown
        mvi     a,6
        sta     EyesDo
        lxi     h,0
        shld    OrbBeat
        mvi     a,10
        sta     Shake
        mvi     a,SND35
        mvi     b,10
        call    OrbSmokes
        jmp     OrbOnward
OrbLong:                         ; 421 and 425
        lxi     d,501
        jmp     OrbBeats
OrbShort:                        ; 422, 424, 426, 428
        lxi     d,201
        jmp     OrbBeats
OrbStops:                        ; 423, 427
        lxi     d,21
OrbBeats:
        push    d
        call    OrbCalls
        pop     d
        lda     MyAct
        inr     a
        cpi     ORBOVER
        jnz     OrbAfter
        mvi     a,ORBBARE
        jmp     OrbAfter
; Every 300 ticks three from his head and eight from the side that he is not on.
OrbCalls:
        lhld    OrbBeat
        inx     h
        shld    OrbBeat
        mov     a,h
        dcr     a
        rnz
        mov     a,l
        cpi     301-256
        jz      OrbCallsAll
        cpi     270-256
        jz      OrbSends
        cpi     290-256
        rnz
OrbSends:
        call    StoreMe
        lhld    OrbX
        shld    MyX
        lhld    OrbY
        lxi     d,-52*32
        dad     d
        shld    MyY
        lxi     d,-77*256        ; up
        mvi     b,KIND353
        call    SendStored
        mvi     a,SND39
        ret
OrbCallsAll:                     ; so many that there are eight. The original's calls eight more, which are too many to be shown
        lxi     h,0
        shld    OrbBeat
        lxi     h,Things
        lxi     d,THINGSIZE
        lxi     b,MOSTARCHERS*256+MOSTTHINGS
StillThere:
        mov     a,m
        cpi     KIND350
        jnz     NotAnArcher
        dcr     b
        rz
NotAnArcher:
        dad     d
        dcr     c
        jnz     StillThere
CallsOne:
        push    b
        call    StoreMe
        call    Random           ; 32 to 272 pixels down
        mov     l,a
        mvi     h,0
        dad     h
        dad     h
        dad     h
        dad     h
        dad     h                ; 32 times that
        lxi     d,32*32
        dad     d
        shld    MyY
        lhld    OrbX
        xchg
        lhld    SelfX
        call    Subtract
        lxi     h,8*32
        lxi     d,1
        jc      CallsFrom        ; he is on the left: they come from there too, as the original's do
        lxi     h,624*32
        lxi     d,$ff
CallsFrom:
        shld    MyX
        mvi     b,KIND350
        call    SendStored
        pop     b
        dcr     b
        jnz     CallsOne
        ret

OrbIsBeaten:                     ; 1000
        lxi     h,0
        shld    OrbXM
        call    OrbOnward
OrbBursts:                       ; 1001
        lda     OrbWait
        ani     15
        mvi     a,SND44
        lda     OrbWait
        ani     3
        mvi     b,1
        cz      OrbSmokes
        lxi     d,151
        mvi     a,35
        call    OrbAfter
        rc
        mvi     a,SND35
        ret
OrbIsGoing:                      ; 1002
        mvi     a,2
        sta     Shake
        lxi     d,50
        mvi     a,36
        call    OrbAfter
        rc
        xra     a
        sta     OrbShown
        sta     EyesDo
        sta     SpikesCome
        mvi     a,KIND353
        call    RemoveAll
        mvi     a,KIND350
        jmp     RemoveAll

; He goes across by his speed.
OrbAcross:
        lhld    OrbXM
        lxi     d,OrbX
        jmp     GoesBySpeed
; He falls, DE faster. Carry if he has come to the floor, and lies there.
OrbFallsBy:
        lhld    OrbYM
        dad     d
        mov     a,h
        ral
        jc      FallsSoFast      ; he still rises
        lxi     d,$c00
        push    h
        call    Subtract
        pop     h
        jc      FallsSoFast
        xchg
FallsSoFast:
        shld    OrbYM
        lxi     d,OrbY
        call    GoesBySpeed
        lhld    OrbY
        mov     a,h
        ral
        cmc
        rnc                      ; he is above the room
        lxi     d,ORBFLOOR
        call    Subtract
        cmc
        rnc
        xchg
        shld    OrbY
        lxi     h,0
        shld    OrbYM
        stc
        ret
; The word at DE is HL/16 more.
GoesBySpeed:
        mov     a,h
        ral
        sbb     a
        dad     h
        ral
        dad     h
        ral
        dad     h
        ral
        dad     h
        ral
        mov     l,h
        mov     h,a
        xchg
        push    h
        call    WordFrom
        dad     d
        xchg
        pop     h
        mov     m,e
        inx     h
        mov     m,d
        ret

; Whoever stands less than B pixels beside his middle is under him.
CrushesHim:
        push    b
        lhld    SelfY
        lxi     d,ORBFLOOR+1280  ; 40 pixels below his middle
        call    Subtract
        pop     b
        rc
        lhld    SelfX
        xchg
        lhld    OrbX
        call    Subtract
        cc      Negate
        mov     a,b
        call    IsLess
        mvi     a,16
        cc      HarmHim
        ret
; The floor shakes, and who stands on it hops.
OrbThuds:
        mvi     a,10
        sta     Shake
        lda     NoControl        ; as he falls down at first: who hops then and cannot go is pushed into the floor
        ora     a
        jnz     ThudSmokes
        lda     Touching
        ani     STANDING
        jz      ThudSmokes
        lxi     h,-$200
        shld    PlayerYM
ThudSmokes:
        call    StoreMe
        lhld    OrbY
        push    h
        lxi     d,40*32
        dad     d
        shld    OrbY
        mvi     b,4
        call    OrbSmokes
        pop     h
        shld    OrbY
        ret
; B clouds of smoke, up to 64 pixels to his sides and 16 above and below.
OrbSmokes:
        push    b
        call    StoreMe
        call    Random
        call    SmokesAside
        xchg
        lhld    OrbX
        dad     d
        shld    MyX
        lhld    OrbY
        shld    MyY
        call    SmokeStored
        pop     b
        dcr     b
        jnz     OrbSmokes
        ret
; HL = A/2 pixels, with a sign.
SmokesAside:
        mov     l,a
        ral
        sbb     a
        mov     h,a
        dad     h
        dad     h
        dad     h
        dad     h
        ret
SmokeStored:
        call    Random
        sta     MyXM
        call    Random
        sta     MyYM
        call    Drift
        lxi     d,0
        mvi     b,KIND4
        jmp     SendStored

LidsMove:
        lda     OrbOpens
        ora     a
        lxi     h,OrbLid
        mov     a,m
        jz      LidsShut
        cpi     ORBOPEN
        rnc
        inr     m
        ret
LidsShut:
        ora     a
        rz
        dcr     m
        ret

; The ring of eyes. EyesDo is 1: it grows, 2: it shrinks a little, 3: it waits for him to go, 4: it turns, 5: twice as fast, 6: slowly the other way round, and
; it comes nearer.
EyesTurn:
        lda     EyesDo
        ora     a
        rz
        lxi     h,EyesDoes
        jmp     ActsBy
EyesDoes .dw    DoNothing,EyesGrow,EyesShrink,EyesWait,EyesGoRound,EyesHurry,EyesComeNear
EyesGrow:
        lhld    EyeFar
        lxi     d,8
        dad     d
        shld    EyeFar
        lxi     d,320
        call    Subtract
        rc
        jmp     EyesOnward
EyesShrink:
        lhld    EyeFar
        lxi     d,-4
        dad     d
        shld    EyeFar
        lxi     d,305
        call    Subtract
        rnc
EyesOnward:
        lxi     h,EyesDo
        inr     m
        ret
EyesWait:
        lda     MyAct
        cpi     16
        rnz
        jmp     EyesOnward
EyesHurry:
        lxi     d,-4
        jmp     EyesTurnBy
EyesGoRound:
        lxi     d,-2
        call    EyesTurnBy
        mov     a,l
        ani     63
        cpi     12
        rnz
; One of them has come to his outer side: there it grinds along the floor, a wall or the ceiling. From there it breaks off a skull.
        mvi     a,SND26
        call    StoreMe
        lda     OrbWay
        add     a
        add     a
        mov     e,a
        mvi     d,0
        lxi     h,GrindsAt
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        inx     h
        push    h
        lhld    OrbX
        dad     d
        shld    MyX
        pop     h
        mov     e,m
        inx     h
        mov     d,m
        lhld    OrbY
        dad     d
        shld    MyY
        lda     OrbWay
        cpi     2
        jnz     SmokeStored
        lxi     d,0
        mvi     b,KIND345
        jmp     SendStored
GrindsAt .dw    0,88*32,-88*32,0,0,-88*32,88*32,0
EyesComeNear:
        lhld    EyeFar
        lxi     d,$101
        call    Subtract
        jc      EyesAreNear
        lhld    EyeFar
        dcx     h
        shld    EyeFar
EyesAreNear:
        lxi     d,1
; HL = EyeTurn, DE more.
EyesTurnBy:
        lhld    EyeTurn
        dad     d
        mov     a,h
        ani     1
        mov     h,a
        shld    EyeTurn
        ret

; The ring of plates: it grows, and then it turns as his acts say. And what comes out of the floor does.
PlatesTurn:
        lhld    PlateFar
        mov     a,h
        ora     l
        rz
        lxi     d,8
        dad     d
        push    h
        lxi     d,449
        call    Subtract
        pop     h
        jnc     PlatesAreOut
        shld    PlateFar
PlatesAreOut:
        lda     MyAct
        sui     23
        rc
        cpi     ORBOVER-23
        rnc
        mov     e,a
        mvi     d,0
        lxi     h,PlatesGo
        dad     d
        mov     a,m
        mov     e,a
        ral
        sbb     a
        mov     d,a
        lhld    PlateTurn
        dad     d
        mov     a,h
        ani     3
        mov     h,a
        shld    PlateTurn
        jmp     SpikesRise
PlatesGo .db    -1,-1,-2,-1,0,1,2,1,0,-1
; Every 30 ticks two columns of the floor are full of spikes. 64 ticks earlier there is smoke.
SPIKEPAIRS .eq  18
SpikesRise:
        lda     SpikesCome
        ora     a
        rz
        lda     SpikesAt
        cpi     SPIKEPAIRS
        rnc
        lxi     h,SpikeWait
        inr     m
        mov     a,m
        cpi     65
        jz      SpikesNear
        cpi     95
        jz      SpikesNear
        cpi     129
        rc
        mvi     m,129-30
        lda     SpikesAt
        inr     a
        sta     SpikesAt
        add     a
        mov     b,a
        push    b
        call    RisesIn
        pop     b
        inr     b
RisesIn:
        push    b
        lxi     b,2*256+19       ; there are some from the start
        call    TileAt
        pop     b
        mvi     c,19
        jmp     SetTile
SpikesNear:
        call    StoreMe
        lda     SpikesAt
        add     a
        add     a
        adi     11
        sta     MyX+1
        mvi     a,38
        sta     MyY+1
        jmp     SmokeStored
; Wherever the floor has the spikes of column 2 it hurts: there are six from the start, which hurt more.
SpikesHurt:
        lhld    SelfY
        mov     a,h
        cpi     37               ; 296 pixels
        rc
        lxi     b,2*256+19
        call    TileAt
        push    psw
        lda     SelfX+1
        rar                      ; no carry: SelfX is less than 80
        mov     b,a
        mvi     c,19
        call    TileAt
        pop     b
        cmp     b
        rnz
        lda     SpikesCome
        ora     a
        mvi     a,5
        jz      HarmHim
        mvi     a,2
        jmp     HarmHim

; The ten words at BC are the ring's: the sines of A of 256 and of an eighth of a turn more each, times the word at HL, quarters of a pixel. The eight across are
; the same from the third on.
RingOf:
        mov     d,a
        push    b
        call    WordFrom
        call    Halve
        mov     e,l              ; halves of a pixel
        pop     h
        mvi     b,4
NextOfRing:
        push    b
        push    d
        push    h
        mov     a,d
        call    SineTimes
        xchg
        pop     h
        mov     m,e
        inx     h
        mov     m,d
        push    h
        lxi     b,7
        dad     b                ; the one opposite
        xra     a
        sub     e
        mov     m,a
        inx     h
        mvi     a,0
        sbb     d
        mov     m,a
        pop     h
        inx     h
        pop     d
        mov     a,d
        adi     32
        mov     d,a
        pop     b
        dcr     b
        jnz     NextOfRing
        lxi     d,8              ; the first two again. HL is at the fifth
        push    h
        dad     d
        xchg
        pop     h
        lxi     b,-8
        dad     b
        mvi     b,4
RingAgain:
        mov     a,m
        stax    d
        inx     h
        inx     d
        dcr     b
        jnz     RingAgain
        ret
; HL = 32 times the sine of A times E/2.
SineTimes:
        mov     b,a
        ani     $7f
        cpi     65
        jc      InFirstQuarter
        cma
        adi     128+1
InFirstQuarter:
        mov     c,b
        lxi     h,Sine64
        mov     b,a
        mov     a,l
        add     b
        mov     l,a
        jnc     SineIsAt
        inr     h
SineIsAt:
        mov     a,m
        ora     a                ; no carry, or it would come in from above
        mvi     d,0
        lxi     h,0
SineNextBit:
        rar
        jnc     SineNoBit
        dad     d
SineNoBit:
        xchg
        dad     h
        xchg
        ora     a
        jnz     SineNextBit
        call    Halve
        call    Halve
        call    Halve
        mov     a,c
        ora     a
        rp
        jmp     Negate
Sine64  .db     0,3,6,9,13,16,19,22,25,28,31,34,37,40,43,46,49,52,55,58,60,63,66,68,71,74,76,79,81,84,86,88,91,93,95,97,99,101,103,105,106
        .db     108,110,111,113,114,116,117,118,119,121,122,122,123,124,125,126,126,127,127,127,128,128,128,128

; What his shots meet of him: the last five things of the room, which have no turn of their own. Each has the same life in every frame, and what it has lost is his.
PartsGo:
        lxi     h,THINGSPLACED-5*THINGSIZE+Things
        lxi     d,PartsAt
        mvi     b,5
PartGoes:
        push    b
        inx     h
        inx     h
        push    h
        lhld    OrbX
        mov     b,h
        mov     c,l
        pop     h
        call    PartIsAt
        push    h
        lhld    OrbY
        mov     b,h
        mov     c,l
        pop     h
        call    PartIsAt
        pop     b
        push    b
        push    d
        mvi     c,0
        lda     OrbShown
        ora     a
        jz      IsOut
        cpi     2
        jz      PartIs
        mvi     c,UNHURT
        mov     a,b
        cpi     4
        jc      PartIs
        mvi     c,0              ; an eye
        lda     OrbLid
        cpi     ORBOPEN
        jz      PartIs
IsOut:
        mvi     c,UNTOUCHED
PartIs:
        mov     a,m
        ani     $ff-UNTOUCHED-UNHURT-HARMS
        ora     c
        mov     m,a
        ani     UNTOUCHED
        jnz     NoTarget
        push    h
        dcx     h
        dcx     h
        dcx     h
        xchg
        lhld    TargetEnd        ; as in ListTarget
        mov     m,e
        inx     h
        mov     m,d
        inx     h
        shld    TargetEnd
        lxi     h,TargetCount
        inr     m
        pop     h
NoTarget:
        lxi     d,MyLife-MyBits
        dad     d
        mvi     a,200
        sub     m
        mvi     m,200
        inx     h
        xchg
        lxi     h,OrbLost
        add     m
        mov     m,a
        xchg
        pop     d
        pop     b
        dcr     b
        jnz     PartGoes
        ret
; HL = where it is, across or down, BC = where he is, and DE = how far from there.
PartIsAt:
        ldax    d
        add     c
        mov     m,a
        inx     d
        inx     h
        ldax    d
        adc     b
        mov     m,a
        inx     d
        inx     h
        ret
PartsAt .dw     -24*32,-36*32,24*32,-36*32,0,0,0,-44*32,0,0

; One of the eight. 0: it is new, 1: it cannot be hurt yet, 2: it is open, 3: it is shut for good.
ActEye:
        lda     MyAct
        ora     a
        jnz     EyeIsThere
        lxi     h,RingCount
        mov     a,m
        inr     m
        sta     MyCount
        mvi     a,1
        sta     MyAct
        call    EyeHasLid
EyeIsThere:
        lda     MyCount
        lxi     h,EyeRing
        call    RingPlace
        lhld    OrbY
        dad     d
        shld    MyY
        lhld    OrbX
        dad     b
        shld    MyX
        lda     OrbLastAct
        cpi     ORBOVER
        jnc     EyeWaits
        lda     MyAct
        dcr     a
        jz      EyeWaitsFor
        dcr     a
        jz      EyeIsOpen
        lda     EyesDo           ; in the last fight each second one opens again
        cpi     6
        rnz
        lda     MyKind
        cpi     KIND342
        rnz
        mvi     a,KIND1366
        call    BecomeKind
        call    EyeHasLid
        mvi     a,3
        sta     MyAct
        lda     MyCount
        rrc
        rc
        jmp     EyeOpens
EyeWaitsFor:
        lda     EyesDo
        cpi     4
        rnz
EyeOpens:
        mvi     a,2
        sta     MyAct
        mvi     a,200
        sta     MyLife
        lxi     h,MyBits
        mov     a,m
        ani     $ff-UNHURT
        mov     m,a
        xra     a
        jmp     ShowPicture
EyeIsOpen:
        mvi     a,1
        sta     EyesOpenNext
        lda     MyLife
        cpi     EYESHUTS
        rnc
        mvi     a,3
        sta     MyAct
        call    EyeBursts
        lda     MyKind
        cpi     KIND1366
        jnz     EyeHasLid
        mvi     a,KIND1367
        call    BecomeKind
        xra     a
        sta     MyXM
        sta     MyYM
; It shows its lid, and all shots glance off.
EyeHasLid:
        lxi     h,MyBits
        mov     a,m
        ori     UNHURT
        mov     m,a
        mvi     a,1
        jmp     ShowPicture
EyeBursts:
        call    SmokeHere
        call    SmokeHere
        call    SmokeHere
        mvi     a,SND71
        ret
; When he is beaten they burst one after another.
EyeWaits:
        call    IsHarmless
        lda     MyCount
        rrc
        rrc
        rrc                      ; 16 ticks later each
        ani     $70
        mov     c,a
        call    TicksGo
        rc
        call    EyeBursts
        jmp     RemoveMe
; DE = how far down and BC = how far across number A of the ring at HL is.
RingPlace:
        add     a
        mov     e,a
        mvi     d,0
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        inx     h
        inx     h
        inx     h
        mov     c,m
        inx     h
        mov     b,m
        ret

; An eye that has been shot off bounces along the floor.
ActEyeFalls:
        lda     OrbLastAct
        cpi     ORBOVER
        jnc     EyeWaits
        mvi     c,5
        call    FallMe
        mov     b,a
        ani     WALL
        jz      EyeNoWall
        lda     MyXM
        cma
        inr     a
        sta     MyXM
EyeNoWall:
        mov     a,b
        ani     FLOOR
        rz
        lda     MyXM
        ora     a
        jnz     EyeBounces
        lxi     h,MyX+1          ; away from him
        lda     SelfX+1
        cmp     m
        mvi     a,13
        jc      EyeRolls
        mvi     a,-13&$ff
EyeRolls:
        sta     MyXM
EyeBounces:
        mvi     a,-102&$ff
        sta     MyYM
        mvi     a,SND26
        ret

; A plate of the ring.
ActPlate:
        lda     MyAct
        ora     a
        jnz     PlateIsThere
        lxi     h,RingCount
        mov     a,m
        inr     m
        sta     MyCount
        mvi     a,1
        sta     MyAct
        xra     a
        call    ShowPicture
PlateIsThere:
        lda     OrbLastAct
        cpi     ORBOVER
        jnc     PlateFalls
        lda     MyCount
PlateGoes:
        lxi     h,PlateRing
        call    RingPlace
        lhld    OrbX
        dad     b
        push    h
        lhld    OrbY
        dad     d
        lxi     d,16*32
        dad     d
        xchg
        pop     h
        call    GoesThere
        lda     SelfX+1          ; those far from him cannot hold him in this frame
        lxi     h,MyX+1
        sub     m
        adi     6
        cpi     13
        rnc
        lda     SelfY+1
        lxi     h,MyY+1
        sub     m
        adi     7
        cpi     15
        rnc
        jmp     ListSolid
; While they are about him the ball takes all of them along. A turn of its own costs each three times as much.
PlatesRide:
        lhld    PlateFar
        mov     a,h
        ora     l
        rz
        lda     MyAct
        cpi     ORBOVER
        rnc
        call    StoreMe
        lhld    Slot
        push    h
        lxi     h,Things
        mvi     b,MOSTTHINGS
PlateRides:
        mov     a,m
        cpi     KIND346
        jnz     NoPlate
        push    b
        push    h
        shld    Slot
        inx     h
        inx     h
        lxi     d,MyX
        mvi     b,1
        call    CopyFour         ; and MyY
        lxi     d,MyCount-MyX-4
        dad     d
        mov     a,m
        call    PlateGoes
        pop     h
        push    h
        inx     h
        inx     h
        xchg
        lxi     h,MyX
        mvi     b,1
        call    CopyFour
        pop     h
        pop     b
NoPlate:
        lxi     d,THINGSIZE
        dad     d
        dcr     b
        jnz     PlateRides
        pop     h
        shld    Slot
        jmp     LoadMe
PlateFalls:
        lxi     h,MyYM
        mov     a,m
        adi     10
        jm      PlateSo
        mov     m,a
PlateSo:
        call    Drift
        lda     MyY+1
        cpi     28*2
        rc
        jmp     RemoveMe

; What is hard: see eachsolid.inc.
SolidHolds:
        inx     h                ; is it near enough?
        inx     h
        inx     h
        lda     SelfX+1
        sub     m
        adi     8
        cpi     17
        rnc
        dcx     h
        dcx     h
        dcx     h
        mov     a,m
        cpi     KIND346
        jz      PlateHolds
        lhld    OrbYM
        mvi     b,32
        lxi     d,48*256+48
        call    HardHolds
        jc      WhoStandsThere
        lhld    OrbYM
        mvi     b,48
        lxi     d,24*256+32
        call    HardHolds
        jmp     WhoStandsThere
PlateHolds:                      ; who rises comes through from below
        lda     PlayerYM+1
        ral
        jnc     PlateIsHard
        lxi     d,THINGY
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        lxi     h,-8*32
        dad     d
        xchg
        lhld    SelfY
        call    Subtract
        rnc
PlateIsHard:
        lxi     h,0
        mvi     b,16
        lxi     d,9*256+2
        call    HardHolds
WhoStandsThere:
        rnc
        mov     a,b
        cpi     FLOOR
        rnz
        lhld    SolidAt
        shld    StandsOn
        ret
        .in     game/listsolid.inc
        .in     game/eachsolid.inc
        .in     game/hard.inc

; The view is between him and the ball, but he stays well in it.
BETWEENX .eq    72*32
BETWEENY .eq    36*32
ActBetween:
        lda     MyAct
        ora     a
        rz
        lhld    SelfX
        xchg
        lhld    OrbX
        lxi     b,BETWEENX
        call    Between
        shld    MyX
        lhld    SelfY
        xchg
        lhld    OrbY
        mov     a,h
        ral
        jnc     BetweenDown
        lxi     h,0
BetweenDown:
        lxi     b,BETWEENY
        call    Between
        shld    MyY
        ret
; HL = the middle between HL and DE, but no more than BC from DE.
Between:
        push    d
        call    Subtract
        jc      BetweenLess
        call    Halve
        call    BetweenMost
        pop     d
        dad     d
        ret
BetweenLess:
        call    Negate
        call    Halve
        call    BetweenMost
        call    Negate
        pop     d
        dad     d
        ret
BetweenMost:
        push    h
        mov     d,b
        mov     e,c
        call    Subtract
        pop     h
        rc
        mov     h,b
        mov     l,c
        ret

; Where he is about to come down. The original's is there for 40 ticks.
ActMark:
        lda     FrameCount
        ani     1
        call    ShowPicture
        lda     MyTimer
        ora     a
        mvi     a,SND103
        mvi     c,41
        call    TicksGo
        jnc     RemoveMe
        ret

; What flies in from the sides. It wavers round the height that it came at, and its first speed shows which way it goes.
ActGreenDevil:
        lda     MyAct
        ora     a
        jnz     DevilFlies
        lda     MyXM
        ral
        sbb     a
        cma
        ani     FACESRIGHT
        call    FaceRight
        lda     MyY+1
        sta     MyCount
        call    Random
        call    Quarter
        sta     MyYM
        mvi     a,GLIDES+1       ; every second frame it only goes on: see Gliding
        sta     MyAct
DevilFlies:
        lda     FrameCount
        rrc
        ani     1
        call    ShowPicture
        mvi     a,10
        call    LooksSpeed
        lxi     h,MyXM
        mov     a,m
        add     e
        mvi     c,51
        call    KeepsUnder
        mov     m,a
        lda     MyCount
        mov     b,a
        lda     MyY+1
        cmp     b
        lxi     h,MyYM
        mov     a,m
        jc      DevilSinks
        sui     80
DevilSinks:
        adi     40
        mvi     c,77
        call    KeepsUnder
        mov     m,a
        call    Drift
; Gone, if it is beyond the walls.
IsOutside:
        lda     MyX+1
        cpi     79
        rc
        jmp     RemoveMe
; A = A, a speed, but no more than C either way.
KeepsUnder:
        ora     a
        jm      KeepsUp
        cmp     c
        rc
        mov     a,c
        ret
KeepsUp:
        cma
        inr     a
        call    KeepsUnder
        cma
        inr     a
        ret

; A skull that one of the eyes has broken off. 0: it falls, until it meets the floor, 1: it falls out of the room.
SKULLLIES .eq   306*32
ActSkull:
        lda     FrameCount
        rrc
        rrc
        ani     1
        call    ShowPicture
        lda     FrameCount
        ani     7
        cz      SmokeHere
        lda     MyYM
        adi     10
        mvi     c,90
        call    KeepsUnder
        sta     MyYM
        call    Drift
        lda     MyAct
        ora     a
        jnz     SkullLeaves
        lhld    MyY              ; the floor is level
        lxi     d,SKULLLIES
        call    Subtract
        rc
        xchg
        shld    MyY
        mvi     a,1
        call    ToAct
        mvi     a,-26&$ff
        sta     MyYM
        mvi     a,4
        sta     Shake
        call    SmokeHere
        call    SmokeHere
        mvi     a,SND12
        ret
SkullLeaves:
        lda     MyY+1
        cpi     25*2
        rc
        jmp     RemoveMe

; Archers with wings. 0: new, 1: it flies in, 2: it hovers, 3: it draws, 4: it has shot, 5: it flies off. MyCount and MyEvent = where it stops, in half tiles, the second one turned over.
WINGSPEED .eq   51
ActWinged:                       ; every second frame it only goes on, see Gliding: all ticks here are twice as long, and speeds change twice as much
        lxi     h,MyAct
        mov     a,m
        ori     GLIDES
        mov     m,a
        ani     15
        lxi     h,WingedActs
        jmp     ActsBy
WingedActs .dw  WingedComes,WingedNears,WingedHovers,WingedDraws,WingedRests,WingedLeaves
WingedComes:
        lda     MyXM
        ral
        sbb     a
        cma
        ani     FACESRIGHT
        call    FaceRight
        call    Random
        ani     15
        adi     56               ; 128 pixels in: 16 half tiles from 624 on
        mov     b,a
        >WHICHWAY
        mov     a,b
        jz      WingedStops
        sui     48
WingedStops:
        sta     MyCount
        lda     MyY+1
        cma                      ; turned over, or it could be the number of an event, and what the story tells Ballos to do reached the archer
        sta     MyEvent
        call    Random
        call    HalfOf
        mvi     c,WINGSPEED
        call    KeepsUnder
        sta     MyYM
        call    ActComes
WingedNears:
        call    WingedBeats
        call    WingedGoes
        lda     MyCount
        mov     b,a
        lda     MyX+1
        sub     b
        mov     b,a
        >WHICHWAY
        mov     a,b
        jz      FromTheRight
        cma
FromTheRight:
        ral
        rnc
        call    ActComes
        call    Random           ; 146 to 290 ticks
        ani     63
        adi     110
        sta     MyTimer
        ret
WingedHovers:
        call    WingedBeats
        call    WingedGoes
        call    TicksNowGo
        inr     a
        jz      WingedAims
        call    DownTo
        cpi     3
        rnc
        call    AcrossTo
        cpi     15
        rnc
WingedAims:
        jmp     ActComes
; MyTimer goes on, but no further than 255. A = that.
TicksNowGo:
        lxi     h,MyTimer
        lda     TicksNow
        add     m
        jnc     TicksNowSo
        mvi     a,255
TicksNowSo:
        mov     m,a
        ret
WingedDraws:
        mvi     a,2
        call    ShowPicture
        call    WingedGoes
        mvi     c,16
        call    TicksGo
        rc
        call    ActComes
        mvi     a,102
        call    LooksSpeed
        mvi     d,0
        mvi     a,KIND312
        call    SendThing
        mvi     a,3
        jmp     ShowPicture
WingedRests:
        call    WingedGoes
        mvi     c,21
        call    TicksGo
        rc
        lxi     h,0
        shld    MyXM             ; and MyYM
        jmp     ActComes
WingedLeaves:
        call    WingedBeats
        mvi     a,10
        call    LooksSpeed
        lda     MyXM
        add     e
        jm      LeavesSo
        cpi     100
        jnc     LeavesNoFaster
LeavesSo:
        cpi     -100&$ff
        jnc     LeavesAt
        cpi     $80
        jnc     LeavesNoFaster
LeavesAt:
        sta     MyXM
LeavesNoFaster:
        call    Drift
        jmp     IsOutside
WingedBeats:
        lda     FrameCount
        rrc
        ani     1
        jmp     ShowPicture
; It is drawn to its place, 7 faster in each frame.
WingedGoes:
        lda     MyCount
        mov     b,a
        lda     MyX+1
        lxi     h,MyXM
        call    WingedDrawn
        lda     MyEvent
        cma
        mov     b,a
        lda     MyY+1
        lxi     h,MyYM
        call    WingedDrawn
        jmp     Drift
WingedDrawn:
        cmp     b
        mov     a,m
        jc      DrawnFurther
        sui     28
DrawnFurther:
        adi     14
        mvi     c,WINGSPEED
        call    KeepsUnder
        mov     m,a
        ret

; What rises out of his head: 0: up, for 16 ticks, then it swoops at him. If it is far above him it goes away from him instead.
ActSwooper:
        call    WingedBeats
        lda     MyAct
        ora     a
        jnz     Swoops
        call    IsHarmless
        ori     UNTOUCHED
        mov     m,a
        call    Drift
        mvi     c,17
        call    TicksGo
        rc
        lxi     h,0
        shld    MyXM             ; and MyYM
        lxi     h,MyBits
        mov     a,m
        ani     $ff-UNTOUCHED
        ori     HARMS
        mov     m,a
        jmp     ActComes
Swoops:                          ; from now on it has a turn in every second frame
        mvi     a,GLIDES+1
        sta     MyAct
        call    FaceHim
        lda     SelfY+1
        sui     3
        mov     b,a
        lda     MyY+1
        cmp     b
        lda     SelfX+1
        mov     b,a
        lda     MyX+1
        jnc     SwoopsAt
        mov     c,a
        mov     a,b
        mov     b,c
SwoopsAt:
        lxi     h,MyXM
        call    SwoopsTo
        lda     SelfY+1
        mov     b,a
        lda     MyY+1
        lxi     h,MyYM
        call    SwoopsTo
        lda     MyX+1            ; in the middle of the room there is nothing that it could meet
        sui     6
        cpi     68
        jnc     SwoopsHard
        lda     MyY+1
        sui     6
        cpi     32
        jc      Drift
SwoopsHard:
        lhld    MyXM             ; and MyYM
        push    h
        call    MoveMe
        pop     h
        mov     c,a
        ani     WALL
        mov     a,l
        cnz     TurnsBack
        sta     MyXM
        mov     a,c
        ani     FLOOR+CEILING
        mov     a,h
        cnz     TurnsBack
        sta     MyYM
        ret
TurnsBack:
        cma
        inr     a
        ret
SwoopsTo:
        cmp     b
        mov     a,m
        jc      SwoopsOn
        sui     12
SwoopsOn:
        adi     6
        mvi     c,77
        call    KeepsUnder
        mov     m,a
        ret

; He is drawn into the view before everything else: all of him covers what is there. His pictures are strips of eight lines of his left half, and the right one
; is the same the other way round. He is at every eighth line, where he goes in whole bytes.
STEPSUP  .eq     $13              ; INX D
STEPSDOWN .eq    $1b              ; DCX D
DrawOrb:
        lda     OrbShown
        ora     a
        rz
        lhld    OrbX
        lda     OrbShock
        rrc
        jnc     OrbIsStill
        lxi     d,2*64
        dad     d
OrbIsStill:
        mvi     a,60
        call    PlacePart
        lda     PartCount
        ora     a
        rz
        lhld    OrbY
        lxi     d,128*32         ; it can be below 0
        dad     d
        call    ToPixels
        mov     a,l
        adi     4-32             ; its first line is 32 above his middle, and 8 pages are too many
        rrc
        rrc
        rrc
        ani     31
        sui     8
        lxi     h,CameraY
        sub     m
        sta     OrbPage
        lxi     h,ORBWHOLE
        call    DrawStrips
        call    PeekKeys
        lda     OrbShown
        cpi     2
        lxi     h,ORBBROKEN
        jz      DrawStrips
        lda     OrbLid
        cpi     5
        rnc
        lxi     h,ORBLIDS
; The strips at HL: a page of his, the first column of it, how many there are, and what is in them, up to $ff.
DrawStrips:
        mov     a,m
        cpi     $ff
        rz
        mov     b,a
        inx     h
        mov     d,m
        inx     h
        mov     e,m
        inx     h
        push    h
        push    d
        push    b
        mvi     a,STEPSUP
        call    DrawStrip
        pop     b
        pop     d
        pop     h
        push    d
        push    b
        mov     a,e
        call    AddToHL
        pop     b
        pop     d
        push    h
        dcx     h
        mvi     a,60
        sub     d
        sub     e
        mov     d,a
        mvi     a,STEPSDOWN
        call    DrawStrip
        pop     h
        jmp     DrawStrips
; B = its page, D = its first column, E = how many, HL = where they are, and A = how the next one is come to.
DrawStrip:
        sta     StripWay
        lda     OrbPage
        add     b
        cpi     8
        rnc
        mov     b,a
        lda     PartFirst
        sub     d
        jc      StripIsIn
        cmp     e
        rnc
        mov     c,a              ; so many are left of the view
        add     d
        mov     d,a
        mov     a,e
        sub     c
        mov     e,a
        lda     StripWay
        cpi     STEPSUP
        mov     a,c
        push    d
        mov     e,a
        mvi     d,0
        jz      SkipsUp
        xra     a
        sub     e
        mov     e,a
        sbb     a
        mov     d,a
SkipsUp:
        dad     d
        pop     d
StripIsIn:
        lda     PartFirst
        mov     c,a
        lda     PartCount
        add     c
        sub     d
        rc
        rz
        cmp     e
        jnc     StripIsWhole
        mov     e,a
StripIsWhole:
        lda     PartAt
        add     d
        sub     c
        mov     c,a              ; where it begins in the view
        push    h
        push    d
        mov     a,b
        call    PageOfView
        mov     a,c
        call    AddToHL
        pop     b                ; C = how many
        pop     d
StripNext:
        ldax    d
        mov     m,a
        inx     h
StripWay inx    d
        dcr     c
        jnz     StripNext
        ret
; HL = where page A of the view begins.
PageOfView:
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
        ret
AddToHL:
        add     l
        mov     l,a
        rnc
        inr     h
        ret
        .in     game/part.inc
