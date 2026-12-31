; Quote's movement: the original's own rules, 50 ticks a second, with its own
; numbers. Units are 1/512 of an original pixel, and a tile is 16 of those pixels,
; $2000 units. A place is a tile and an offset of 0 to $1fff from its middle.

; Bits of Touching. The two hills are floors that fall to that side.
WALLLEFT .eq    $01
CEILING .eq     $02
WALLRIGHT .eq   $04
FLOOR   .eq     $08
HILLLEFT .eq    $10
HILLRIGHT .eq   $20
INWATER .eq     $40
STANDING .eq    FLOOR+HILLLEFT+HILLRIGHT

FULLAIR .eq     1000

; One frame is 3.2 ticks: 16 in every 5 frames.
UpdatePlayer:
        lxi     h,SafeTime
        mov     a,m
        ora     a
        jz      NotSafe
        dcr     m
NotSafe:
        lda     Hidden           ; who cannot be seen is held by someone, or dead
        ora     a
        .do     FILM             ; time goes on for the others
        lxi     h,TicksNow
        mvi     m,0
        lda     TickPart
        adi     16
FilmTick:
        sui     5
        jc      FilmTicksDone
        inr     m
        jmp     FilmTick
FilmTicksDone:
        adi     5
        sta     TickPart
        ret
        .fi
        .do     FALLING
        jz      IsSeen
        mvi     a,3              ; time goes on for the others: on a tape just loaded it would stand still
        sta     TicksNow
        ret
IsSeen:
        .el
        rnz
        .fi
        .do     RIVER
        call    RockRuns
        jz      InspectNothing   ; in the Artery he never turns his back
        .fi
        lxi     h,Inspecting
        lda     Keys
        ani     $ff-DOWN-PAUSE   ; any other key turns him round again
        jz      StillInspecting
        mvi     m,0
StillInspecting:
        lda     Touching
        ani     STANDING
        jz      InspectNothing
        lda     ScriptOn
        ora     a
        jnz     InspectNothing
        lda     Pressed
        ani     DOWN
        jz      InspectNothing
        lda     Keys
        cpi     DOWN
        jnz     InspectNothing
        mov     m,a
InspectNothing:
        .do     CAVERN+THRONE
        xra     a
        sta     TicksNow
        .fi
        lda     TickPart
        adi     16
NextTick:
        sui     5
        jc      TicksDone
        push    psw
        call    PlayerStep
        .do     CHAPTER=2+RUIN
        call    LiftHolds
        .fi
        .do     MAZE
        .do     GIANT
        call    TreadsHold
        .el
        .do     CLINIC
        call    BlocksHold
        .fi
        .do     CORE
        call    CoreBlows
        .fi
        .do     RUIN+CLIFF
        call    WindBlows
        .fi
        .do     CAVERN+THRONE
        lxi     h,TicksNow
        inr     m
        .fi
        .do     CAVERN+UNDEAD+ORB
        call    HoldsHim
        .fi
        .fi
        .el
        .do     EAST
        call    WindBlows
        .fi
        .fi
        pop     psw
        jmp     NextTick
TicksDone:
        adi     5
        sta     TickPart
        .do     RIVER
        call    IsSwimming       ; nor does he look up or down, or shoot there
        jnz     NotSwimming
        lxi     h,Keys
        mov     a,m
        ani     $ff-UP-DOWN
        mov     m,a
NotSwimming:
        .fi
        .do     HASBOOST
        .do     OUTER
        call    BlowsOut
        rz
        jmp     Exhausted
        .fi
        lda     FrameCount
        lxi     h,Boosts
        ana     m
        rz
; The Booster blows down from his middle.
Exhaust:
        lhld    SelfX
        shld    MyX
        lhld    SelfY
        lxi     d,EXHAUSTAT
        dad     d
        shld    MyY
        lxi     d,EXHAUSTFALLS*256
Exhausted:
        mvi     b,KIND4
        call    SendStored
        mvi     a,SND113
        ret
        .el
        ret
        .fi

PlayerStep:
        .do     RIVER
        call    IsSwimming
        jz      Swims
        .fi
        .do     DRY             ; there is no water
        .el
        lda     Touching
        ani     INWATER
        lxi     h,Wet
        cmp     m
        cnz     ChangeRules
        .do     AIRLESS
        .el
        lda     Wet
        ora     a
        lxi     h,FULLAIR
        jz      KeepAir
        .do     CORE
        mvi     a,FLAGITEM21     ; with her Air Tank it lasts for ever
        call    TestFlag
        lxi     h,FULLAIR
        jnz     KeepAir
        .fi
        lda     ScriptOn         ; events take no air
        ora     a
        jnz     AirKept
        lhld    Air
        mov     a,h
        ora     l
        jz      KeepAir
        dcx     h
        mov     a,h
        ora     l
        jnz     KeepAir
        mvi     a,EVENTDROWNED
        sta     WantedEvent
KeepAir:
        shld    Air
AirKept:
        .fi
        .fi

        .do     HASBOOST
        call    Booster
        .fi
        lda     Touching
        ani     STANDING
        jz      InTheAir
        .do     DRY
        lxi     h,GroundPush
        .el
        lhld    GroundPush
        .fi
        call    Run
        .do     WINDY
        lda     Blown
        ora     a
        jnz     NoBrake
        .fi
        .do     CORE
        call    ItsWind
        jz      NoBrake
        .fi
        .do     DRY
        lxi     h,Friction
        .el
        lhld    Friction
        .fi
        xchg
        lhld    PlayerXM
        mov     a,h
        ora     a
        jm      SlowLeft
        mov     a,l
        sub     e
        mov     l,a
        mov     a,h
        sbb     d
        mov     h,a
        jnc     Slowed
        lxi     h,0
        jmp     Slowed
SlowLeft:
        dad     d
        jnc     Slowed
        lxi     h,0
Slowed:
        shld    PlayerXM
NoBrake:

        mvi     b,0              ; B = 1 if this tick starts a jump
        lxi     h,Pressed
        mov     a,m
        ani     JUMP
        jz      Fall
        xra     m
        mov     m,a              ; one jump for one press
        .do     NEST
        lda     Slopes           ; none in the wind
        ral
        jc      Fall
        .fi
        .do     RIVER
        lda     Slopes
        ani     FLOWSUP
        jnz     Fall
        .fi
        .do     DRY
        lxi     h,JumpSpeed
        .el
        lhld    JumpSpeed
        .fi
        shld    PlayerYM
        inr     b
        mvi     a,SND15
        jmp     Fall
InTheAir:
        .do     DRY
        lxi     h,AirPush
        .el
        lhld    AirPush
        .fi
        call    Run
        .do     OUTER-MASKED
        call    BurnsOn
        .fi
        mvi     b,0

Fall:
        .do     NEST
        lda     Slopes
        ral
        jnc     FallsAsEver
        lhld    PlayerYM
        lxi     d,-LIFTPUSH
        dad     d
        shld    PlayerYM
        lhld    FallPull         ; neither the Booster nor his key slow the fall
        jmp     Gravity
LIFTPUSH .eq    $80
FallsAsEver:
        .fi
        .do     RIVER
        call    Drifts
        jnz     Gravity          ; as in the nest's wind
        .fi
        .do     HASBOOST
        lda     Boosts
        ora     a
        jz      FallsYet
        .do     OUTER
        lxi     h,-BOOSTPUSH
        dcr     a
        jz      PushAcross
        dcr     a
        jz      Gravity          ; UPWARDS
        lxi     h,0
        dcr     a
        jz      Gravity          ; DOWNWARDS
        .fi
        lda     PlayerYM+1
        ora     a
        jp      Rises
        cpi     -BOOSTSPEED&$ff
        jc      FallsYet
        jnz     Rises
        lda     PlayerYM
        ora     a
        jz      FallsYet
Rises:
        lda     Touching
        ani     CEILING
        lxi     h,-BOOSTPUSH
        jz      Gravity
        lxi     h,BOUNCESOFF     ; from the ceiling, however fast he came
        shld    PlayerYM
        jmp     LimitSpeed
FallsYet:
        .fi
        .do     DRY
        lxi     h,FallPull
        .el
        lhld    FallPull
        .fi
        lda     PlayerYM+1
        ora     a
        jp      Gravity
        lda     Keys
        ani     JUMP
        jz      Gravity
        .do     DRY
        lxi     h,RisePull         ; rising with the key held
        .el
        lhld    RisePull         ; rising with the key held
        .fi
Gravity:
        xchg
        lhld    PlayerYM
        dad     d
        shld    PlayerYM

; Keep his feet on the ground when it falls away in front of him.
        dcr     b
        jz      LimitSpeed
        lda     Touching
        ani     STANDING
        jz      LimitSpeed
        lhld    PlayerXM
        mov     a,h
        ora     l
        jz      InDip
        lxi     b,HILLRIGHT*256+1
        mov     a,h
        ora     a
        jp      FollowHill
        call    Negate
        lxi     b,HILLLEFT*256+8
FollowHill:
        lda     Touching
        ana     b
        jz      OntoHill
        shld    PlayerYM
OntoHill:
        lda     Touching
        ani     FLOOR
        jz      LimitSpeed
        lda     Slopes
        ana     c
        jnz     PressDown
InDip:
        lda     Touching
        ani     FLOOR
        jz      LimitSpeed
        lda     Slopes
        ani     6
        cpi     6
        jnz     LimitSpeed
PressDown:
        lxi     h,$400
        shld    PlayerYM

LimitSpeed:
        .do     RIVER
        call    MostSpeed
        .el
        .do     DRY
        lxi     h,TopSpeed
        .el
        lhld    TopSpeed
        .fi
        .fi
        xchg
        lhld    PlayerYM
        call    Limit
        shld    PlayerYM
        xchg
        lhld    OffsetY
        dad     d
        shld    OffsetY
        mov     a,h
        cpi     $20
        lxi     h,OffsetY+1
        cnc     Carry
        .do     CHAPTER<4
        lda     Wet              ; no force pushes him sideways as hard as $5ff but fans
        ora     a
        jz      SidewaysFine
        .fi
        .do     RIVER
        call    MostSpeed
        .el
        .do     DRY
        lxi     h,TopSpeed
        .el
        lhld    TopSpeed
        .fi
        .fi
        xchg
        lhld    PlayerXM
        call    Limit
        shld    PlayerXM
SidewaysFine:
        .do     DRY
        lxi     h,Friction         ; creeping does not move him
        .el
        lhld    Friction         ; creeping does not move him
        .fi
        xchg
        lhld    PlayerXM
        mov     b,h
        mov     c,l
        dad     d
        mov     a,h
        ora     a
        jnz     MoveAcross
        mov     a,e
        add     a
        cmp     l
        jnc     HitMap
MoveAcross:
        lhld    OffsetX
        dad     b
        shld    OffsetX
        mov     a,h
        cpi     $20
        lxi     h,OffsetX+1
        cnc     Carry

; Push him out of whatever he is in now. He can touch the four tiles whose
; middles are around his own.
HitMap:
        .do     CORE
        call    HitWalls
        lda     OffsetY+1        ; HL = his place in the units of WaterY
        mov     h,a
        lda     OffsetY
        mov     l,a
        dad     h
        dad     h
        dad     h
        dad     h
        mov     l,h
        lda     OffsetY+1
        rlc
        rlc
        rlc
        rlc
        ani     1
        mov     h,a
        lda     TileY
        add     a
        add     h
        mov     h,a
        call    IsUnder
        rnc
        jmp     IsInWater
; Carry: what is at height HL is in the water, 4 pixels below its line or more.
IsUnder:
        xchg
        lhld    WaterY
        lxi     b,4*32
        dad     b
        mov     a,l              ; line - place, with its sign
        sub     e
        mov     a,h
        sbb     d
        ral
        ret
HitWalls:
        .fi
        lhld    TileX
        lda     TileY
        mov     h,a
        xchg
        lhld    AroundX          ; the four are still the same if his tile is
        mov     a,l
        cmp     e
        jnz     LookAround
        mov     a,h
        cmp     d
LookAround:
        cnz     GetAround
        lxi     h,0
        shld    Touching         ; and Slopes
        lda     Around
        mvi     c,0
        ora     a
        cnz     HitTile
        lda     Around+1
        mvi     c,1
        ora     a
        cnz     HitTile
        lda     Around+2
        mvi     c,2
        ora     a
        cnz     HitTile
        lda     Around+3
        mvi     c,3
        ora     a
        cnz     HitTile
        lda     OffsetX+1
        cpi     $20
        lxi     h,OffsetX+1
        cnc     Carry
        lda     OffsetY+1
        cpi     $20
        rc
        lxi     h,OffsetY+1

; Bring the offset whose high byte is at HL back to 0 to $1fff, with the tile
; after it. It is less than a tile too low or two too high.
Carry:
        mov     a,m
        ora     a
        jm      CarryDown
CarryUp:
        sui     $20
        mov     m,a
        inx     h
        inr     m
        dcx     h
        cpi     $20
        jnc     CarryUp
        ret
CarryDown:
        adi     $20
        mov     m,a
        inx     h
        dcr     m
        ret

; Look up the attributes of the four tiles at column E, row D and on.
GetAround:
        xchg
        shld    AroundX
        mov     b,l
        mov     c,h
        call    AttrAt
        sta     Around
        inr     b
        call    AttrAt
        sta     Around+1
        inr     c
        call    AttrAt
        sta     Around+3
        dcr     b
        call    AttrAt
        sta     Around+2
        ret

; Speed up by HL towards each arrow key that is held.
Run:
        lda     Keys
        ani     LEFT+RIGHT
        rz
        mov     b,h
        mov     c,l
        .do     DRY
        lxi     h,RunSpeed
        .el
        lhld    RunSpeed
        .fi
        xchg
        ani     LEFT
        jz      RunRight
        sta     Facing
        lhld    PlayerXM
        call    Negate
        call    Faster
        call    Negate
        shld    PlayerXM
RunRight:
        lda     Keys
        ani     RIGHT
        rz
        xra     a
        sta     Facing
        lhld    PlayerXM
        call    Faster
        shld    PlayerXM
        ret
Faster:
        mov     a,l
        sub     e
        mov     a,h
        sbb     d
        rp
        dad     b
        ret

        .do     DRY
GroundPush .eq 85
Friction .eq 51
JumpSpeed .eq -1280
AirPush .eq 32
FallPull .eq 80
RisePull .eq 32
RunSpeed .eq 812
TopSpeed .eq $5ff
        .el
; Everything is half as strong in water. A = Touching's INWATER bit, HL = Wet.
ChangeRules:
        mov     b,m
        mov     m,a
        mov     a,b
        ora     a
        jnz     NoSplash         ; he comes out
        lda     PlayerYM+1       ; $200 is fast enough to splash
        adi     2
        cpi     4
        jnc     Splash
        lda     PlayerXM+1
        adi     2
        cpi     4
        jc      NoSplash
Splash:
        mvi     a,SND56
NoSplash:
        lxi     h,DryRules
        lxi     d,Rules
        mvi     c,RULESIZE
NextRule:
        push    h
        mov     a,m
        inx     h
        mov     h,m
        mov     l,a
        lda     Wet
        ora     a
        jz      SetRule
        mov     a,h              ; signed: the jump speed is negative
        ral
        mov     a,h
        rar
        mov     h,a
        mov     a,l
        rar
        mov     l,a
SetRule:
        mov     a,l
        stax    d
        inx     d
        mov     a,h
        stax    d
        inx     d
        pop     h
        inx     h
        inx     h
        dcr     c
        jnz     NextRule
        ret
DryRules:
        .dw     85,51,-1280,32,80,32,812,$5ff
        .fi

; Bring HL within -DE and DE.
Limit:
        mov     a,h
        ora     a
        jp      AtMost
        call    Negate
        call    AtMost
Negate:
        xra     a
        sub     l
        mov     l,a
        mvi     a,0
        sbb     h
        mov     h,a
        ret
AtMost:
        mov     a,e
        sub     l
        mov     a,d
        sbb     h
        rnc
        mov     h,d
        mov     l,e
        ret

; Push him out of a tile with attribute A. C is 1 for the right one of the four,
; plus 2 for a lower one. FarX and FarY are his distance from its middle,
; towards the other tiles.
HitTile:
        sta     Kind
        mov     a,c
        rar
        lhld    OffsetX
        cc      FromNext
        shld    FarX
        mov     a,c
        ani     2
        lhld    OffsetY
        cnz     FromNext
        shld    FarY
        lda     Kind
        .do     RIVER
        ral
        jc      HitFlow
        rar
        .fi
        ani     $df
        cpi     $50
        jnc     HitSlope
        .do     NEST
        cpi     HURTS
        jz      HitSpikes
        cpi     UPDRAFT
        jz      HitUpdraft
        .fi
        .do     RIVER+CAVERN
        cpi     HURTS
        jz      HitSpikes
        .fi
        .do     DEPTHS           ; a bomb in the wall
        cpi     BOMBTILE
        jz      HitBlock
        .fi
        .do     CHAPTER>2
        cpi     NET
        rz
        .fi
        .do     RUIN+CLIFF
        jmp     HitDry           ; behind all else, so that nothing moved when this was repaired
        .bs     3
        .el
        cpi     SOLID
        .fi
        .do     DRY
        .do     RUIN+CLIFF
        .el
        jnc     HitBlock
        ret
        .fi
        .el
        cnc     HitBlock

        .do     NEST+RIVER+CAVERN
        jmp     HitWater
        .fi
        .do     NEST
; A wind that lifts him if he is less than 11 pixels to a side of its middle and less than 14 above or below.
UPDRAFT .eq     $04              ; as in tools/art.py
LIFTED  .eq     $80              ; in Slopes
HitUpdraft:
        lda     FarX+1
        cpi     $16
        rnc
        lda     FarY+1
        cpi     $1c
        rnc
        lxi     h,Slopes
        mov     a,m
        ori     LIFTED
        mov     m,a
        ret
        .fi
        .do     NEST+RIVER+CAVERN
; They hurt less than 8 pixels to either side of their middle and less than 7 above and below.
HURTS   .eq     $08              ; as in tools/art.py
SPIKEHARM .eq   10
HitSpikes:
        lda     FarX+1
        cpi     $10
        rnc
        lda     FarY+1
        cpi     $0e
        rnc
        push    b
        mvi     a,SPIKEHARM
        call    HarmHim
        pop     b
        .do     CAVERN           ; there some are dry
        lda     Kind
        ani     $20
        rz
        .fi
        .do     RIVER+CAVERN
        jmp     IsInWater
        .el
        ret
        .fi
        .fi

HitWater:
        lda     Kind
        ani     $20
        rz
        lda     FarX+1
        cpi     $14
        rnc
        mov     a,c
        ani     2
        lxi     d,$fff           ; an upper tile: from $1000 above to $1a00 below
        jz      InWaterTile
        lxi     d,$19ff          ; a lower tile: the other way round
InWaterTile:
        lhld    FarY
        dad     d
        mov     a,h
        cpi     $29
        jc      IsInWater
        rnz
        mov     a,l
        inr     a
        rz
IsInWater:
        lxi     h,Touching
        mov     a,m
        ori     INWATER
        mov     m,a
        ret
        .fi

; HL = $2000 - HL
FromNext:
        xra     a
        sub     l
        mov     l,a
        mvi     a,$20
        sbb     h
        mov     h,a
        ret

SOLID   .eq     $41
NET     .eq     $44              ; stops everything but him
BOMBTILE .eq    5                ; stops everything but shots

; A wall if he is well beside it, or else a floor or ceiling. C as above.
HitBlock:
        lhld    FarY
        lxi     d,$1800
        dad     d
        mov     a,h
        cpi     $30
        jnc     NotBeside
        ora     l
        jz      NotBeside
        lhld    FarX
        mov     a,h
        cpi     $1a
        jnc     NotBeside
        cpi     $0a
        jc      NotBeside
        jnz     Beside
        mov     a,l
        ora     a
        jz      NotBeside
Beside:
        lxi     h,$1a00
        shld    FarX
        mov     a,c
        rar
        jc      RightWall
        shld    OffsetX
        lhld    PlayerXM
        call    Negate
        mvi     b,WALLLEFT
        lda     Keys
        ani     LEFT
        call    IntoWall
        call    Negate
        jmp     WallSpeed
RightWall:
        lxi     h,$2000-$1a00
        shld    OffsetX
        lhld    PlayerXM
        mvi     b,WALLRIGHT
        lda     Keys
        ani     RIGHT
        call    IntoWall
WallSpeed:
        shld    PlayerXM
NotBeside:
        lda     FarX+1
        cpi     $14
        rnc
        lhld    FarY
        mov     a,h
        cpi     $20
        rnc
        cpi     $10
        rc
        jnz     OnTop
        mov     a,l
        ora     a
        rz
OnTop:
        lxi     h,$2000
        shld    FarY
        mov     a,c
        ani     2
        jz      BelowBlock
        lxi     h,0
        shld    OffsetY
        mvi     b,FLOOR
        jmp     Land
BelowBlock:
        shld    OffsetY

; Touch ceiling, and stop rising.
BumpHead:
        mvi     b,CEILING
        call    Touch
        lda     PlayerYM+1
        ora     a
        rp
        cpi     $fe              ; faster than $200
        mvi     a,SND3
StopFall:
        lxi     h,0
        shld    PlayerYM
        ret
; Touch floor B, and stop falling.
Land:
        call    Touch
        lhld    PlayerYM
        mov     a,h
        ora     a
        rm
        cpi     4
        jc      StopFall
        ani     3                ; $400 only keeps him on a slope
        ora     l
        mvi     a,SND23
        jmp     StopFall

; HL is his speed towards a wall: at most $180 with that arrow key held (NZ),
; and none without it.
IntoWall:
        lxi     d,$180
        jnz     WallKey
        mov     e,a
        mov     d,a
WallKey:
        mov     a,h
        ora     a
        cp      AtMost
Touch:
        lda     Touching
        ora     b
        sta     Touching
        ret

; Kinds $50 to $53 are ceilings, and $54 to $57 the same upside down.
HitSlope:
        ani     7
        mov     b,a              ; B = which slope
        sui     4
        jc      SlopeAcross
        lxi     h,SlopeBits
        add     l
        mov     l,a
        mvi     a,0
        adc     h
        mov     h,a
        lda     Slopes
        ora     m
        sta     Slopes
SlopeAcross:
        lhld    FarX
        mov     a,h
        cpi     $10
        .do     DRY
        rnc
        .el
        jnc     HitWater
        .fi
        ora     a                ; the surface moves half a pixel for each one across
        rar
        mov     h,a
        mov     a,l
        rar
        mov     l,a
        mov     a,b
        rar
        xra     c
        rar
        cc      Negate
        mov     a,b
        inr     a
        ani     2
        lxi     d,$f800          ; $0800-$1000: the deep and the shallow half of a slope
        jnz     SlopeHeight
        lxi     d,$e800          ; -$0800-$1000
SlopeHeight:
        dad     d
        push    h                ; where he belongs, for a floor counted downwards
        mov     a,b
        rar
        cma
        xra     c
        ani     2                ; NZ: FarY has to be turned round
        mov     e,a
        lhld    FarY
        cnz     Negate
        mov     a,h              ; HL = where he is
        ora     a
        jm      SlopeReached
        cpi     $20
        jnc     SlopeMissed
SlopeReached:
        xthl
        xchg                     ; DE = where he belongs
        mov     a,l              ; keep "turned round"
        pop     h
        push    psw
        mov     a,e
        sub     l
        mov     a,d
        sbb     h
        jp      SlopeAbove       ; he is above the surface
        pop     psw
        xchg
        ora     a
        cnz     Negate
        shld    FarY
        mov     a,c
        ani     2
        cnz     FromNext
        shld    OffsetY
        mov     a,b
        ani     4
        jz      SlopeCeiling
        mov     a,b
        ani     2
        mvi     b,FLOOR+HILLRIGHT
        jz      SlopeFloor
        mvi     b,FLOOR+HILLLEFT
SlopeFloor:
        call    Land
        .do     DRY
        ret
        .el
        jmp     HitWater
        .fi
SlopeCeiling:
        call    BumpHead
        .do     DRY
        ret
        .el
        jmp     HitWater
        .fi
SlopeMissed:
        pop     h
        .do     DRY
        ret
        .el
        jmp     HitWater
        .fi
SlopeAbove:
        pop     psw
        .do     DRY
        ret
        .el
        jmp     HitWater
        .fi
SlopeBits:
        .db     1,2,4,8
        .do     HASBOOST
; Booster v0.8. It is full while he stands. In the air his jump key begins it anew each time, and it pushes until that is let go or
; the fuel is gone.
FULLFUEL .eq    50
BOOSTPUSH .eq   $20
BOOSTSPEED .eq  4                ; times 256
BOUNCESOFF .eq  $200
EXHAUSTAT .eq   4*32
EXHAUSTFALLS .eq 32
        .do     OUTER
; The Professor's Booster v2.0 goes the way of the arrow that he holds then, or up: at once, as fast as anything can. Across, it holds
; its height, or climbs along a wall. When it ends he keeps half of that, or all of it downwards.
ACROSS  .eq     1                ; Boosts
UPWARDS .eq     2
DOWNWARDS .eq   3
OLDONE  .eq     4                ; the v0.8
THRUST  .eq     $5ff
WALLCLIMB .eq   $100
Booster:
        lda     Touching
        ani     STANDING
        jz      BoosterFlies
        mvi     a,FLAGITEM18
        call    TestFlag
        jnz     Refuels
        mvi     a,FLAGITEM23
        call    TestFlag
        jz      NoFuel
Refuels:
        mvi     a,FULLFUEL
NoFuel:
        sta     Fuel
        xra     a
        sta     Boosts
        ret
BoosterFlies:
        lda     Fuel
        ora     a
        rz
        lxi     h,Pressed
        mov     a,m
        ani     JUMP
        rz
        xra     m
        mov     m,a              ; one flight for one press
        mvi     a,FLAGITEM23
        call    TestFlag
        jz      BurnsOld
        lda     Keys
        mov     b,a
        ani     UP
        jnz     FliesUp
        mvi     c,ACROSS
        mov     a,b
        ani     LEFT
        lxi     h,-THRUST
        jnz     SetsAcross
        mov     a,b
        ani     RIGHT
        lxi     h,THRUST
        jnz     SetsAcross
        mvi     c,DOWNWARDS
        mov     a,b
        ani     DOWN
        jnz     SetsDown
FliesUp:
        mvi     c,UPWARDS
        lxi     h,-THRUST
SetsDown:
        shld    PlayerYM
        lxi     h,0
        shld    PlayerXM
        jmp     SetBoosts
SetsAcross:
        shld    PlayerXM
        lxi     h,0
        shld    PlayerYM
        jmp     SetBoosts
BurnsOld:
        mvi     c,OLDONE
        lhld    PlayerYM         ; from more than $100 down it halves his fall
        dcx     h
        mov     a,h
        dcr     a
        cpi     7
        lxi     h,PlayerYM
        cc      HalfSpeed
SetBoosts:
        mov     a,c
        sta     Boosts
        ret

; After his run: while he holds the key it burns, and then it stops.
BurnsOn:
        lxi     h,Boosts
        mov     a,m
        ora     a
        rz
        lda     Keys
        ani     JUMP
        jz      StopsBoost
        lda     Fuel
        sui     1
        jc      StopsBoost
        sta     Fuel
        ret
StopsBoost:
        mov     a,m
        mvi     m,0
        lxi     h,PlayerXM
        dcr     a
        jz      HalfSpeed
        lxi     h,PlayerYM
        dcr     a
        rnz
; Half of the speed at HL, towards 0. C is kept.
HalfSpeed:
        mov     e,m
        inx     h
        mov     d,m
        mov     a,d
        ora     a
        jp      HalvesIt
        inx     d
HalvesIt:
        mov     a,d
        ral
        mov     a,d
        rar
        mov     d,a
        mov     a,e
        rar
        mov     m,d
        dcx     h
        mov     m,a
        ret

PushAcross:
        lda     Touching
        ani     WALLLEFT+WALLRIGHT
        jz      NoClimb
        lxi     h,-WALLCLIMB
        shld    PlayerYM
NoClimb:
        lda     Facing
        ora     a
        lxi     d,BOOSTPUSH
        jz      PushesRight
        lxi     d,-BOOSTPUSH
PushesRight:
        lhld    PlayerXM
        dad     d
        shld    PlayerXM
        lxi     h,0
        jmp     Gravity

; Z, or MyX and MyY = where something comes out of it in this frame, on the other side of him, and DE = its speeds.
BlowsOut:
        lda     FrameCount
        rar
        sbb     a
        lxi     h,Boosts
        ana     m
        rz
        lhld    SelfY
        shld    MyY
        lhld    SelfX
        shld    MyX
        cpi     ACROSS
        jnz     BlowsAlong
        lxi     d,EXHAUSTFALLS
        lda     Facing
        ora     a
        jnz     BlowsRight
        lxi     d,-EXHAUSTFALLS&$ff
        lxi     b,-EXHAUSTAT
        jmp     BlowsLeft
BlowsRight:
        lxi     b,EXHAUSTAT
BlowsLeft:
        dad     b
        shld    MyX
        jmp     ItBlows
BlowsAlong:
        lhld    SelfY
        lxi     b,EXHAUSTAT
        lxi     d,EXHAUSTFALLS*256
        cpi     DOWNWARDS
        jnz     BlowsDown
        lxi     b,-EXHAUSTAT
        lxi     d,-EXHAUSTFALLS*256
BlowsDown:
        dad     b
        shld    MyY
ItBlows:
        ori     1
        ret
        .el
Booster:
        lda     Touching
        ani     STANDING
        jz      BoosterFlies
        mvi     a,FLAGITEM18
        call    TestFlag
        jz      NoFuel
        mvi     a,FULLFUEL
NoFuel:
        sta     Fuel
        xra     a
        sta     Boosts
        ret
BoosterFlies:
        lxi     h,Boosts
        lda     Keys
        ani     JUMP
        jz      StopsBoost
        lda     Fuel
        ora     a
        jz      StopsBoost
        xchg
        lxi     h,Pressed
        mov     a,m
        ani     JUMP
        xchg
        jz      BoostsOn
        mvi     m,1
        xchg
        xra     m
        mov     m,a              ; one flight for one press
        lhld    PlayerYM         ; from more than $100 down it halves his fall
        dcx     h
        mov     a,h
        dcr     a
        cpi     7
        jnc     BoostsOn
        lhld    PlayerYM
        xra     a
        mov     a,h
        rar
        mov     h,a
        mov     a,l
        rar
        mov     l,a
        shld    PlayerYM
BoostsOn:
        lda     Boosts
        ora     a
        rz
        lxi     h,Fuel
        dcr     m
        ret
StopsBoost:
        mvi     m,0
        ret
        .fi
        .fi
