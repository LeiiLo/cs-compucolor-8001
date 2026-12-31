; The Main Artery, chapter 6's end: Ironhead, his fish, what he spits, and the blocks that the current carries. Whole tiles count from where
; our map of it begins, which is column 12.
IRONRUNS .eq    1                ; acts. 0: he is away. 2 is what the last script says
IRONDIES .eq    2
IRONAWAY .eq    16               ; frames
IRONFAST .eq    26               ; up and down, and what comes with chance
IRONMOST .eq    120              ; across: no more fits
IRONLEFT .eq    3*2              ; half tiles: where he comes from
IRONRIGHT .eq   33*2
IRONTURNS .eq   5*2
IRONSPITS .eq   94               ; frames, and 3 and 6 later
IRONGOES .eq    205              ; the units of a place: 2 pixels a tick
FIRSTROW .eq    2
ROWSFOR .eq     12
IRONFLAGS .eq   KINDSIZE*KIND1400+KINDFLAGS+KindTable

ActIron:
        xra     a
        call    ShowPicture
        lda     MyAct
        cpi     IRONRUNS
        jz      HeSwims
        jnc     HeIsBeaten
; He waits where he has gone to, and sends fish.
        call    HeHides
        mvi     b,IRONAWAY
        call    MyTime
        jnc     IronBegins
        ani     7
        cpi     7
        rz
        call    StoreMe
        call    Random
        ani     3
        adi     IRONLEFT/2
        add     a
        mov     h,a
        mvi     l,0
        shld    MyX
        call    AnyRow
        call    AnySpeed
        mov     d,a
        mvi     e,FISHFAST
        mvi     b,KIND197
        jmp     SendStored
IronBegins:
        mvi     l,IRONRUNS
        mvi     h,0
        shld    MyAct            ; and MyTimer
        mvi     c,SHOOTABLE
        call    IronCan
        call    AnyRow
        mvi     b,IRONRIGHT
        lda     MyBits
        ani     FACESRIGHT
        jz      IronComes
        lhld    SelfY
        shld    MyY
        mvi     b,IRONLEFT
IronComes:
        mov     h,b
        mvi     l,0
        shld    MyX
        shld    IronToX
        lhld    MyY
        shld    IronToY
        call    AnySpeed
        sta     MyXM
        call    AnySpeed
        sta     MyYM
; He swims after a place that runs before him.
HeSwims:
        call    ShowBoss
        lda     MyBits
        ani     FACESRIGHT
        lxi     d,IRONGOES
        jnz     IronLeads
        lhld    IronToY
        xchg
        lhld    SelfY
        call    Subtract         ; carry: he is above it
        lxi     h,-IRONGOES/2
        jc      IronFollows
        lxi     h,IRONGOES/2
IronFollows:
        dad     d
        shld    IronToY
        lxi     d,-IRONGOES/2
IronLeads:
        lhld    IronToX
        dad     d
        shld    IronToX
        lxi     h,MyX
        lxi     d,IronToX
        mvi     b,IRONMOST
        lda     MyXM
        call    SwimsTo
        sta     MyXM
        lxi     h,MyY
        lxi     d,IronToY
        mvi     b,IRONFAST
        lda     MyYM
        call    SwimsTo
        sta     MyYM
        call    Drift
        lxi     h,MyTimer
        inr     m
        lda     MyBits
        ani     FACESRIGHT
        lda     MyX+1
        jnz     IronIsRight
        cpi     IRONTURNS
        jc      HeTurnsBack
        mov     a,m
        cpi     IRONSPITS
        jz      HeSpits
        cpi     IRONSPITS+3
        jz      HeSpits
        cpi     IRONSPITS+6
        rnz
HeSpits:
        mvi     a,SND39
        call    StoreMe
        lhld    MyX
        lxi     d,10*32
        dad     d
        shld    MyX
        lhld    MyY
        lxi     d,32
        dad     d
        shld    MyY
        call    Random
        ani     3
        cma                      ; -1 to -4
        inr     a
        call    TimesFast
        mov     c,a
SpitsDown:
        push    b
        call    Random
        pop     b
        ani     7
        sui     3
        cpi     4
        jz      SpitsDown
        call    TimesFast
        mov     d,a
        mov     e,c
        mvi     b,KIND198
        jmp     SendStored
IronIsRight:
        lhld    MyX              ; the view shows more of the side that he comes from: here he does not shoot, and is seen too late
        shld    RivalX
        cpi     IRONRIGHT
        rc
        xra     a
        jmp     IronLeaves
HeTurnsBack:
        mvi     a,1
IronLeaves:
        call    FaceRight
        lxi     h,0
        shld    MyAct            ; and MyTimer
HeHides:
        mvi     c,0
; From now on he is SHOOTABLE, or not: C.
IronCan:
        lxi     h,IRONFLAGS
        mov     a,m
        ani     -SHOOTABLE-1&$ff
        ora     c
        mov     m,a
        ret

; Beaten: all that he brought goes, and he drifts away, shaking.
HeIsBeaten:
        cpi     IRONDIES
        jnz     IronDrifts
        lxi     h,IRONDIES+1
        shld    MyAct
        call    HeHides
        call    ShakeHouse
        lxi     h,Things
        mvi     b,MOSTTHINGS
NextBrought:
        mov     a,m
        cpi     KIND197
        jz      IsBrought
        cpi     KIND271
        jz      IsBrought
        cpi     KIND272
        jnz     NotBrought
IsBrought:
        mvi     m,0
        push    h
        lxi     d,THINGPICTURE
        dad     d
        mvi     m,0
        pop     h
NotBrought:
        lxi     d,THINGSIZE
        dad     d
        dcr     b
        jnz     NextBrought
IronDrifts:
        lda     FrameCount
        rrc
        lxi     d,-IRONGOES/2-32
        jnc     IronShakes
        lxi     d,-IRONGOES/2+32
IronShakes:
        lhld    MyX
        mov     a,h
        cpi     2
        rc
        dad     d
        shld    MyX
        lda     FrameCount
        ani     3
        rnz
        jmp     SmokeHere

        .in     game/smoke.inc

; A = the speed A, at most B, after a frame in which it grows by 1.28 towards the place at DE from that at HL.
SwimsTo:
        push    psw
        ldax    d
        mov     c,a
        mov     a,m
        sub     c
        inx     h
        inx     d
        ldax    d
        mov     c,a
        mov     a,m
        sbb     c
        ral                      ; carry: it is before that
        mvi     c,1
        jc      SwimsOn
        mvi     c,-1&$ff
SwimsOn:
        lda     FrameCount
        ani     31
        cpi     1
        jz      SwimsMore
        ani     3
        jnz     SwimsSo
SwimsMore:
        mov     a,c
        add     a
        mov     c,a
SwimsSo:
        pop     psw
        jmp     Quicken
; MyY = the middle of any row that he and his fish come from.
AnyRow:
        call    Random
        ani     15
        cpi     ROWSFOR
        jnc     AnyRow
        adi     FIRSTROW
        add     a
        mov     h,a
        mvi     l,0
        shld    MyY
        ret
; A = any speed of up to IRONFAST, to either side.
AnySpeed:
        call    Random
        ani     63
        cpi     2*IRONFAST
        jnc     AnySpeed
        sui     IRONFAST-1
        ret
; A = A pixels a tick as a speed, which has a sign.
TimesFast:
        mov     b,a
        add     a
        add     b
        add     a
        add     a
        add     b
        add     a                ; 26 times
        ret

; A fish: it shoots out to the right, and comes back.
FISHFAST .eq    103
FISHTOP .eq     3                ; half tiles
FISHBOTTOM .eq  28
HERELEFT .eq    4                ; what is so far to the left is gone
ActFish:
        mvi     c,-2&$ff
        lda     FrameCount
        ani     15
        jnz     FishSlows
        inr     c
FishSlows:
        lda     MyXM
        mvi     b,IRONMOST
        call    Quicken
        sta     MyXM
        rlc
        ani     1
        call    ShowPicture
        lda     MyY+1
        cpi     FISHTOP
        mvi     b,IRONFAST
        jc      FishTurns
        cpi     FISHBOTTOM
        jc      ActCarried
        mvi     b,-IRONFAST&$ff
FishTurns:
        mov     a,b
        sta     MyYM
ActCarried:
        call    PeekKeys         ; there are so many
        call    Drift
        lda     MyX+1
        cpi     HERELEFT
        rnc
        jmp     RemoveMe

; What he spits: it flies for 20 ticks, and then to the right, faster and faster.
SPITFLIES .eq   7                ; frames
SPITLASTS .eq   38
ActBeam:
        xra     a
        call    ShowPicture
        mvi     b,SPITLASTS
        call    MyTime
        jnc     RemoveMe
        cpi     SPITFLIES
        jc      Drift
        lxi     h,0
        jz      SpitStops
        lda     MyXM
        mvi     c,5
        mvi     b,IRONMOST
        call    Quicken
        mov     l,a
SpitStops:
        mvi     h,0
        shld    MyXM             ; and MyYM
        jmp     Drift

; A block that the current carries.
ActDrifts:
        xra     a
        call    ShowPicture
        lxi     h,MyYM
        lda     MyY+1
        cpi     2
        mov     a,m
        jnc     BlockIsLow
        ora     a
        jm      BlockTurns
BlockIsLow:
        lda     MyY+1
        cpi     28
        mov     a,m
        jc      ActCarried
        ora     a
        jm      ActCarried
BlockTurns:
        cma
        inr     a
        mov     m,a
        jmp     ActCarried
; Where they come from: each up to 200 ticks after the one before.
ActLetsGo:
        lxi     h,MyCount
        mov     a,m
        ora     a
        jz      NewWait
        dcr     m
        rnz
        call    Random
        ani     63
        inr     a
        sta     MyCount
        call    StoreMe
        call    Random
        ani     63
        sui     32
        mov     l,a
        ral
        sbb     a
        mov     h,a
        dad     h
        dad     h
        dad     h
        dad     h
        dad     h                ; pixels
        xchg
        lhld    MyY
        dad     d
        shld    MyY
        call    AnySpeed
        mov     d,a
BlockPace:
        call    Random
        ani     31
        cpi     IRONFAST
        jnc     BlockPace
        cma                      ; from here to twice as fast
        sui     IRONFAST-1
        mov     e,a
        mvi     b,KIND271
        jmp     SendStored
NewWait:
        call    Random
        ani     63
        inr     a
        sta     MyCount
        ret

; The Alien Medal's, that nobody sees: it is there until something hurts him.
ActUnhurt:
        lda     MyAct
        ora     a
        rnz
        lda     SafeTime
        ora     a
        rz
        jmp     RemoveMe

; The Waterway. The current of a tile he is within 6 pixels of drives him in the next tick, as he does himself with his keys. Its bits in Slopes:
FLOWSLEFT .eq   $10
FLOWSUP .eq     $20
FLOWSRIGHT .eq  $40
FLOWSDOWN .eq   $80
FLOWACROSS .eq  $88
FLOWUP  .eq     $80
FLOWDOWN .eq    $55
RUSHES  .eq     28               ; pixels that the view is ahead there
; Tile $a0 to $a3, for that way. It is water, too. C as for HitTile.
HitFlow:
        lda     FarX+1
        cpi     $16
        jnc     HitWater
        lda     FarY+1
        cpi     $1c
        jnc     HitWater
        lda     Kind
        ani     3
        mov     b,a
        inr     b
        mvi     a,FLOWSLEFT/2
FlowBit:
        rlc
        dcr     b
        jnz     FlowBit
        lxi     h,Slopes
        ora     m
        mov     m,a
        jmp     HitWater
; NZ, and HL = what pulls him down, if there is one that goes up. Neither the Booster nor his key slow the fall there.
Drifts:
        lda     Slopes
        ani     FLOWSLEFT+FLOWSUP+FLOWSRIGHT+FLOWSDOWN
        rz
        push    b
        mov     b,a
        lxi     d,PlayerXM
        ani     FLOWSLEFT
        lxi     h,-FLOWACROSS
        cnz     Drives
        mov     a,b
        ani     FLOWSRIGHT
        lxi     h,FLOWACROSS
        cnz     Drives
        lxi     d,PlayerYM
        mov     a,b
        ani     FLOWSDOWN
        lxi     h,FLOWDOWN
        cnz     Drives
        mov     a,b
        ani     FLOWSUP
        lxi     h,-FLOWUP
        cnz     Drives
        mov     a,b
        pop     b
        ani     FLOWSUP
        lhld    FallPull
        ret
; Add HL to the speed at DE.
Drives:
        ldax    d
        add     l
        stax    d
        inx     d
        ldax    d
        adc     h
        stax    d
        dcx     d
        ret
; HL = the most that he goes: in a current as much as in air.
MostSpeed:
        lhld    TopSpeed
        lda     Slopes
        ani     FLOWSLEFT+FLOWSUP+FLOWSRIGHT+FLOWSDOWN
        rz
        lxi     h,$5ff
        ret

; The Artery. Z: he is in it.
IsSwimming:
        lda     Stage
        cpi     STAGESTREAM
        ret
; There he swims by all four keys, and nothing pulls him down.
SWIMPUSH .eq    $100
SWIMBRAKE .eq   $80
SWIMFAST .eq    $400
SWIMSLANT .eq   780              ; with keys of both kinds
Swims:
        lda     Keys
        ani     LEFT+RIGHT
        lxi     b,SWIMFAST
        jz      NoSlant
        lda     Keys
        ani     UP+DOWN
        jz      NoSlant
        lxi     b,SWIMSLANT
NoSlant:
        lda     Keys
        lxi     h,PlayerYM
        lxi     d,OffsetY
        rlc
        rlc
        push    b
        call    SwimsAlong
        pop     b
        lda     Keys
        lxi     h,PlayerXM
        lxi     d,OffsetX
        rrc
        rrc
        rrc
        rrc
        call    SwimsAlong
        jmp     HitMap
; Along one side: A's bit 0 is for less, bit 1 for more. HL = the speed, DE = the offset, BC = the most.
SwimsAlong:
        push    d
        push    b
        push    h
        mov     e,m
        inx     h
        mov     d,m
        xchg
        ani     3
        jz      SwimBrakes
        lxi     d,-SWIMPUSH
        rar
        jnc     SwimMore
        dad     d
SwimMore:
        ani     1
        jz      SwimOn
        lxi     d,SWIMPUSH
        dad     d
        jmp     SwimOn
SwimBrakes:
        mov     a,h
        ora     a
        lxi     d,SWIMBRAKE
        push    psw
        cm      Negate
        call    Subtract
        jnc     SwimSlower
        lxi     h,0
SwimSlower:
        pop     psw
        cm      Negate
SwimOn:
        xthl
        mov     b,h              ; where the speed is
        mov     c,l
        pop     h
        pop     d
        push    b
        call    Limit
        xchg
        pop     h
        mov     m,e
        inx     h
        mov     m,d
        pop     h
        mov     a,m
        add     e
        mov     m,a
        inx     h
        mov     a,m
        adc     d
        mov     m,a
        cpi     $20
        rc
        jmp     Carry

RanBy   .db     0                ; dots, in the file as the pictures are: whoever calls the program again finds both as they were
; Once a frame: the Artery's rock runs by by 3 dots. In other rooms it goes on until it is where it was. Z: he is in the Artery.
ROCKBY .eq    3
RockRuns:
        call    IsSwimming
        lxi     h,RanBy
        jz      RockMoves
        mov     a,m
        ani     7
        cnz     RockMoves
        ori     1
        ret
RockMoves:
        mov     a,m
        adi     ROCKBY
        mov     m,a
        lxi     h,8*TILEROCKABOVE+LOAD
        call    RockTurns
        lxi     h,8*TILEROCKBELOW+LOAD
RockTurns:
        mvi     c,ROCKBY
RockByOne:
        push    h
        mov     d,m
        mvi     b,7
RockDot:
        inx     h
        mov     a,m
        dcx     h
        mov     m,a
        inx     h
        dcr     b
        jnz     RockDot
        mov     m,d
        pop     h
        dcr     c
        jnz     RockByOne
        ret                      ; Z
