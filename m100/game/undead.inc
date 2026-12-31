; Black Space: the Undead Core, and Misery and Sue whom the crystal has changed. They do as in the original, whose ticks their times are. Speeds are 32nds of a pixel a tick, unlike
; elsewhere: see MovesOn.
;
; The Core's thing, 1310, is its face, which alone can be hurt, and only while that is open. The three after it only stop shots then. DrawUndead draws it all, and the four small cores that
; circle round it, which nobody can touch.
        .in     game/acts.inc
        .in     game/crystal.inc
        .in     game/part.inc
        .in     game/bigpart.inc
MOSTSOLIDS .eq  14
THINGCOUNT .eq  14
THINGTIMER .eq  10
FALLS   .eq     20               ; faster by that in each frame
TWICE   .eq     51               ; two pixels a tick, in the units of a frame
        .in     game/listsolid.inc
        .in     game/eachsolid.inc
        .in     game/hard.inc
        .in     game/times.inc

; Its acts. 0: it is not there yet, 1: it sleeps, 2: its face opens, 3: the fight begins; then 4: it is shut, 5: open, 6: it sends spirals, 7: it is nearly beaten, 8: it is, and sinks,
; 9: it bursts, 10: and is about to go, 11: it is gone.
COREREADY .eq  3
CORESHUTS .eq   4
COREOPENS .eq   5
SPIRALLING .eq   6
CORELAST .eq    7
CORESINKS .eq   8
COREBURSTS .eq  9
COREGONE .eq    11
COREMOST .eq    8                ; 64ths of life beyond MyLife: with that it has 700
NEARLYLOST .eq  200              ; of life: then it opens for good
FACEASIDE .eq   28*32            ; the face is so far to the left of the middle
FACELOWER .eq   4*32             ; and so far below it
COREFAST .eq    32               ; a quarter of a pixel a tick
MOSTLEFT .eq    192*32
MOSTRIGHT .eq   576*32

ActUndead:
        call    PeekKeys
        lhld    Slot
        shld    Monster
        xra     a
        sta     MyPicture
        lxi     h,CoreMore
        call    HasMore
        lda     MyAct
        lxi     h,CoreIs
        inr     a
        cmp     m
        cnz     CoreBegins
        lda     MyAct
        cpi     CORESHUTS
        jc      CoreIsPlaced
        cpi     COREGONE
        jz      CoreIsPlaced
        lda     TicksNow
        ora     a
        rz
        mov     b,a
CoreTicks:
        push    b
        call    CoreTick
        pop     b
        dcr     b
        jnz     CoreTicks
CoreIsPlaced:
        lhld    MidX
        lxi     d,-FACEASIDE
        dad     d
        shld    MyX
        lhld    MidY
        lxi     d,FACELOWER
        dad     d
        shld    MyY
        lhld    Slot             ; and what stops shots goes with it
        lxi     d,THINGSIZE+THINGX
        dad     d
        lxi     b,WallPlaces
NextWall:
        push    h
        ldax    b
        inx     b
        lhld    MyX
        xchg
        call    PixelsFrom
        xchg
        pop     h
        mov     m,e
        inx     h
        mov     m,d
        inx     h
        push    h
        ldax    b
        inx     b
        lhld    MyY
        xchg
        call    PixelsFrom
        xchg
        pop     h
        mov     m,e
        inx     h
        mov     m,d
        lxi     d,THINGSIZE-3
        dad     d
        mov     a,c
        cpi     #WallsEnd
        jnz     NextWall
        ret
WallPlaces .db  28,-36&$ff,52,-4&$ff,32,28
WallsEnd:
; HL = the place DE and A pixels.
PixelsFrom:
        mov     l,a
        ral
        sbb     a
        mov     h,a
        dad     h
        dad     h
        dad     h
        dad     h
        dad     h
        dad     d
        ret
ActWall:
        xra     a
        sta     MyPicture
        ret

; What is beyond MyLife, 64 at a time, comes as soon as there is room. HL = where that is. Carry if there is nothing left there and MyLife is under 100.
HasMore:
        lda     MyLife
        ora     a
        jm      KnowsMore
        mov     b,a
        mov     a,m
        ora     a
        mov     a,b
        jz      KnowsMore
        dcr     m
        adi     64
        sta     MyLife
KnowsMore:
        mov     b,a
        mov     a,m
        ora     a
        rnz
        mov     a,b
        cpi     100
        ret
; HL = all that Me has, with A 64ths beyond MyLife.
AllLife:
        mov     h,a
        mvi     l,0
        call    Halve
        call    Halve
        xchg
        lhld    MyLife
        mvi     h,0
        dad     d
        ret
CoreLife:
        lda     CoreMore
        jmp     AllLife
; Carry if it has lost more than A since it opened.
CoreLost:
        mov     c,a
        call    CoreLife
        xchg
        lhld    CoreHad
; Carry if HL is more than DE by more than C.
LostThat:
        call    Subtract
        mov     e,c
        mvi     d,0
        xchg
        call    Subtract
        mov     a,h
        ral
        ret

; Act A-1 begins.
CoreBegins:
        mov     m,a
        dcr     a
        jz      CoreIsNew
        cpi     COREREADY
        jz      CoreIsReady
        lxi     h,0
        shld    CoreWait
        push    psw
        xra     a
        sta     CoreBeat
        pop     psw
        lxi     h,CoreStarts
        jmp     DoesAct
CoreStarts .dw  DoNothing,CoreSleeps,CoreQuakes,DoNothing,CoreIsShut,CoreIsOpen,CoreSends,CoreIsLast,CoreIsBeaten,DoNothing,DoNothing,CoreIsGone
; It begins anew, and so do the two.
CoreIsNew:
        lxi     h,CoreRows
        lxi     b,SueTurn-CoreRows+1
        call    ClearBytes
        lxi     h,592*32
        shld    MidX
        lxi     h,120*32
        shld    MidY
        mvi     a,COREMOST
        sta     CoreMore
        lxi     h,0
        shld    HerX             ; nobody for the crystal to follow
        shld    MyXM
        xra     a
        sta     MyCount
NoneCanBeHit:
        mvi     a,UNTOUCHED
; What shots do with its four parts.
PartsCan:
        mov     c,a
        lxi     h,MyBits
        call    PartCan
        lhld    Slot
        lxi     d,THINGSIZE+THINGBITS
        dad     d
        lxi     d,THINGSIZE
        mvi     b,3
NextPartCan:
        call    PartCan
        dad     d
        dcr     b
        jnz     NextPartCan
        ret
PartCan:
        mov     a,m
        ani     $ff-UNTOUCHED
        ora     c
        mov     m,a
        ret
CoreSleeps:
        mvi     a,1
        sta     CoreRows
        ret
CoreIsReady:
        xra     a
        sta     CoreDir
        mvi     a,COREOPENS
CoreNow:
        sta     MyAct
        lxi     h,CoreIs
        inr     a
        jmp     CoreBegins
CoreIsShut:
        call    NoneCanBeHit
CoreQuakes:
        call    ShakeHouse
        call    FaceSmokes
FaceSmokes:
        jmp     SmokeHere
CoreSends:
        xra     a
        sta     CoreRound
        call    CoreIsOpen
        mvi     a,31             ; frames
        sta     Shake
        ret
CoreIsLast:
        lxi     h,100
        shld    FaceWait
        mvi     a,SND25
        lxi     h,-16*32
        lxi     d,0
        call    FaceSpins
        lxi     h,0
        lxi     d,-16*32
        call    FaceSpins
        lxi     h,0
        lxi     d,16*32
        call    FaceSpins
CoreIsOpen:
        xra     a
        call    PartsCan
        call    CoreLife
        shld    CoreHad
        jmp     CoreQuakes
; Spirals from HL to the right of the face's middle, and DE below it.
FaceSpins:
        push    d
        xchg
        lhld    MidX
        dad     d
        lxi     d,-36*32
        dad     d
        pop     d
        push    h
        lhld    MidY
        dad     d
        lxi     d,FACELOWER
        dad     d
        xchg
        pop     h
        lxi     b,KIND285*256
; A thing of kind B comes at the place HL across and DE down, with C for its MyYM. Without a free slot there is none.
SendAt:
        push    b
        push    d
        push    h
        call    StoreMe
        pop     h
        shld    MyX
        pop     h
        shld    MyY
        pop     b
        mov     d,c
        mvi     e,0
        jmp     SendStored
CoreIsBeaten:
        call    NoneCanBeHit
        mvi     a,KIND282
        call    RemoveAll
        mvi     a,7
        sta     Shake
        call    CoreSmokes
        call    CoreSmokes
CoreSmokes:
        call    StoreMe
        lxi     h,MyX
        call    FarFromIt
        lxi     h,MyY
        call    FarFromIt
        lxi     d,0
        mvi     b,KIND4
        jmp     SendStored
; The place at HL up to 64 pixels off.
FarFromIt:
        push    h
        call    Random
        mov     l,a
        ral
        sbb     a
        mov     h,a
        dad     h
        dad     h
        dad     h
        dad     h
        jmp     GoesOnBy
CoreIsGone:
        xra     a
        sta     CoreRows
        mvi     a,KIND301
        .in     game/removeall.inc
; A tick of the fight. The turn of the four small ones is of 128 to a quarter.
CoreTick:
        lhld    CoreWait
        inx     h
        shld    CoreWait
        lxi     h,CoreBeat
        inr     m
        lda     MyAct
        lxi     h,SmallTurn
        cpi     CORESINKS
        jnc     TurnsBy1
        cpi     COREOPENS
        jz      TurnsAsWas
        cpi     CORELAST
        jnz     TurnsBy2
        inr     m
        inr     m
TurnsBy2:
        inr     m
TurnsBy1:
        inr     m
TurnsNow:
        lda     MyAct
        sui     CORESHUTS
        lxi     h,CoreDoes
        call    DoesAct
        lda     MyAct
        cpi     CORESINKS
        rnc
        call    CoreDrifts
        jmp     SmallsCome
; Open the four go round as fast as in the act before.
TurnsAsWas:
        lda     CoreRound
        ora     a
        jnz     TurnsBy2
        jmp     TurnsBy1
CoreDoes .dw    CoreWaits,CoreThrows,CoreSpins,CoreNears,CoreFalls,CoreBreaks,CoreFades,DoNothing

CoreWaits:
        lda     CoreDir
        lxi     h,Beaten
        ora     m
        jnz     MayOpen
        call    IsNearlyLost
        rnc
MayOpen:
        lhld    CoreWait
        lxi     d,-201
        dad     d
        rnc
        mvi     a,SND115
        lxi     h,CoreRound
        inr     m
        call    IsNearlyLost
        mvi     a,CORELAST
        jc      CoreNow
        lda     CoreRound
        cpi     3
        mvi     a,SPIRALLING
        jnc     CoreNow
        mvi     a,COREOPENS
        jmp     CoreNow
; Carry if it has less than 200 left.
IsNearlyLost:
        call    CoreLife
        lxi     d,NEARLYLOST
        call    Subtract
        ral
        ret

CoreThrows:
        lhld    CoreWait
        lxi     d,-300
        dad     d
        cnc     ThrowsRocks
        mvi     a,50
; Shut again once it has lost more than A, or after 400 ticks.
ShutsAfter:
        call    CoreLost
        mvi     a,CORESHUTS
        jc      CoreNow
        lhld    CoreWait
        lxi     d,-401
        dad     d
        jc      CoreNow
        ret
; Every 120 ticks one goes up, and one down.
ThrowsRocks:
        lxi     h,CoreBeat
        mov     a,m
        cpi     120
        jnz     RockTime
        mvi     m,0
RockTime:
        dcr     a
        lxi     b,KIND288*256+$ff
        lxi     d,-16*32
        jz      ThrowsRock
        cpi     60
        rnz
        lxi     b,KIND288*256+1
        lxi     d,16*32
ThrowsRock:
        lhld    MidY
        dad     d
        push    h
        lhld    MidX
        lxi     d,-32*32
        dad     d
        pop     d
        jmp     SendAt

; Every 40 ticks a pair out of one of the four.
CoreSpins:
        lxi     h,CoreBeat
        mov     a,m
        cpi     40
        jnz     SpinTime
        mvi     m,0
SpinTime:
        dcr     a
        jnz     SpinsOn
        mvi     a,SND25
        call    Random
        ani     3
        call    SmallPlace
        push    d
        lxi     d,-16*32
        dad     d
        pop     d
        lxi     b,KIND285*256
        call    SendAt
SpinsOn:
        call    IsNearlyLost
        mvi     a,CORESHUTS
        jc      CoreNow
        mvi     a,150
        jmp     ShutsAfter

; HL and DE = where the Ath of the small ones is: 48 pixels across from 8 to the left of the middle, and 80 down.
SmallPlace:
        rrc
        rrc
        mov     c,a
        lda     SmallTurn
        rrc
        ani     $7f
        add     c
        push    psw
        call    SineOf
        dad     h
        dad     h
        mov     d,h              ; 20 times that
        mov     e,l
        dad     h
        dad     h
        dad     d
        xchg
        lhld    MidY
        dad     d
        pop     psw
        push    h
        adi     64
        call    SineOf
        dad     h
        dad     h
        mov     d,h              ; and 12
        mov     e,l
        dad     h
        dad     d
        xchg
        lhld    MidX
        dad     d
        lxi     d,-8*32
        dad     d
        pop     d
        ret

; Rocks, and out of its face three great balls every 300 ticks, with a sign before.
CoreNears:
        call    ThrowsRocks
        lhld    FaceWait
        inx     h
        mov     a,h
        ora     a
        mov     a,l
        jz      FaceEarly
        cpi     45
        jc      FaceLate
        lxi     h,0
FaceEarly:
        shld    FaceWait
        cpi     200
        rnz
        mvi     a,SND116
        ret
FaceLate:
        shld    FaceWait
        ani     15
        cpi     1
        mvi     a,SND26
        rz
        mov     a,l
        ani     15
        cpi     7
        rnz
        mvi     a,SND101
        lhld    MidY
        lxi     d,FACELOWER
        dad     d
        push    h
        lhld    MidX
        lxi     d,-36*32
        dad     d
        pop     d
        lxi     b,KIND293*256
        jmp     SendAt

CoreFalls:
        lhld    MidX
        lxi     d,4
        dad     d
        shld    MidX
        lhld    MidY
        lxi     d,8
        dad     d
        shld    MidY
        lda     CoreWait
        ani     7
        cz      CoreSmokes
        lda     CoreWait
        cpi     201
        rc
        mvi     a,COREBURSTS
        jmp     CoreNow
CoreBreaks:
        mvi     a,2
        sta     Shake
        lda     CoreWait
        ani     7
        jnz     BreaksOn
        call    CoreSmokes
        mvi     a,SND44
BreaksOn:
        lda     CoreWait
        cpi     101
        rc
        mvi     a,COREBURSTS+1
        jmp     CoreNow
CoreFades:
        mvi     a,2
        sta     Shake
        lda     CoreWait
        cpi     51
        rc
        mvi     a,COREGONE
        jmp     CoreNow

; To the left until it is 192 pixels from there, and to the right until 576. MyXM is that speed, 128ths of a pixel, and MyCount what is less than a 32nd.
CoreDrifts:
        lda     MidX+1
        lxi     h,CoreDir
        cpi     MOSTLEFT/256
        jnc     NotMostLeft
        mvi     m,1
NotMostLeft:
        cpi     MOSTRIGHT/256
        jc      NotMostRight
        mvi     m,0
NotMostRight:
        mov     a,m
        add     a
        dcr     a
        mov     c,a
        mvi     b,COREFAST
        lda     MyXM
        call    Quicken
        sta     MyXM
        lxi     h,MyCount
        add     m
        mov     c,a
        ani     3
        mov     m,a
        mov     a,c
        call    Quarter
        mov     e,a
        ral
        sbb     a
        mov     d,a
        lhld    MidX
        dad     d
        shld    MidX
        ret
; Every 150 ticks a small core flies through the lower half of the room, in rows 9 to 13, and between two of them one through the upper, in rows 0 to 3.
SmallsCome:
        lxi     h,SmallWait
        inr     m
        mov     a,m
        cpi     75
        jz      ComesHigh
        cpi     150
        rnz
        mvi     m,0
ComesLow:
        call    Random
        ani     7
        cpi     5
        jnc     ComesLow
        adi     9
        jmp     ComesInRow
ComesHigh:
        call    Random
        ani     3
ComesInRow:
        add     a
        mov     d,a
        mvi     e,0
        lxi     h,640*32+2
        lxi     b,KIND282*256
        jmp     SendAt

; A small core. 0: it comes, 1: it flies through, 2: it has pressed him against something, and is hard no more. One with an event only stands there. HoldsHim moves them all. MyCount is the height
; about which it swings, in half tiles, and MyTimer how long its eyes are open yet, in frames.
ActSmallCore:
        xra     a
        sta     MyPicture
        lda     MyEvent
        ora     a
        jnz     ListSolid
        lxi     h,MyAct
        mov     a,m
        ora     a
        jnz     SmallFlies
        inr     m
        lda     MyY+1
        sta     MyCount
        call    Random
        ani     1
        mvi     a,16
        jz      SwingsFirst
        mvi     a,-16&$ff
SwingsFirst:
        sta     MyYM
SmallFlies:
        lxi     h,MyTimer
        mov     a,m
        ora     a
        jz      EyesShut
        dcr     m
EyesShut:
        lda     MyX+1
        ora     a
        jp      SmallThere
        cpi     -8&$ff
        jc      RemoveMe
SmallThere:
        lxi     h,MyX+1
        lda     SelfX+1
        sub     m
        adi     6
        cpi     12
        jnc     SmallIsFar
        lda     MyAct
        dcr     a
        cz      IsSqueezed
        jmp     ListSolid
; Three tiles or more from him none needs to go with his ticks.
SmallIsFar:
        lda     MyCount
        mov     b,a
        lda     MyY+1
        sub     b
        mvi     c,-3&$ff
        jp      SwingsHere
        mvi     c,3
SwingsHere:
        mvi     b,16
        lda     MyYM
        call    Quicken
        mov     h,a
        mvi     l,-32&$ff
        shld    MyXM             ; and MyYM
        jmp     DriftsOn
; Is he between it and what is hard behind him?
IsSqueezed:
        mvi     b,32
        lxi     d,32*256+32
        call    HeIsNear
        rnc
        lhld    SelfX
        xchg
        lhld    MyX
        xchg
        call    PixelsApart
        mov     b,a
        lhld    MyY
        xchg
        lhld    SelfY
        call    PixelsApart
        mov     c,a
        lda     Touching
        mov     d,a
        mov     a,c              ; is he as high as it is?
        adi     22
        cpi     45
        jnc     NotSideways
        mov     a,b
        adi     26               ; to the left of it
        cpi     7
        mvi     e,WALLLEFT
        jc      IsPressed
        sui     46               ; or to the right
        cpi     7
        mvi     e,WALLRIGHT
        jc      IsPressed
NotSideways:
        mov     a,b
        adi     27
        cpi     55
        rnc
        mov     a,c
        adi     22               ; above
        cpi     7
        mvi     e,CEILING
        jc      IsPressed
        sui     34               ; or below
        cpi     15
        mvi     e,FLOOR
        rnc
IsPressed:
        mov     a,d
        ana     e
        rz
        mvi     a,2
        sta     MyAct
        ret
; A = HL - DE in pixels, if that is no more than 32.
PixelsApart:
        call    Subtract
        dad     h
        dad     h
        dad     h
        mov     a,h
        ret

; SolidAt goes on by a tick, HL points to it: a pixel to the left, and up and down.
SolidGoes:
        mov     a,m
        cpi     KIND282
        rnz
        lxi     d,THINGACT
        dad     d
        mov     a,m
        ora     a
        rz
        lxi     d,THINGCOUNT-THINGACT
        dad     d
        mov     b,m              ; the height
        lhld    SolidAt
        lxi     d,THINGY+1
        dad     d
        mov     a,m
        sub     b
        mvi     c,-1&$ff
        jp      SwingsUp
        mvi     c,1
SwingsUp:
        lhld    SolidAt
        lxi     d,THINGYM
        dad     d
        mvi     b,16
        mov     a,m
        call    Quicken
        mov     m,a
        mov     e,a
        ral
        sbb     a
        mov     d,a
        push    d
        lhld    SolidAt
        lxi     d,THINGY
        dad     d
        pop     d
        mov     a,m
        add     e
        mov     m,a
        inx     h
        mov     a,m
        adc     d
        mov     m,a
        lxi     d,THINGX-THINGY-1
        dad     d
        mov     a,m
        sui     32
        mov     m,a
        rnc
        inx     h
        dcr     m
        ret
; It holds him. If he stands on it it takes him along, goes to row 9, and opens its eyes.
RIDESAT .eq     2*9
SolidHolds:
        mov     a,m
        cpi     KIND282
        rnz
        lxi     d,THINGACT
        dad     d
        mov     a,m
        push    psw
        cpi     2
        jz      IsNotHard
        lxi     d,THINGYM-THINGACT
        dad     d
        ora     a
        mov     a,m
        jnz     HasItsSpeed
        xra     a
HasItsSpeed:
        mov     l,a
        ral
        sbb     a
        mov     h,a
        dad     h
        dad     h
        dad     h
        dad     h
        mvi     b,19
        lxi     d,15*256+15
        call    HardHolds
        jnc     IsNotHard
        mov     a,b
        cpi     FLOOR
        jnz     IsNotHard
        pop     psw
        ora     a
        rz
        lhld    SelfX
        lxi     d,-32
        dad     d
        shld    SelfX
        call    InTiles
        sta     TileX
        shld    OffsetX
        lhld    SolidAt
        lxi     d,THINGTIMER
        dad     d
        mvi     m,2
        lxi     d,THINGCOUNT-THINGTIMER
        dad     d
        mvi     m,RIDESAT
        ret
IsNotHard:
        pop     psw
        ret

; Two balls that circle about a middle, which runs ever faster to the left. MyXM is for how many ticks it has.
ActSpirals:
        lda     TicksNow
        ora     a
        rz
        mov     c,a
SpiralsRun:
        lxi     h,MyXM
        inr     m
        mov     a,m
        rrc
        rrc
        ani     $3f
        mov     b,a
        rrc
        rrc
        ani     $0f
        add     b
        add     m                ; 21 sixteenths of that
        mov     e,a
        lhld    MyX
        mov     a,l
        sub     e
        mov     l,a
        jnc     SpiralsHere
        dcr     h
SpiralsHere:
        shld    MyX
        lxi     h,MyCount        ; 24 of 256 a tick
        mov     a,m
        adi     24
        mov     m,a
        dcr     c
        jnz     SpiralsRun
        rlc
        rlc
        rlc
        ani     3
        call    ShowPicture
        lda     MyX+1
        ora     a
        jm      RemoveMe
        mvi     b,8
        lxi     d,10*256+10
        call    HeIsNear
        mvi     a,4
        jc      HarmHim
        ret

; A great ball, 8 pixels a tick.
ActGreatBall:
        call    Flickers
        lda     TicksNow
        mov     b,a
        lxi     h,MyX+1
        mov     a,m
        sub     b
        mov     m,a
        rp
        cpi     -4&$ff
        rnc
        jmp     RemoveMe

; A rock. 0: it comes, with MyYM for up or down, 1: it goes there, 2: along the ceiling or the floor.
ActRock:
        lda     MyAct
        cpi     1
        jz      RockFlies
        jnc     RockRuns
        inr     a
        sta     MyAct
        mvi     a,-32&$ff
        sta     MyXM
RockFlies:
        xra     a
        call    ShowPicture
        lda     MyYM
        ral
        mvi     a,2
        jnc     RockDown
        mvi     a,-2&$ff
RockDown:
        call    TimesTicks
        mvi     b,96
        lda     MyYM
        call    Quicken
        sta     MyYM
        call    MovesOn
        ani     CEILING+FLOOR
        rz
        lxi     h,2
        shld    MyAct
        xra     a
        sta     MyYM
        call    FaceHim
        mvi     a,64
        call    GoAhead
RockRuns:
        lda     FrameCount
        ani     1
        inr     a
        call    ShowPicture
        call    DriftsOn
        lda     MyX+1
        cpi     2
        jc      RemoveMe
        cpi     39*2
        rc
        jmp     RemoveMe

; A hopper. 0: it comes, 1: it is in the air, 2: on the floor, 3: it falls through that.
ActHopper:
        lda     MyAct
        ora     a
        jz      ThingComes
        cpi     2
        jz      HopperSits
        push    psw
        mvi     c,4
        call    FallsBy
        mvi     a,1
        call    ShowPicture
        pop     psw
        cpi     3
        jz      HopperSinks
        call    MovesOn
        ani     FLOOR
        rz
        mvi     l,2
        call    NowAct
        xra     a
        sta     MyXM
        jmp     FaceHim
HopperSits:
        xra     a
        call    ShowPicture
        mvi     c,11
        call    TicksGo
        rc
        lxi     h,MyCount
        inr     m
        mov     a,m
        cpi     5
        mvi     l,1
        jc      HopsAgain
        mvi     l,3
HopsAgain:
        call    NowAct
        mvi     a,-96&$ff
        sta     MyYM
        mvi     a,32
        jmp     GoAhead
HopperSinks:
        call    DriftsOn
        lda     MyY+1
        cpi     32
        rc
        jmp     RemoveMe
; For 16 ticks it cannot be hit, nor does it any harm.
ThingComes:
        call    IsNoTarget
        call    FaceHim
        xra     a
        call    BlinksSo
        mvi     c,17
        call    TicksGo
        rc
        call    CanBeShot
        lhld    MyY
        mov     a,h
        sta     MyCount
        mov     h,l
        mvi     l,1
        shld    MyAct            ; and MyTimer
        lda     MyKind
        cpi     KIND290
        mvi     a,64
        jz      ComesFlying
        xra     a
        sta     MyCount
        sta     MyTimer
ComesFlying:
        sta     MyYM
        ret
; Faster down by C a tick, but no more than 3 pixels.
FallsBy:
        mov     a,c
        call    TimesTicks
        mvi     b,96
        lda     MyYM
        call    Quicken
        sta     MyYM
        ret

; A flier swings about the height where it came, MyCount and MyTimer, ever faster to the side where he was.
ActFlier:
        lda     MyAct
        ora     a
        jz      ThingComes
        lda     FrameCount
        rrc
        ani     1
        call    ShowPicture
        lda     MyTimer
        mov     e,a
        lda     MyCount
        mov     d,a
        lhld    MyY
        call    Subtract
        ral
        mvi     c,4
        jc      SwingsLower
        mvi     c,-4&$ff
SwingsLower:
        call    FallsBy
        >WHICHWAY
        mvi     a,1
        jnz     FliesOnward
        mvi     a,-1&$ff
FliesOnward:
        call    TimesTicks
        mvi     b,120
        lda     MyXM
        call    Quicken
        sta     MyXM
        call    DriftsOn
        lda     MyX+1
        cpi     40*2
        jnc     RemoveMe
        lda     MyY+1
        cpi     16*2
        rc
        jmp     RemoveMe

; A fish. MyCount is where it goes, of 256 all around from the right by the floor, and it turns to him by one a tick. MyTimer is its age: the original's never die by themselves.
ActFish:
        lxi     h,MyAct
        mov     a,m
        ora     a
        jnz     FishSwims
        mvi     m,GLIDES+1       ; in every second frame it only goes on
        lda     MyYM
        sta     MyCount
FishSwims:
        lxi     h,MyTimer
        inr     m
        jm      FishDies
        lda     MyCount          ; half of 128 times the sine is two pixels
        call    FishSpeed
        sta     MyYM
        lda     MyCount
        adi     64
        call    FishSpeed
        sta     MyXM
        call    Drift
        call    AimAtHim         ; E across and D down
        lda     MyYM
        mov     c,a
        mov     a,e
        push    d
        call    Times
        xthl
        lda     MyXM
        mov     c,a
        mov     a,h
        call    Times
        pop     d
        call    Subtract         ; to the right of the way it goes, or to the left
        ral
        lda     TicksNow
        jnc     TurnsThatWay
        cma
        inr     a
TurnsThatWay:
        add     a                ; for two frames
        lxi     h,MyCount
        add     m
        mov     m,a
        adi     16
        rlc
        rlc
        rlc
        ani     7
        mov     e,a
        mvi     d,0
        lxi     h,FishPictures
        dad     d
        mov     a,m
        call    ShowPicture
        lda     MyXM
        cma
        ani     $80
        jmp     FaceRight
FishPictures .db 2,3,4,3,2,1,0,1
FishDies:
        call    SmokeHere
        jmp     RemoveMe
FishSpeed:
        call    SineOf
        call    Halve
        mov     a,l
        jmp     ForTheTicks

; On by MyXM and MyYM, 32nds of a pixel a tick, for all the ticks of this frame; who was hit goes only half as fast to a side. MovesOn stops at what is hard, and A = what that is.
MovesOn:
        lxi     d,MoveMe
        jmp     GoesThatWay
DriftsOn:
        lxi     d,Drift
GoesThatWay:
        lhld    MyXM
        push    h
        lxi     b,HasGone
        push    b
        push    d
        lda     MyShock
        ora     a
        mov     a,l
        cnz     HalfOf
        call    ForTheTicks
        sta     MyXM
        mov     a,h
        call    ForTheTicks
        sta     MyYM
        ret                      ; there
HasGone:
        pop     h
        shld    MyXM
        ret
; A quarter of A for each tick.
ForTheTicks:
        mov     b,a
        lda     TicksNow
        cpi     4
        mov     a,b
        rz
        call    Quarter
        cma
        inr     a
        add     b
        ret
; C = A for each tick.
TimesTicks:
        mov     b,a
        lda     TicksNow
        mov     c,a
        ora     a
        rz
        xra     a
OncePerTick:
        add     b
        dcr     c
        jnz     OncePerTick
        mov     c,a
        ret

; Misery and Sue changed. 0: she appears, 5: she is there, 6: her fight begins, 1: she rests, 8: she is beaten and falls, 9: she lies there, 15: she is struck, as the Core is beaten.
; Misery, 2: she flies after him, 3: she calls something that MyCount says, 4: she gathers herself. Sue, 2: she crouches, 3: she flies past him, 4: at him, 7: she was hit then, 10: and
; thrown back, 11: and has landed.
MISERYMOST .eq  8                ; 64ths of life beyond MyLife. Of her 1000 she loses 600
SUEMOST .eq     7                ; and Sue 500
FALLENAT .eq    204*32           ; the height at which they lie
ISBEATEN .eq    8
ISCHANGED .eq   5
ActChanged:
        lxi     h,MiseryMore
        call    MayBeBeaten
        lxi     h,ChangedActs
        jmp     DoesAct
ChangedActs .dw MiseryChanges,MiseryRests,MiseryFlies,MiseryCalls,MiseryGathers,DoNothing,FightsNow,DoNothing,SheFalls,DoNothing
ActWild:
        lxi     h,SueMore
        call    MayBeBeaten
        lxi     h,WildActs
        jmp     DoesAct
WildActs .dw    SueChanges,SueRests,SueCrouches,SueFlees,SueStrikes,DoNothing,FightsNow,SueIsHit,SheFalls,DoNothing,SueIsThrown,SueHasLanded
; HL = what she has beyond MyLife. A = her act then, or she stands still, for the caller, too.
MayBeBeaten:
        call    HasMore
        sbb     a
        mov     b,a
        lda     CoreIs
        cpi     COREGONE+1
        jz      BothBeaten
        lda     MyAct
        cpi     15
        jz      IsStruck
        inr     b
        jz      IsBeatenNow
        ret
BothBeaten:
        lda     MyAct
IsBeatenNow:
        cpi     ISBEATEN
        rz
        cpi     ISBEATEN+1
        rz
        mvi     l,ISBEATEN
        call    NowAct
        call    IsNoTarget
        mvi     a,16             ; 50 ticks
        sta     MyShock
        mvi     a,-32&$ff
        sta     MyYM
        lxi     h,Beaten
        inr     m
        jmp     SheIsStruck
IsStruck:
        pop     h
        lxi     h,0
        shld    MyXM
        call    IsNoTarget
SheIsStruck:
        mvi     a,5
        call    ShowPicture
        lda     MyAct
        ret
SheFalls:
        mvi     c,2
        call    FallsBy
        call    DriftsOn
        lhld    MyY
        lxi     d,-FALLENAT
        dad     d
        rnc
        lxi     h,FALLENAT
        shld    MyY
        mvi     a,6
        call    ShowPicture
        mvi     l,ISBEATEN+1
        jmp     NowAct
FightsNow:
        call    CanBeShot
        lxi     h,MyBits
        mov     a,m
        ani     $ff-HARMS
        mov     m,a
        mvi     l,1
        jmp     NowAct
; She rests: 7/8 as fast in each tick.
SheRests:
        lda     FrameCount
        rrc
        rrc
        rrc
        ani     1
        call    ShowPicture
        call    FaceHim
SlowsDown:
        lxi     h,MyXM
        call    SlowsThat
        inx     h
        call    SlowsThat
        jmp     MovesOn
SlowsThat:
        mov     a,m              ; as far as with an eighth less every tick, and then she stands
        call    Quarter
        mov     b,a
        mov     a,m
        sub     b
        jz      IsSlower
        jm      IsSlower
        dcr     a
IsSlower:
        mov     m,a
        ret
; Appears A pixels higher, with picture C, and B 64ths of life more, at HL.
SheAppears:
        push    psw
        lda     MyCount
        ora     a
        jnz     StillAppears
        inr     a
        sta     MyCount
        mov     m,b
        pop     psw
        push    b
        mov     e,a
        lhld    MyY
        mov     a,h
        sub     e
        mov     h,a
        shld    MyY
        call    IsNoTarget
        mvi     a,SND29
        pop     b
        push    psw
StillAppears:
        pop     psw
        mov     a,c
        jmp     BlinksSo

MiseryChanges:
        lxi     b,MISERYMOST*256
        lxi     h,MiseryMore
        mvi     a,1
        jmp     SheAppears
MiseryRests:
        xra     a
        sta     SueHurt
        call    SheRests
        mvi     c,101
        call    TicksGo
        rc
MiserySetsOut:
        mvi     l,2
        call    NowAct
        lda     MiseryMore
        call    AllLife
        shld    MiseryHad
MiseryFlies:
        lda     FrameCount
        ani     1
        adi     2
        call    ShowPicture
        call    FaceHim
        lhld    MidX
        xchg
        lxi     h,MyX
        mvi     a,2
        call    GoesTo
        lhld    SelfY
        xchg
        lxi     h,MyY
        mvi     a,1
        call    GoesTo
        call    MovesOn
        ani     FLOOR
        jz      SheIsUp
        mvi     a,-32&$ff
        sta     MyYM
SheIsUp:
        lxi     h,MyTimer
        lda     TicksNow
        add     m
        jnc     FliesShorter
        mvi     a,255
FliesShorter:
        mov     m,a
        cpi     151
        rc
        cpi     251
        jc      NoFishYet
        lda     Beaten           ; then she is alone, and calls fish
        ora     a
        mvi     a,KIND301
        jnz     BeginsCall
NoFishYet:
        lxi     h,SueHurt
        mov     a,m
        ora     a
        jnz     CallsThem
        push    h
        lda     MiseryMore
        call    AllLife
        xchg
        lhld    MiseryHad
        mvi     c,20
        call    LostThat
        pop     h
        rnc
CallsThem:
        mvi     m,0
        lda     SelfY+1
        cpi     20
        mvi     a,KIND290
        jc      BeginsCall
        mvi     a,KIND289
BeginsCall:
        sta     MyCount
        lxi     h,0
        shld    MyXM
        mvi     l,3
        call    NowAct
        call    CallsEvery
        dcr     c
        mov     a,c
        sta     MyTimer
        call    FaceHim
        mvi     a,SND103
MiseryCalls:
        lda     FrameCount
        ani     1
        adi     4
        call    ShowPicture
        call    CallsEvery
        push    b
        call    ComesToMore
        cc      SheCalls
        pop     b
        mov     a,c
        adi     50
        mov     c,a
        call    TicksGo
        rc
        mvi     l,4
ActsToHim:
        call    NowAct
        jmp     FaceHim
; C = after how many ticks each time.
CallsEvery:
        mvi     c,6
        lda     MyCount
        cpi     KIND301
        rnz
        mvi     a,FLAGITEM23
        call    TestFlag
        mvi     c,10
        rnz
        mvi     c,24
        ret
MiseryGathers:
        xra     a
        call    ShowPicture
        mvi     c,51
        call    TicksGo
        rc
        mvi     a,-32&$ff
        sta     MyYM
        call    GoAhead          ; back from him
        jmp     MiserySetsOut

; One comes up to 64 pixels beside her, or up to 32 if it flies, and 32 above or below, or 64. No nearer to the ends than two tiles.
SheCalls:
        lda     MyCount
        cpi     KIND301
        jz      SheCallsFish
        push    psw
        cpi     KIND289
        lxi     h,MyX
        call    BesideHer
        mov     a,h
        cpi     4
        jnc     NotNearLeft
        lxi     h,4*256
NotNearLeft:
        cpi     38*2
        jc      NotNearRight
        lxi     h,38*512
NotNearRight:
        pop     psw
        push    psw
        push    h
        cpi     KIND290
        lxi     h,MyY
        call    BesideHer
        mov     a,h
        sui     4
        jp      NotNearTop       ; above the room it is less than 0
        lxi     h,4*256
        xra     a
NotNearTop:
        cpi     14*2-4
        jc      NotNearFloor
        lxi     h,14*512
NotNearFloor:
        xchg
        pop     h
        pop     b
        mvi     c,0
        jmp     SendAt
; HL = the place at HL up to 64 pixels off if Z, else up to 32.
BesideHer:
        push    psw
        push    h
        call    Random
        mov     l,a
        ral
        sbb     a
        mov     h,a
        dad     h
        dad     h
        dad     h
        xchg
        pop     h
        pop     psw
        jnz     IsNearHer
        xchg
        dad     h
        xchg
IsNearHer:
        jmp     PlusDE           ; in hard.inc
; Fish go off behind her: which way depends on the time. No more than five are about, for each takes time.
MOSTFISH .eq    5
SheCallsFish:
        lxi     h,Things
        lxi     d,THINGSIZE
        lxi     b,MOSTTHINGS*256+MOSTFISH
CountsFish:
        mov     a,m
        cpi     KIND301
        jnz     IsNoFish
        dcr     c
        rz
IsNoFish:
        dad     d
        dcr     b
        jnz     CountsFish
        call    CallsEvery
        lda     MyTimer
        sub     c
        mvi     e,-1&$ff
SixthOf:
        inr     e
        sui     6
        jp      SixthOf
        mov     a,e
        ani     3
        mov     e,a
        mvi     d,0
        lxi     h,FishWays
        dad     d
        mov     c,m
        lxi     d,10*32
        >WHICHWAY
        jz      FishGoesRight
        mvi     a,128
        add     c
        mov     c,a
        lxi     d,-10*32
FishGoesRight:
        lhld    MyX
        dad     d
        xchg
        lhld    MyY
        xchg
        mvi     b,KIND301
        jmp     SendAt
FishWays .db    $d8,$ec,$14,$28

; The speed for the place at HL, MyXM or MyYM, goes by A a tick towards the place DE, up to a pixel a tick.
GoesTo:
        push    h
        push    psw
        mov     a,m
        inx     h
        mov     h,m
        mov     l,a
        call    Subtract
        ral
        pop     b
        mov     a,b
        jc      GoesFaster
        cma
        inr     a
GoesFaster:
        call    TimesTicks
        pop     d
        lxi     h,MyXM
        mov     a,e
        cpi     #MyX
        jz      GoesAcrossThere
        inx     h
GoesAcrossThere:
        mvi     b,32
        mov     a,m
        call    Quicken
        mov     m,a
        ret

SueChanges:
        lxi     b,SUEMOST*256+5
        lxi     h,SueMore
        xra     a
        call    SheAppears
        mvi     c,51
        call    TicksGo
        rc
        mvi     l,ISCHANGED
        call    NowAct
        mvi     a,5
        call    ShowPicture
        mvi     a,KIND257
        jmp     RemoveAll
SueRests:
        lda     SueMore
        call    AllLife
        push    h
        xchg
        lhld    SueHad
        mov     a,h
        ora     l
        stc
        jz      SueCounts        ; not yet known
        mvi     c,50
        call    LostThat
        mvi     a,1
        jnc     SueCounts
        sta     SueHurt
SueCounts:
        pop     h
        jnc     SueNotHurt
        shld    SueHad
SueNotHurt:
        call    SheRests
        mvi     c,80             ; 81, and the last frame goes on beyond that
        call    TicksGo
        rc
        mvi     l,2
        call    NowAct
        lxi     h,0
        shld    MyXM
SueCrouches:
        mvi     a,1
        call    ShowPicture
        mvi     c,17
        call    TicksGo
        rc
        lxi     h,SueTurn
        inr     m
        mov     a,m
        rrc
        jnc     SueSetsOff
        mvi     l,4
        call    NowAct
        call    SueAims
        call    CanBeShot        ; and hurts him
SueStrikes:
        lda     FrameCount
        ani     1
        adi     3
        call    ShowPicture
        mvi     c,5
        call    ComesToMore
        mvi     a,SND109
        lda     MyTimer
        cpi     21
        jc      SueFliesOn
        lda     MyShock
        ora     a
        jz      SueFliesOn
        call    SueHarmsNot
        mvi     l,7
        jmp     NowAct
SueSetsOff:
        mvi     l,3
        call    NowAct
        call    IsNoTarget
        lhld    MyX              ; to 160 pixels on the other side of him
        push    h
        xchg
        lhld    SelfX
        call    Subtract
        ral
        lxi     h,160*32
        jc      SueGoesLeft
        lxi     h,-160*32
SueGoesLeft:
        dad     d
        shld    MyX
        call    SueAims
        pop     h
        shld    MyX
        call    SueMayPass
SueFlees:
        mvi     a,2
        call    BlinksSo
SueFliesOn:
        lda     MyCount
        ora     a
        lxi     h,DriftsOn
        jnz     SuePasses
        lxi     h,MovesOn
SuePasses:
        lxi     d,SueHasFlown
        push    d
        pchl
SueHasFlown:
        mov     b,a
        lda     MyCount
        ora     a
        jnz     SueTouchesNone
        mov     a,b
        ani     WALL
        jnz     SueStops
SueTouchesNone:
        mvi     c,53             ; 50, and those of the frame in which she set off count twice
FightsAfter:
        call    TicksGo
        rc
SueStops:
        jmp     FightsNow
; Three pixels a tick towards him: 15 sixteenths of what AimAtHim says.
SueAims:
        call    AimAtHim
        mov     a,e
        call    SueQuick
        sta     MyXM
        mov     a,d
        call    SueQuick
        sta     MyYM
        lda     MyXM
        cma
        ani     $80
        call    FaceRight
; Walls do not stop her on the way from one half of the room to its middle, if she goes to the middle's height, too.
SueMayPass:
        lda     MyX+1
        sui     40
        lxi     h,MyXM
        call    IsToMiddle
        jz      SuePassesOr
        lda     MyY+1
        sui     16
        inx     h
        call    IsToMiddle
SuePassesOr:
        sta     MyCount
        ret
; NZ if the speed at HL goes from A to 0.
IsToMiddle:
        mov     b,a
        mov     a,m
        ora     a
        rz
        xra     b
        ani     $80
        ret
SueQuick:
        mov     b,a
        call    Quarter
        call    Quarter
        mov     c,a
        mov     a,b
        sub     c
        ret
SueHarmsNot:
        lxi     h,MyBits
        mov     a,m
        ani     $ff-HARMS
        mov     m,a
        ret
SueIsHit:
        xra     a
        call    ShowPicture
        call    SlowsDown
        mvi     c,7
        call    TicksGo
        rc
        mvi     l,10
        call    NowAct
        mvi     a,-32&$ff
        sta     MyYM
        call    GoAhead          ; back from where she looks
SueIsThrown:
        mvi     a,5
        call    ShowPicture
        mvi     c,2
        call    FallsBy
        call    MovesOn
        ani     FLOOR
        rz
        xra     a
        sta     MyYM
        mvi     l,11
        jmp     ActsToHim
SueHasLanded:
        xra     a
        call    ShowPicture
        call    MovesOn
        mvi     c,17
        jmp     FightsAfter

; Before the fight. Misery, 0: she appears and hovers, or stands there; 1: she comes down, 2: she raises her arm, 3: she lets three bolts fly, 4: she is struck.
ActMisery:
        lxi     h,MiseryActs
        lda     MyAct
        jmp     DoesAct
MiseryActs .dw  MiseryComes,MiseryLands,MiseryPoints,MiseryShoots,MiseryStruck,MiseryHovers
MiseryComes:
        xra     a
        call    ShowPicture
        lda     MyKind
        cpi     KIND82
        rz
        lda     MyTimer
        ora     a
        mvi     a,SND29
        xra     a
        call    BlinksSo
        mvi     c,32
        call    TicksGo
        rc
        lda     MyY+1
        sta     MyCount
        mvi     l,5
        call    NowAct
MiseryHovers:
        xra     a
        call    ShowPicture
        lxi     b,13*256+1
        jmp     SwingBack
MiseryLands:
LandsStanding:
        xra     a
        call    ShowPicture
        jmp     LandsHere
MiseryPoints:
        mvi     a,1
        call    ShowPicture
        mvi     c,111
        call    TicksGo
        rc
        jmp     MiseryIsDone
MiseryStruck:
        mvi     a,2
        jmp     ShowPicture
MiseryShoots:
        mvi     a,1
        call    ShowPicture
        lda     MyTimer
        cpi     29
        jc      ShotForNow
        mvi     c,10
        call    ComesToMore
        jnc     ShotForNow
        call    Random
        ani     15
        cma
        mov     d,a
        mvi     e,77
        mvi     a,KIND11
        call    SendThing
        mvi     a,SND33
ShotForNow:
        mvi     c,51
        call    TicksGo
        rc
MiseryIsDone:
ActsAnew:
        mvi     l,0
        jmp     NowAct
; It falls, and there is a thud when it lands. Carry clear then.
LandsHere:
        mvi     c,FALLS
        call    FallMe
        ani     FLOOR
        stc
        rz
        lda     MyCount
        cpi     $7f
        mvi     a,$7f
        sta     MyCount
        mvi     a,SND23
        ora     a
        ret
; Sue as she was: 280 when she appears, and falls. 42, 0: she stands, 2: she calls the crystal, 3: she walks, 4: she is struck, 6: she runs to his side.
ActHangs:
        lda     MyAct
        ora     a
        jnz     HangsNoMore
        lda     MyTimer
        ora     a
        jnz     StillHangs
        lhld    MyX
        lxi     d,6*32
        dad     d
        shld    MyX
        mvi     a,SND29
StillHangs:
        xra     a
        call    BlinksSo
        mvi     c,64
        call    TicksGo
        rc
        mvi     l,1
        call    NowAct
HangsNoMore:
        jmp     LandsStanding
ActSue:
        lxi     h,SueActs
        lda     MyAct
        jmp     DoesAct
SueActs .dw     SueStands,SueStands,SueCalls,SueWalks,SueStruck,SueStands,SueRuns
SueCalls:
        lda     MyCount
        ora     a
        jnz     SueCalled
        inr     a
        sta     MyCount
        lhld    MyY
        push    h
        lxi     d,-8*32
        dad     d
        shld    HerY
        lhld    MyX
        lxi     d,-24*32
        dad     d
        shld    HerX
        lxi     d,152*32
        dad     d
        pop     d
        lxi     b,KIND257*256
        call    SendAt
SueCalled:
SueStands:
        xra     a
        sta     MyXM
SueShows:
        call    ShowPicture
SueFallsDown:
        mvi     c,FALLS
        jmp     FallMe
SueStruck:
        lhld    MyX
        shld    HerX
        lhld    MyY
        lxi     d,-8*32
        dad     d
        shld    HerY
        xra     a
        sta     MyXM
        mvi     a,2
        jmp     SueShows
SueRuns:
        lhld    MyX
        lxi     d,8*32
        dad     d
        xchg
        lhld    SelfX
        xchg
        call    Subtract
        ral
        jnc     SueWalks
        mvi     a,1
        call    FaceRight
        jmp     ActsAnew
SueWalks:
        mvi     a,TWICE
        call    GoAhead
        lda     FrameCount
        rrc
        ani     1
        jmp     SueShows

; The Doctor's voice, or what is left of him. 0: nothing is to be seen, 1: it gathers, 2: it goes.
ActCloud:
        lda     MyAct
        ora     a
        jz      CloudUnseen
        cpi     1
        jnz     CloudGoes
        mvi     a,1
        sta     MyPicture
        lda     MyTimer
        cpi     150
        jnc     CloudIsThere
        mvi     c,255
        call    TicksGo
        lda     FrameCount
        ani     1
        jmp     BlinksSo
CloudIsThere:
        jmp     Flickers
CloudGoes:
        lda     FrameCount
        ani     1
        call    BlinksSo
        mvi     c,251
        call    TicksGo
        rc
        jmp     RemoveMe
CloudUnseen:
        sta     MyPicture
        ret

; They lie behind everything else in the view.
DrawUndead:
        lda     CoreRows
        ora     a
        jz      DrawFliers
        lhld    MidX
        mvi     a,80
        call    PlacePart
        lhld    MidY
        mvi     a,28-4
        call    PartDown
        lda     PartTop
        push    psw
        lxi     h,UNDEADBODY
        mvi     b,7
        mvi     a,80
        call    DrawPart
        call    PeekKeys
        pop     psw
        adi     3
        ani     31
        sta     PartTop
        call    WhichFace
        jm      NoFace
        push    h
        lhld    MidX
        lxi     d,-20*64
        dad     d
        mvi     a,24
        call    PlacePart
        pop     h
        mvi     b,2
        mvi     a,24
        call    DrawPart
NoFace:
        mvi     a,3
NextOfFour:
        push    psw
        call    SmallPlace
        lda     CoreIs
        sui     SPIRALLING+1
        call    DrawSmall
        call    PeekKeys
        pop     psw
        dcr     a
        jp      NextOfFour
DrawFliers:
        lxi     h,Things
        mvi     b,MOSTTHINGS
NextFlier:
        mov     a,m
        cpi     KIND282
        jnz     NoFlier
        push    b
        push    h
        lxi     d,THINGACT
        dad     d
        mov     a,m
        inx     h
        mov     b,m
        cpi     2
        jnz     FlierHard
        lda     FrameCount
        rrc
        jc      FlierDrawn
FlierHard:
        dcr     b                ; its eyes are open for a frame or two
        mov     a,b
        ani     $80
        pop     h
        push    h
        push    psw
        call    PlaceIn
        xchg
        pop     psw
        call    DrawSmall
        call    PeekKeys
FlierDrawn:
        pop     h
        pop     b
NoFlier:
        lxi     d,THINGSIZE
        dad     d
        dcr     b
        jnz     NextFlier
        ret
; A small core at the place HL across and DE down, with open eyes if A is 0.
DrawSmall:
        push    psw
        push    d
        mvi     a,24
        call    PlacePart
        pop     h
        mvi     a,8-4
        call    PartDown
        pop     psw
        ora     a
        lxi     h,SMALLOPEN
        jz      SmallSees
        lxi     h,SMALLSHUT
SmallSees:
        mvi     b,2
        mvi     a,2*24
        jmp     DrawPart
; HL = the face that it has now: a skull, one that grins, or an eye. M if there is none, as in turns when it is hit.
WhichFace:
        lda     CoreIs
        mov     e,a
        mvi     d,0
        lxi     h,FacesOfActs-1
        dad     d
        mov     b,m
        lhld    Monster
        lxi     d,THINGSHOCK
        dad     d
        mov     a,m
        rrc
        mvi     a,0
        jc      ThatFace
        mov     a,b
        cpi     3
        jnz     ThatFace
        lhld    FaceWait         ; it blinks before the great balls come
        lxi     d,-200
        dad     d
        jnc     ThatFace
        mov     b,a
        lda     FrameCount
        ani     1
        add     b
        sui     1
ThatFace:
        lxi     h,FACES-48
        lxi     d,48
NextFace:
        dad     d
        dcr     a
        rm
        jnz     NextFace
        ret
FacesOfActs .db 0,0,1,1,0,1,2,3,0,0,0,0
