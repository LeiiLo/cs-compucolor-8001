; The Throne Room: Misery, 247, and all that comes from her: black balls, 248, shades of her, 249, what lightning falls out of, 250, the lightning, 251,
; bats that circle round her, 252, and the block that she drops on him, 279. They do as in the original, whose ticks MyTimer counts.

; Her acts. 0: she sits on the throne, 1: she comes down, 2: she stands there. 3 begins the fight, 4: she hovers, and only then and at 11 can she be shot,
; 5: she gathers strength, 6: she throws balls, 7: she drops the block, 8, 9: she is gone, 10, 11: she lets those with the lightning go, 12, 15: she is beaten,
; and shakes, 13: she falls, 14: she lies there. MyCount is the height about which she hovers, in half tiles.
DEMONWORTH .eq  19               ; the pieces of a capsule, see enemies.inc
ONTHRONE .eq    6*32             ; so much lower than her tile
HOVERSAT  .eq     64/8
MOREFORHER .eq  245              ; she has 500, and MyLife at most 255
LIFEATONCE .eq  127              ; so much of that goes into MyLife as soon as there is less than 128
ENOUGH  .eq     80               ; when she has lost so much she hovers no longer
HOVERSFOR .eq   201
GATHERSFOR .eq  31
THROWSFOR .eq   31
GONEFOR .eq     51
SPARKSFOR .eq   73
HOVERSBY .eq    5                ; faster by that in each frame, up to HOVERTOP
HOVERTOP .eq    26               ; a pixel a tick
SLOWFALL .eq    51               ; and two of them
        .do     KINGS+UNDEAD
        .el
ActMisery:
        lxi     h,MiseryDone
        push    h
        lxi     h,MiseryActs
        lda     MyAct
        add     a
        mov     e,a
        mvi     d,0
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        xchg
        pchl
MiseryActs .dw  SitsThere,MiseryDescends,MiseryStands,BeginsHover,MiseryHovers,MiseryGathers,ThrowsBalls,DropsBlock
        .dw     Vanishes,MiseryGone,BeginsSparks,LetsSparksGo,MiseryBeaten,MiseryFalls,SheLies,SheShakes

; After each: what she has beyond a byte comes as soon as there is room, and all that is hers learns where she is and what she does.
MiseryDone:
        lda     MyLife
        ral
        jc      HasEnough
        lxi     h,LifeToCome
        mov     a,m
        cpi     LIFEATONCE
        jc      TheLast
        mvi     a,LIFEATONCE
TheLast:
        mov     b,a
        mov     a,m
        sub     b
        mov     m,a
        lxi     h,MyLife
        mov     a,m
        add     b
        mov     m,a
HasEnough:
        lhld    MyX
        shld    HerX
        lhld    MyY
        shld    HerY
        lda     MyAct
        sta     HerAct
        ret

SitsThere:
        lda     MyCount
        ora     a
        jnz     MiseryStands
        mvi     a,HOVERSAT
        sta     MyCount
        mvi     a,MOREFORHER
        sta     LifeToCome
        xra     a
        sta     HerTurn
        lhld    MyY
        lxi     d,ONTHRONE
        dad     d
        shld    MyY
MiseryStands:
        xra     a
        call    ShowPicture
; No shot meets Me.
PassesShots:
        lxi     h,MyBits
        mov     a,m
        ori     UNTOUCHED
        mov     m,a
        ret
MiseryDescends:
        call    MiseryStands
        mvi     c,10
        call    SlowlyFalls
        rz
        mvi     a,2
        sta     MyAct
        ret
; Z until there is a floor. She falls faster by C.
SlowlyFalls:
        call    FallMe
        ani     FLOOR
        rnz
        lxi     h,MyYM
        mov     a,m
        cpi     SLOWFALL
        jc      FallsSlow           ; no act has her go up when it begins
        mvi     m,SLOWFALL
FallsSlow:
        xra     a
        ret

BeginsHover:
        mvi     a,4
        sta     MyAct
        xra     a
        sta     MyXM
        call    LifeInAll
        shld    HerLife
        lxi     h,MyBits
        mov     a,m
        ani     $ff-UNTOUCHED
        mov     m,a
MiseryHovers:
        call    FaceHim
        xra     a
        call    ShowPicture
        call    SheSwings
        call    LifeInAll
        xchg
        lhld    HerLife
        call    Subtract
        mov     a,h
        ora     a
        jnz     HasLostEnough
        mov     a,l
        cpi     ENOUGH
        jnc     HasLostEnough
        mvi     c,HOVERSFOR
        call    TicksGo
        rc
        jmp     NowGathers
HasLostEnough:
        xra     a
NowGathers:
        mvi     l,5
        .fi
; Act L begins, A ticks ago.
ActNow:
        mov     h,a
        shld    MyAct            ; and MyTimer
        ret
        .do     KINGS+UNDEAD
        .el
SheSwings:
        lxi     b,HOVERTOP*256+HOVERSBY
        jmp     SwingBack
        .fi
        .do     UNDEAD
        .el
; HL = her life, with what is still to come.
LifeInAll:
        lda     LifeToCome
        mov     l,a
        mvi     h,0
        lda     MyLife
        add     l
        mov     l,a
        rnc
        inr     h
        ret
        .fi

; MyTimer goes on by the ticks of this frame. Carry if it is less than C, else it begins anew with what is over, which is A, too.
TicksGo:
        lxi     h,MyTimer
        lda     TicksNow
        add     m
        mov     m,a
        sub     c
        rc
        mov     m,a
        ret
        .do     UNDEAD
        .el
; Carry if the next TicksGo takes MyTimer to tick C or past it.
ReachesTick:
        lda     MyTimer
        cmp     c
        rnc
        mov     b,a
        lda     TicksNow
        add     b
        cmp     c
        cmc
        ret
        .fi
        .do     KINGS
        .el
; The same for any multiple of C.
ComesToMore:
        lda     TicksNow
        mov     b,a
        lda     MyTimer
        add     b
NextMultiple:
        sub     c
        jnc     NextMultiple
        add     c
        cmp     b
        ret
        .do     UNDEAD
        .el

MiseryGathers:
        xra     a
        sta     MyYM
        call    PassesShots
        lda     FrameCount
        ani     1
        adi     2
        call    ShowPicture
        mvi     c,GATHERSFOR
        call    TicksGo
        rc
        mov     b,a
        lxi     h,HerTurn        ; each third time it is the block
        inr     m
        mov     a,m
        cpi     3
        mvi     l,6
        jnz     NowThrows
        xra     a
        sta     HerTurn
        inr     l
NowThrows:
        mov     a,b
        call    ActNow
ArmsUp:
        mvi     a,1
        jmp     ShowPicture

ThrowsBalls:
        mvi     c,6
        call    ComesToMore
        jnc     ThrownFor
        call    FromHerHand
        push    h
        call    AimAtHim
        mvi     a,KIND248
        call    HandSends
ThrownFor:
        mvi     c,THROWSFOR
        call    TicksGo
        mvi     l,8
        rc
        jmp     ActNow
; HL = MyY, and it is 4 pixels more until HandSends takes that from the stack.
FromHerHand:
        lhld    MyY
        push    h
        lxi     d,4*32
        dad     d
        shld    MyY
        pop     h
        ret
; Kind A goes with speeds E and D, and with sound C, or 34.
HandSends:
        mvi     c,SND34
HandSendsWith:
        push    b
        call    SendThing
        pop     b
        mov     a,c
        pop     h
        xthl
        shld    MyY
        ret

DropsBlock:
        mvi     c,10
        call    ReachesTick
        jnc     ThrownFor
        call    StoreMe
        lhld    SelfX
        shld    MyX
        lhld    SelfY
        lxi     d,-64*32
        dad     d
        shld    MyY
        lxi     d,0
        mvi     b,KIND279
        call    SendStored
        jmp     ThrownFor

Vanishes:
        mvi     a,9
        sta     MyAct
        lxi     d,-51&$ff
        call    LeavesShade
        lxi     d,51
        call    LeavesShade
        mvi     a,SND29
        call    Random           ; where she will be: columns 9 to 31, rows 5 to 7
        ani     31
        cpi     31-9+1
        jc      IsAColumn
        sui     9
IsAColumn:
        adi     9
        sta     HerNext
NoRow:
        call    Random
        ani     3
        jz      NoRow
        adi     4
        add     a
        sta     MyCount
MiseryGone:
        xra     a
        sta     MyPicture
        mvi     c,42
        call    ReachesTick
        jnc     NotYetSeen
        lxi     d,-51&$ff
        mvi     a,1
        call    ShadeComes
        lxi     d,51
        mvi     a,-1&$ff
        call    ShadeComes
NotYetSeen:
        mvi     c,GONEFOR
        call    TicksGo
        rc
        xra     a
        call    PlaceSoFar
        mvi     a,-HOVERTOP&$ff
        sta     MyYM
        call    ArmsUp
        call    LifeInAll
        lxi     d,-340&$ffff
        dad     d
        jc      NoBats
        lxi     d,0
        call    BatComes
        lxi     d,$8000
        call    BatComes
        call    LifeInAll
        lxi     d,-180&$ffff
        dad     d
        jc      NoBats
        lxi     d,$4000
        call    BatComes
        lxi     d,$c000
        call    BatComes
NoBats:
        lxi     h,MyBits
        mov     a,m
        ani     $ff-UNTOUCHED
        mov     m,a
        mvi     a,3
        sta     MyAct
        lhld    MyX
        xchg
        lhld    SelfX
        lxi     b,112*256+112
        call    IsWithin
        rc
        mvi     a,10
        sta     MyAct
        ret
; Me A tiles to the right of where she will be.
PlaceSoFar:
        lxi     h,HerNext
        add     m
        add     a
        mov     h,a
        mvi     l,0
        shld    MyX
        lda     MyCount
        mov     h,a
        shld    MyY
        ret
ShadeComes:
        push    d
        push    psw
        call    StoreMe
        pop     psw
        call    PlaceSoFar
        pop     d
        mvi     b,KIND249
        jmp     SendStored
LeavesShade:
        mvi     a,KIND249
        jmp     SendThing
; D = where on its circle it begins, of 256.
BatComes:
        mvi     a,KIND252
        jmp     SendThing

BeginsSparks:
        mvi     a,11
        sta     MyAct
        call    FaceHim
LetsSparksGo:
        call    ArmsUp
        call    SheSwings
        mvi     c,24
        call    ComesToMore
        jnc     SparksAreGone
        call    FromHerHand
        push    h
        lxi     d,0
        mvi     a,KIND250
        call    HandSends
SparksAreGone:
        mvi     c,SPARKSFOR
        call    TicksGo
        rc
        mvi     l,3
        jmp     ActNow

MiseryBeaten:
        mvi     a,15
        sta     MyAct
        xra     a
        sta     LifeToCome
        mov     h,a
        mov     l,a
        shld    MyXM             ; and MyYM
        call    PassesShots
        call    ThreeSmokes
SheShakes:
        lxi     h,MyX
        mvi     a,32
        xra     m
        mov     m,a
        jmp     ArmsUp
MiseryFalls:
        lda     FrameCount
        ani     1
        adi     2
        mov     c,a
        call    SlowlyFalls
        rz
        mvi     a,14
        sta     MyAct
SheLies:
        mvi     a,4
        jmp     ShowPicture

        .fi
        .do     UNDEAD
        .el
ThreeSmokes:
        call    SmokeHere
        call    SmokeHere
        jmp     SmokeHere
        .fi

; A ball flies until it touches anything.
ActBall:
ActGuardShot:
        call    Flickers
        call    MoveMe
        ora     a
        rz
        jmp     RemoveMe
        .fi
; Two pictures in turns.
Flickers:
        lda     FrameCount
        ani     1
        jmp     ShowPicture

        .do     KINGS+UNDEAD
        .el
ActShade:
        call    Drift
        mvi     c,8
        call    TicksGo
        rc
        jmp     RemoveMe

; Up and down about the height where it began, and after him. MyCount is that height, in the original's pixels. 2: he is below it.
ActSpark:
        lda     MyAct
        cpi     2
        jz      SparkBursts
        call    PixelsDown
        mov     b,a
        lda     MyAct
        ora     a
        jnz     SparkFlies
        mov     a,b
        sta     MyCount
        mvi     a,-HOVERTOP&$ff
        sta     MyYM
        mvi     a,1
        sta     MyAct
SparkFlies:
        lda     MyCount
        cmp     b
        mvi     c,HOVERSBY
        jz      SparkGoesUp
        jnc     SparkGoesDown
SparkGoesUp:
        mvi     c,-HOVERSBY&$ff
SparkGoesDown:
        lxi     h,MyYM
        call    GetsFaster
        lda     FrameCount       ; 2.56
        ani     1
        adi     2
        mov     c,a
        push    b
        lhld    MyX
        xchg
        lhld    SelfX
        call    Subtract
        pop     b
        mov     a,h
        ral
        jnc     SparkToRight
        mov     a,c
        cma
        inr     a
        mov     c,a
SparkToRight:
        lxi     h,MyXM
        call    GetsFaster
        call    Drift
        mvi     b,8
        lxi     d,0*256+127      ; he is no more than 127 below it: the room is not so high
        call    HeIsNear
        rnc
        lxi     h,2
        shld    MyAct            ; and MyTimer
        ret
SparkBursts:
        call    Flickers
        mvi     c,11
        call    TicksGo
        rc
        mvi     a,KIND251
        jmp     BecomeKind
; A = MyY in the original's pixels.
PixelsDown:
        lhld    MyY
        dad     h
        dad     h
        dad     h
        mov     a,h
        ret
; The speed at HL grows by C, up to HOVERTOP either way.
GetsFaster:
        mov     a,m
        add     c
        adi     HOVERTOP
        jp      NotTooMuchUp
        xra     a
NotTooMuchUp:
        cpi     2*HOVERTOP
        jc      NotTooMuch
        mvi     a,2*HOVERTOP
NotTooMuch:
        sui     HOVERTOP
        mov     m,a
        ret

; It falls 26 pixels in a frame, which is more than he is high: so it goes there in two steps.
ActBolt:
        call    Flickers
        call    BoltFalls
        lda     MyKind
        ora     a
        rz
        call    Touches
        mvi     a,10
        cc      HarmHim
BoltFalls:
        mvi     a,102
        sta     MyYM
        call    MoveMe
        ora     a
        rz
        call    ThreeSmokes
        jmp     RemoveMe

; MyCount is where it is on its circle, and MyTimer four times how wide that is, in pixels. As she goes away it flies at him.
WIDEST2 .eq     192
ActCircler:
        lda     HerAct
        cpi     12
        jnc     CirclerIsGone
        lda     MyAct
        cpi     2
        jz      CirclerFlies
        ora     a
        jnz     Circles
        inr     a
        sta     MyAct
        lxi     h,MyYM
        mov     a,m
        sta     MyCount
        mvi     m,0
Circles:
        lda     HerAct
        cpi     9
        jz      CirclerAims
        xra     a
        call    ShowPicture
        lda     TicksNow
        mov     b,a
        add     a
        lxi     h,MyCount
        add     m
        mov     m,a
        lxi     h,MyTimer
        mov     a,m
        add     b
        cpi     WIDEST2
        jc      StillWider
        mvi     a,WIDEST2
StillWider:
        mov     m,a
        lda     MyCount
        adi     64               ; the cosine
        call    OnCircle
        xchg
        lhld    HerX
        dad     d
        shld    MyX
        lda     MyCount
        call    OnCircle
        xchg
        lhld    HerY
        dad     d
        shld    MyY
        ret
        .fi
        .do     UNDEAD
        .el
; HL = how far from its middle a circle with MyTimer is at A: 128 times the sine by MyTimer/4, and a quarter of that are 32 to a pixel.
OnCircle:
        call    SineOf
        xchg
        lda     MyTimer
        rrc
        rrc
        ani     $3f
        lxi     h,0
WiderBit:
        ora     a
        jz      Halve2
        rar
        jnc     NotThisBit
        dad     d
NotThisBit:
        xchg
        dad     h
        xchg
        ora     a
        jmp     WiderBit
Halve2:
        call    Halve
        jmp     Halve
        .fi
        .do     KINGS+UNDEAD
        .el
CirclerAims:
        mvi     a,2
        sta     MyAct
        lxi     h,MyBits
        mov     a,m
        ani     $ff-UNHURT
        mov     m,a
        call    FaceHim
        call    AimAtHim
        mov     a,e
        call    Quarter
        sta     MyXM
        mov     a,d
        call    Quarter
        sta     MyYM
CirclerFlies:
        lda     FrameCount
        rrc
        ani     1
        inr     a
        call    ShowPicture
        call    MoveMe
        ora     a
        rz
CirclerIsGone:
        call    ThreeSmokes
        jmp     RemoveMe
        .fi
Quarter:
        call    HalfOf
HalfOf:
        ora     a
        jp      HalfOfThat
        stc
HalfOfThat:
        rar
        ret

        .do     KINGS+UNDEAD
        .el
; 0: it comes, 1: it falls, 2: it has met the floor and falls through that.
BLOCKFALLS .eq  90
ActBlock:
        lda     MyAct
        ora     a
        jnz     BlockGoes
        mvi     c,8
        call    TicksGo
        rc
        mvi     a,1
        sta     MyAct
BlockGoes:
        lxi     h,MyYM
        mov     a,m
        adi     10
        jm      BlockHasSpeed
        cpi     BLOCKFALLS
        jc      BlockHasSpeed
        mvi     a,BLOCKFALLS
BlockHasSpeed:
        mov     m,a
        lda     MyAct
        dcr     a
        jnz     BlockSinks
        lda     MyY+1            ; what is above row 8 does not stop it, nor what is above the room
        cpi     8*2
        jc      BlockIsHigh
        ora     a
        jm      BlockIsHigh
        call    MoveMe
        ani     FLOOR
        jz      BlockHarms
        mvi     a,2
        sta     MyAct
        call    ShakeHouse
        lhld    MyY
        push    h
        lxi     d,16*32
        dad     d
        shld    MyY
        call    ThreeSmokes
        call    SmokeHere
        pop     h
        shld    MyY
        mvi     a,-26&$ff
        sta     MyYM
        jmp     BlockHarms
BlockIsHigh:
        call    Drift
        jmp     BlockHarms
BlockSinks:
        call    Drift
        lda     MapHeight
        adi     2
        add     a
        mov     b,a
        lda     MyY+1
        cmp     b
        jnc     RemoveMe
; It hurts who is lower than its middle.
BlockHarms:
        lhld    SelfY
        xchg
        lhld    MyY
        call    Subtract
        mov     a,h
        ral
        rnc
        call    Touches
        mvi     a,10
        jc      HarmHim
        ret

        .fi
        .do     UNDEAD
        .el
; Carry if the thing whose THINGX+1 HL points to goes on however far it is from him: she, all that is hers, and the lines, which follow him.
GoesOnFar:
        push    h
        dcx     h
        dcx     h
        dcx     h
        mov     a,m
        pop     h
        .do     KINGS
        cpi     KIND46
        stc
        rz
        sui     KIND256
        cpi     KIND270-KIND256+1
        .el
        cpi     KIND279
        stc
        rz
        cpi     KIND46
        stc
        rz
        sui     KIND247
        cpi     KIND252-KIND247+1
        .fi
        ret
        .fi

        .do     UNDEAD
        .in     game/undead.inc
        .el
        .do     KINGS
        .in     game/doctor.inc
        .el
; Its number says how much energy it holds: see LeaveWorth.
ActCapsule:
        lda     FrameCount
        rrc
        ani     1
        jmp     ShowPicture

; The guard. 0: he waits until somebody is near, or shoots him, 1: he runs there, 2: he crouches, 3: he leaps, 4: he has landed, 5: he lets shots fly.
; He has 300, and MyLife begins with 255: the rest comes once there is room, and then MyCount is 1.
GUARDSREST .eq  300-255
GUARDRUNS .eq   26               ; a pixel a tick
GUARDRISES .eq  -TOPFALL&$ff
GUARDFALLS .eq  8
BEFORESHOTS .eq 33+3             ; the first shot comes in tick 33, and each fourth from there on: so that is a multiple of 4
ActGuard:
        lxi     h,MyCount
        mov     a,m
        ora     a
        jnz     GuardHasAll
        lda     MyLife
        cpi     255-GUARDSREST+1
        jnc     GuardHasAll
        inr     m
        adi     GUARDSREST
        sta     MyLife
GuardHasAll:
        lda     MyAct
        dcr     a
        jz      SentryRuns
        jm      GuardWaits
        cpi     2
        jz      GuardLeaps
        push    psw
        xra     a                ; the others stand still
        sta     MyXM
        pop     psw
        jc      GuardCrouches
        cpi     4
        jc      GuardLanded
        lda     FrameCount       ; and there is a gape
        ani     1
        adi     2
        call    ShowPicture
        mvi     c,4
        call    ComesToMore
        jnc     NoShotYet
        lda     MyTimer
        lxi     h,TicksNow
        add     m
        cpi     BEFORESHOTS
        cnc     GuardShoots
NoShotYet:
        mvi     c,83+3
        call    TicksGo
        jnc     GuardSetsOut
SentryFalls:
        mvi     c,GUARDFALLS
        jmp     FallMe

GuardWaits:
        lda     FrameCount
        rrc
        rrc
        rrc
        ani     1
        call    ShowPicture
        lda     MyShock
        ora     a
        jnz     GuardSetsOut
        lhld    MyX
        xchg
        lhld    SelfX
        lxi     b,48*256+112     ; the original asks for both sides twice, and never how high he is
        call    IsWithin
        jnc     SentryFalls
GuardSetsOut:
        lxi     h,1
        call    GuardBegins
        jmp     SentryFalls
; Act L, H ticks ago, and he looks to him.
GuardBegins:
        shld    MyAct            ; and MyTimer
        jmp     FaceHim

SentryRuns:
        lda     FrameCount
        rrc
        ani     1
        call    ShowPicture
        mvi     a,GUARDRUNS
        call    GoAhead
        call    SentryFalls
        ani     WALL
        jnz     StopsRunning
        lhld    MyX
        xchg
        lhld    SelfX
        lxi     b,64*256+64
        call    IsWithin
        rnc
StopsRunning:
        lxi     h,2
        shld    MyAct
        ret

GuardCrouches:
        mvi     a,2
        call    ShowPicture
        mvi     c,11
        call    TicksGo
        jc      SentryFalls
        mvi     a,3
        sta     MyAct
        mvi     a,GUARDRISES
        sta     MyYM
        mvi     a,GUARDRUNS
        call    GoAhead
        mvi     a,SND34
        ret
GuardLeaps:
        mvi     a,1
        call    ShowPicture
        call    SentryFalls
        ani     FLOOR
        rz
        lxi     h,4
        shld    MyAct
        jmp     ShakeHouse
GuardLanded:
        mvi     a,2
        call    ShowPicture
        mvi     c,31
        call    TicksGo
        jc      SentryFalls
        adi     3
        mov     h,a
        mvi     l,5
        call    GuardBegins
        jmp     SentryFalls

; Five pixels a tick, a little upwards, and up to 22 degrees beside that.
SHOTUP  .eq     8
GuardShoots:
        call    FromHerHand
        push    h
        call    Random
        ani     31
        sui     16+SHOTUP
        push    psw
        call    SineOf
        mov     d,l
        pop     psw
        adi     64
        push    d
        call    SineOf
        pop     d
        mov     a,l
        ral                      ; 128 is one too much
        mov     a,l
        sbi     0
        mov     e,a
        >WHICHWAY
        jnz     ShootsAhead
        mov     a,e
        cma
        inr     a
        mov     e,a
ShootsAhead:
        mvi     a,KIND11
        mvi     c,SND12
        call    HandSendsWith
        ret

        .in     game/ravil.inc

; Beaten she flies away upwards, faster and faster.
ActLeaves:
        xra     a
        call    ShowPicture
        lda     MyAct
        ora     a
        rz
        lxi     h,MyYM
        mov     a,m
        sui     HOVERSBY
        mov     m,a
        call    Drift
        lda     MyY+1
        ora     a
        rp
        jmp     RemoveMe

        .fi
        .fi
; main.asm looks at this flag in a record of chapter 9.
        .do     FLAGITEM23/8*8=FLAGITEM23
        .el
        .er     F,"The flag of the Booster v2.0 is not the first of its byte"
        .fi
