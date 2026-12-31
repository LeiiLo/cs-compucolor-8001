; The Sanctuary, chapter 11: Butes, the rock that comes down in its hall, Curly on his back, and the clock.
; Times are the original's ticks, 3.2 in a frame, and speeds eighths of its pixels in a frame.
DEMONWORTH .eq  19               ; the pieces of a capsule, see enemies.inc
WAKESAT .eq     17*2+1           ; how near a Bute wakes, see ButesWake: or half a tile more, as he goes that far in a frame
WAKESNEARER .eq 5                ; in 11B he comes over a seam so much nearer

        .do     DEPTHS
; Everything trembles there.
IslandFalls:
        call    ClockGoes
        lxi     h,Shake
        mov     a,m
        ora     a
        rnz
        mvi     m,2
        ret
        .fi
        .do     DESCENT
; Everything trembles there. In the hall a block comes down every 9 to 24 ticks, up to 14 tiles to either side of a place that is 4 to his right, but not all the way to
; either end. What sleeps there wakes. BlocksIn is 0 until the first is on its way.
BLOCKEVERY .eq  25
BLOCKSABOVE .eq 14*2             ; everything here in half tiles
BLOCKSMIN .eq   26*2
BLOCKSMAX .eq   150*2
IslandFalls:
        call    ClockGoes
        lxi     h,Shake
        mov     a,m
        ora     a
        jnz     Trembles
        mvi     m,2
Trembles:
        lda     Stage
        cpi     STAGEHELL2
        lxi     h,BlocksIn
        jnc     InHall
        mvi     m,0
        ret
InHall:
        lda     TicksNow
        add     m
        mov     m,a
        cpi     BLOCKEVERY
        rc
        push    h
        call    Random
        pop     h
        ani     15
        inr     a                ; 0 is before the first
        mov     m,a
        lda     SelfX+1
        adi     4*2
        mov     c,a
        lda     MapFrom2         ; the hall's second piece ends where the hall does, and its first begins there
        ora     a
        mov     a,c
        jnz     NearItsEnd
        cpi     BLOCKSMIN
        jnc     NotTooFar
        mvi     a,BLOCKSMIN
        jmp     NotTooFar
NearItsEnd:
        cpi     BLOCKSMAX-132    ; columns 66 to 160
        jc      NotTooFar
        mvi     a,BLOCKSMAX-132
NotTooFar:
        sui     28
        mov     e,a
AnyPlace:
        push    d
        call    Random
        pop     d
        ani     31
        cpi     29
        jnc     AnyPlace
        add     a
        add     e
        mov     h,a
        lda     MapWidth
        add     a
        dcr     a
        cmp     h
        rc                       ; it is on the other piece, and he does not see that far
        lda     SelfX
        mov     l,a
        shld    MyX
        lhld    SelfY
        lxi     d,-BLOCKSABOVE*256
        dad     d
        shld    MyY
        call    Random
        rrc
        mvi     b,KIND279
        jc      BlockIsBig
        mvi     b,KIND1279
BlockIsBig:
        lxi     d,0
        jmp     SendStored

; A Bute sleeps, and is not to be seen, until he is 17 tiles away on the side that it looks to. While they sleep they have no turn: this looks at all of them.
; Then it flies at him from wherever it is.
; A dozen can be awake, and a turn like those of other things takes 2 ms. So one that has nothing near it, neither him nor a tile, is moved here, and has no other.
QUICK   .eq     $3f              ; its act then
QUICKNEAR .eq   3                ; half tiles
ButesWake:
        lda     Stage
        cpi     STAGEHELL2
        rc
        call    WhatItGains
        mov     a,c
        sta     ButeGain
        mvi     a,KIND309
        call    FindKind
        inx     h
        inx     h
        lda     FrameCount
        ani     1
        add     m
        sta     ButePicture
        lxi     h,Things
        mvi     b,MOSTTHINGS
        mvi     c,KIND309
NextSleeper:
        mov     a,m
        cmp     c
        jz      IsOneAwake
SleepsOn:
        lxi     d,THINGSIZE
        dad     d
        dcr     b
        jnz     NextSleeper
        ret
IsOneAwake:
        push    h
        lxi     d,THINGACT
        dad     d
        mov     a,m
        ora     a
        jnz     FliesOn
        push    h
        lxi     d,THINGBITS-THINGACT
        dad     d
        mov     a,m
        ani     FACESRIGHT
        dcx     h
        dcx     h
        dcx     h                ; its column
        lda     SelfX+1
        jnz     LooksThatWay
        sub     m
        cma
        inr     a
        jmp     KnowHowFar
LooksThatWay:
        sub     m
KnowHowFar:
        pop     h
        sui     WAKESAT
        cpi     2
        jc      FliesOn
AwakeAlready:
        pop     h
        jmp     SleepsOn
FliesOn:
        push    b
        mvi     m,1              ; if anything is near it
        lxi     d,THINGBITS-THINGACT
        dad     d
        mov     a,m
        ori     BUSY
        mov     m,a
        lxi     d,THINGSHOCK-THINGBITS
        dad     d
        mov     a,m
        ora     a
        jnz     NotQuick
        lxi     d,THINGX-THINGSHOCK
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        inx     h
        mov     c,m
        inx     h
        mov     b,m              ; HL at THINGY+1, DE = X, BC = Y
        lda     SelfX+1
        sub     d
        adi     QUICKNEAR
        cpi     2*QUICKNEAR+1
        jnc     NotAtHim
        lda     SelfY+1
        sub     b
        adi     QUICKNEAR
        cpi     2*QUICKNEAR+1
        jc      NotQuick
NotAtHim:
        push    h
        xchg
        shld    MyX
        mov     h,b
        mov     l,c
        shld    MyY
        xchg
        lxi     d,THINGYM-1-THINGY-1
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        xchg
        shld    MyXM             ; and MyYM
        lda     ButeGain
        mov     c,a
        lhld    SelfX
        xchg
        lhld    MyX
        call    Subtract         ; carry if he is further right
        sbb     a
        sta     ButeLooks
        ora     a
        lxi     h,MyXM
        call    ButeGains
        lhld    SelfY
        xchg
        lhld    MyY
        call    Subtract
        sbb     a
        ora     a
        lxi     h,MyYM
        call    ButeGains
        mov     a,m
        call    ToPlace
        xchg
        lhld    MyY
        dad     d
        shld    MyY
        lxi     d,8*32-1+256     ; its lowest row
        push    h
        dad     d
        mov     a,h
        rrc
        ani     $7f
        mov     c,a
        pop     h
        lxi     d,-7*32+256      ; and its highest
        dad     d
        mov     a,h
        rrc
        ani     $7f
        mov     b,a
        push    b
        lda     MyXM
        call    ToPlace
        xchg
        lhld    MyX
        dad     d
        shld    MyX
        lxi     d,-6*32+256      ; its first column, and its last
        dad     d
        mov     b,h
        lxi     d,12*32-1
        dad     d
        mov     a,h
        ora     a                ; columns go up to 93, half tiles to 187
        rar
        mov     h,a
        mov     a,b
        ora     a
        rar
        mov     l,a
        pop     b                ; B, C = its rows
        mov     a,b              ; nearly always it is all air where it flies
        cpi     AIRTOP
        jc      LooksCloser
        mov     a,l
        cpi     HALLWIDE-1
        jnc     LooksCloser
        push    h
        push    b
        mov     b,h
        mov     c,l
        lda     MapFrom2
        cma
        inr     a                ; the piece's first column
        mov     l,a
        mvi     h,0
        lxi     d,AirTo
        dad     d
        mvi     d,0
        mov     e,c
        push    h
        dad     d
        mov     a,m
        pop     h
        mov     e,b
        dad     d
        cmp     m
        jc      IsTheLess
        mov     a,m
IsTheLess:
        pop     b
        pop     h
        cmp     c
        jnc     AllIsAir
LooksCloser:
        shld    ButeSides
        mov     a,b
        push    b
        mov     c,a
        call    AreFree
        pop     b
        jnz     NearATile
        mov     a,b
        cmp     c
        cnz     AreFree
        jnz     NearATile
AllIsAir:
        pop     h
        lda     MyY+1
        mov     m,a
        dcx     h
        lda     MyY
        mov     m,a
        dcx     h
        lda     MyX+1
        mov     m,a
        dcx     h
        lda     MyX
        mov     m,a
        lxi     d,THINGBITS-THINGX
        dad     d
        lda     ButeLooks
        ani     FACESRIGHT
        mov     e,a
        mov     a,m
        ani     $ff-UNTOUCHED-FACESRIGHT-BUSY-HARMS
        ora     e
        mov     m,a
        inx     h
        inx     h
        lda     ButePicture
        mov     m,a
        inx     h
        mvi     m,QUICK
        inx     h
        inx     h
        lda     MyXM
        mov     m,a
        inx     h
        lda     MyYM
        mov     m,a
        lda     MyX+1
        mov     e,a
        lda     SelfX+1
        sub     e
        adi     SHOTSGO
        cpi     2*SHOTSGO+1
        jnc     NotQuick
        lxi     d,THINGX+1-THINGYM
        dad     d
        xchg
        lhld    TargetEnd
        mov     m,e
        inx     h
        mov     m,d
        inx     h
        shld    TargetEnd
        lxi     h,TargetCount
        inr     m
        jmp     NotQuick
NearATile:
        pop     h
NotQuick:
        pop     b
        jmp     AwakeAlready
HALLWIDE .eq    94               ; the columns of a piece of it
SHOTSGO .eq     2*13             ; half tiles, a tile more than the view is wide
; Z if both its sides are in the air in row C.
AreFree:
        lhld    ButeSides
        mov     b,l
        push    h
        call    AttrAt
        pop     h
        ora     a
        rnz
        mov     a,h
        cmp     b
        rz
        mov     b,h
        call    AttrAt
        ora     a
        ret

        .fi

        .do     HALL
; 0: it sleeps, 1: it flies. It goes 1/32 of a pixel a tick faster towards him in each, across and down, and what is hard throws it back.
ActBute:
        lda     MyAct
        ora     a
        lxi     h,MyBits
        jnz     ButeFlies
        .do     DEPTHS           ; there are only a few, and each looks out for him itself
        lda     MyBits
        ani     FACESRIGHT
        mov     b,a
        lxi     h,MyX+1
        lda     SelfX+1
        sub     m
        inr     b
        dcr     b
        jnz     KnowHowFar
        cma
        inr     a
KnowHowFar:
        sui     WAKESAT-WAKESNEARER
        cpi     WAKESNEARER+2
        mvi     a,1
        sta     MyAct
        lxi     h,MyBits
        jc      ButeFlies
        xra     a
        sta     MyAct
        .fi
        sta     MyPicture
        mov     a,m
        .do     DEPTHS
        ani     $ff-HARMS
        .el
        ani     $ff-HARMS-BUSY   ; it needs no more turns
        .fi
        ori     UNTOUCHED
        mov     m,a
        ret
ButeFlies:
        mov     a,m
        ani     $ff-UNTOUCHED
        ori     HARMS
        mov     m,a
        call    FaceHim
        call    WhatItGains
        >WHICHWAY
        lxi     h,MyXM
        call    ButeGains
        push    b
        lhld    SelfY
        xchg
        lhld    MyY
        call    Subtract
        pop     b
        mov     a,h
        ral
        sbb     a
        ora     a                ; NZ if he is further down
        lxi     h,MyYM
        call    ButeGains
        mov     a,m
        push    psw
        call    MoveMe
        pop     b                ; B = how fast it went down
        mov     c,a
        ani     WALL
        jz      NoWallAhead
        lxi     h,MyXM
        mov     a,m
        cma
        inr     a
        mov     m,a
NoWallAhead:
        mov     a,c
        ani     FLOOR+CEILING
        jz      ButeShows
        mov     a,b
        cma
        inr     a
        sta     MyYM
ButeShows:
        lda     FrameCount
        ani     1
        jmp     ShowPicture
WhatItGains:
        lda     FrameCount
        ani     7
        cpi     5
        lda     TicksNow
        sbi     0
        mov     c,a              ; 2.6
        ret
; The speed at HL grows by C, or less by C with Z. HL and C are kept.
ButeGains:
        mov     a,c
        jnz     GainsOnward
        cma
        inr     a
GainsOnward:
        add     m
        jm      GainsBack
        cpi     TOPFALL
        jc      HasGained
        mvi     a,TOPFALL
        jmp     HasGained
GainsBack:
        cpi     -TOPFALL&$ff
        jnc     HasGained
        mvi     a,-TOPFALL&$ff
HasGained:
        mov     m,a
        ret

; What is left of it falls, away from where it looked, and lies there for 50 ticks.
ButeFalls:
        call    OriginOf         ; it is Taken, but no seam notes any more that it has stayed behind: it would live again
        mvi     m,0
        mvi     a,KIND316
        call    BecomeKind
        mvi     a,-26&$ff
        sta     MyYM
        >WHICHWAY
        mvi     a,13
        jz      FallsThere
        mvi     a,-13&$ff
FallsThere:
        sta     MyXM
        mvi     a,SND50
        ret
ActButeDies:
        lda     MyAct
        ora     a
        jnz     LiesThere
        call    ShowPicture
        mvi     c,5
        >FALLSTO
        rz
        mvi     a,1
        sta     MyAct
        ret
LiesThere:
        mvi     a,1
        call    ShowPicture
        mvi     c,5
        call    FallMe
        lxi     h,MyXM           ; a third less in each frame
        mov     a,m
        call    Quarter
        cma
        inr     a
        add     m
        mov     m,a
        mvi     c,51
        call    TicksGo
        rc
        jmp     LeaveNow         ; what it is worth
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

; MyTimer goes on by the ticks of this frame. No carry if that made C of them, which are taken away.
TicksGo:
        lxi     h,MyTimer
        lda     TicksNow
        add     m
        mov     m,a
        sub     c
        rc
        mov     m,a
        ret

        .do     HALL
; Its number says how much energy it holds: see LeaveWorth.
ActCapsule:
        lda     FrameCount
        rrc
        ani     1
        jmp     ShowPicture

        .fi
; Carry if the thing whose THINGX+1 HL points to goes on however far it is from him: smoke, lines, blocks, Curly on his back and who flies at him.
        .do     HALL
GoesOnFar:
        push    h
        dcx     h
        dcx     h
        dcx     h
        mov     a,m
        pop     h
        cpi     KIND4
        stc
        rz
        cpi     KIND46
        stc
        rz
        cpi     KIND259
        stc
        rz
        .do     DESCENT
        cpi     KIND279
        stc
        rz
        cpi     KIND1279
        stc
        rz
        .fi
        .do     DEPTHS
        cpi     KIND320
        stc
        rz
        cpi     KIND323
        stc
        rz
        cpi     KIND1322         ; the Press fights whoever stands in his hall's furthest corner
        stc
        rz
        cpi     KIND325
        stc
        rz
        .fi
        cpi     KIND309
        .do     DEPTHS
        jz      IsButeUp
        cpi     KIND322          ; one that is lit bursts, however far he has gone
        jz      IsButeAwake
        cpi     KIND324          ; and the holes are far from what opens them
        .fi
        jz      IsButeAwake
        ora     a
        ret
        .do     DEPTHS
; One that sleeps has its turn where he is as far away as it wakes, on either side: it looks for itself.
IsButeUp:
        lda     SelfX+1
        sub     m
        jp      IsBesideIt
        cma
        inr     a
IsBesideIt:
        sui     WAKESAT-WAKESNEARER
        cpi     WAKESNEARER+2
        rc
        .fi
IsButeAwake:
        push    h
        push    d
        lxi     d,THINGACT-THINGX-1
        dad     d
        mov     a,m
        pop     d
        pop     h
        ora     a
        rz
        stc
        ret
        .el
        .do     ORB              ; see UpdateNext
        .el             ; everything in these small rooms
GoesOnFar:
        stc
        ret
        .fi
        .fi

; The 290 Counter: tenths of a second, while no event runs, up to 100 minutes.
CLOCKMOST .eq   60000
        .do     HALL
        .el
IslandFalls:
        .fi
ClockGoes:
        lda     ScriptOn
        ora     a
        rnz
        mvi     a,FLAGITEM22
        call    TestFlag
        rz
        lxi     h,ClockPart
        lda     TicksNow
        add     m
        mov     m,a
        sui     5                ; it is never more than 8
        rc
        mov     m,a
        lhld    Clock
        lxi     d,-CLOCKMOST
        dad     d
        rc
        lhld    Clock
        inx     h
        shld    Clock
        ret

        .do     DESCENT
        .in     game/rope.inc
        .fi
