; The ride up the shaft on Momorin's rocket, and the presses in its walls. What is hard on all sides is listed here in each frame, and after each
; of his ticks, 50 a second, it goes on and holds him up, stops him, or pushes him aside, by the original's rules.
MOSTSOLIDS .eq  11               ; the rocket, and five rows of presses on both sides

        .in     game/listsolid.inc
; The rocket's switch works while it rests, act 0 or 1. 10: it was switched on, 13: it flies, 15: its fuel is spent.
RIDEGAINS  .eq     8                ; a tick, as fast as it falls
THRUSTLASTS .eq  450              ; ticks
RIDEFAST .eq    $5FF
RIDETOP .eq     2496             ; as MyY: 4 rows and 7 eighths. There the shaft is too narrow for it
        .do     SHAFTED
ActRocket:
        lda     MyAct
        lxi     h,MyBits
        cpi     10
        jz      RocketStarts
        jnc     RocketFlies
        mov     a,m
        ori     RUNSONDOWN
        mov     m,a
        xra     a
RocketIsHere:
        call    ShowPicture
        jmp     ListSolid
RocketStarts:
        mov     a,m
        ani     $ff-RUNSONDOWN
        mov     m,a
        mvi     a,13
        sta     MyAct
        lhld    MyY
        shld    RideFloor
        lxi     h,0
        shld    RideYM
        shld    RideWait
        xra     a
        sta     RideLow
        call    PuffsOut
        jmp     Thrusts
RocketFlies:
        cpi     13
        lda     RideYM+1
        jz      Thrusts
        ral
        jnc     NoThrust         ; it falls
Thrusts:
        lda     FrameCount
        rrc
        jc      NoThrust
        rrc
        lxi     d,10*32          ; at its two sides in turn
        jc      ThrustsRight
        lxi     d,-10*32
ThrustsRight:
        push    d
        call    StoreMe
        pop     d
        lhld    MyX
        dad     d
        shld    MyX
        lhld    MyY
        lxi     d,8*32
        dad     d
        shld    MyY
        lxi     d,30*256
        mvi     b,KIND4
        call    SendStored
        mvi     a,SND34
NoThrust:
        mvi     a,1
        jmp     RocketIsHere

PuffsOut:
        call    SmokeHere
        call    SmokeHere
        mvi     a,SND12
        ret
        .fi

; A press. Act 0 or 1: it watches, 10: it darts out, 20: it stays, 30: it goes back. Of its count bit 0: it has just come out, bit 1: it was listed.
; There are up to 18 in the view, so they do all in their slots, without Me. UpdateThings comes here with that in HL.
SHUTROWS .eq   4                ; half tiles: so far above and below him all of them are listed
PRESSOUT .eq    8                ; ticks, 6 pixels each
PRESSSTAYS .eq  51
PRESSBACK .eq   12               ; 4 pixels each
PRESSHARM .eq   127
THINGCOUNT .eq  14
        .do     SHAFTED
ShutsTurn:
        shld    Slot
        shld    SolidAt
        lxi     d,THINGY+1
        dad     d
        lda     SelfY+1
        sub     m
        adi     SHUTROWS
        cpi     2*SHUTROWS+1
        jc      ShutsNear
        lxi     d,THINGACT-THINGY-1
        dad     d
        mov     a,m
        cpi     10
        jc      TooFar
        lxi     d,THINGCOUNT-THINGACT
        dad     d
        mov     a,m
        mvi     m,0
        push    psw
        ani     2                ; if it was listed it has gone on in this frame
        cz      ShutsGoOn
        jmp     ShutsBurst
ShutsNear:
        lxi     d,THINGCOUNT-THINGY-1
        dad     d
        mov     a,m
        mvi     m,2
        push    psw
        call    ListSolid
ShutsBurst:
        pop     psw
        rrc
        jnc     StaysForShots
        call    LoadMe
        call    PuffsOut
        jmp     StaysForShots
ShutsGoOn:
        lda     TicksNow
        ora     a
        rz
        mov     b,a
ShutGoesOn:
        push    b
        call    ShutGoes
        pop     b
        dcr     b
        jnz     ShutGoesOn
ActShuts:
        .fi
ActPress:
        ret

; Carry if the thing whose THINGX+1 HL points to goes on however far it is from him: the rocket and a press, unless they rest.
GoesOnFar:
        push    h
        dcx     h
        dcx     h
        dcx     h
        mov     a,m
        cpi     KIND242          ; a bat goes when it is far
        stc
        jz      StaysThere+1
        .do     SHAFTED
        cpi     KIND231
        jz      MayGoOn
        cpi     KIND238
        jnz     StaysThere
        .el
        cpi     KIND13           ; the fields, which shut both ends of the hall at once
        stc
        jz      StaysThere+1
        cpi     KIND277          ; what the Demon has thrown, and he himself once he is woken
        stc
        jz      StaysThere+1
        cpi     KIND276
        jnz     StaysThere
        .fi
MayGoOn:
        push    d
        lxi     d,THINGACT
        dad     d
        pop     d
        mov     a,m
        cpi     10
        cmc
        pop     h
        ret
StaysThere:
        ora     a
        pop     h
        ret

        .in     game/eachsolid.inc
SolidHolds:
        mov     a,m
        .do     SHAFTED
        cpi     KIND238
        jz      ShutHolds
        .fi
        cpi     KIND246
        jz      HangHolds
        .do     SHAFTED
        cpi     KIND97
        jz      FanBlows
        cpi     KIND231
        rnz
        mvi     b,12
        lxi     d,6*256+8
        lhld    RideYM
        jmp     HardHolds
        .el
        ret
        .fi
SolidGoes:
        mov     a,m
        .do     SHAFTED
        cpi     KIND238
        jz      ShutGoes
        .fi
        cpi     KIND246
        jz      HangGoes
        .do     SHAFTED
        cpi     KIND231
        rnz

; The rocket goes on by a tick.
        lxi     d,THINGACT
        dad     d
        mov     a,m
        cpi     13
        rc
        jnz     RocketFalls
        push    h
        lhld    RideWait
        inx     h
        shld    RideWait
        lxi     d,-THRUSTLASTS-1
        dad     d
        jc      ThrustEnds
        lxi     d,-RIDEGAINS
        lhld    RideYM
        lda     TouchedLast
        ani     CEILING
        jz      GoesFaster       ; and his head has not touched anything
ThrustEnds:
        pop     h
        push    h
        mvi     m,15
        call    TooHigh
        jnc     StopsThere
        mvi     m,#RIDETOP       ; from the rock over the shaft's neck it goes back to where it fits
        inx     h
        mvi     m,/RIDETOP
StopsThere:
        lxi     h,0
        shld    RideYM
        pop     h
        ret
GoesFaster:
        call    RocketMoves
        call    TooHigh
        lxi     h,THRUSTLASTS
        cc      ThrustIsOver
        pop     h
        ret
RocketFalls:
        push    h
        lhld    RideYM
        lxi     d,RIDEGAINS
        call    RocketMoves
        xchg
        lhld    RideFloor
        xchg
        call    Subtract
        pop     h
        rc
        mvi     m,1
        call    TooHigh          ; HL = its place
        xchg
        lhld    RideFloor
        xchg
        mov     m,e
        inx     h
        mov     m,d
        lxi     h,0
        shld    RideYM
        ret

ThrustIsOver:
        shld    RideWait
        ret
; Carry if it is higher than it can be, and HL = its THINGY.
TooHigh:
        lhld    SolidAt
        lxi     d,THINGY
        dad     d
        mov     a,m
        sui     #RIDETOP
        inx     h
        mov     a,m
        sbi     /RIDETOP
        dcx     h
        ret

; HL is its speed and DE what that gains. Its new place is in HL afterwards. RideLow has what is less than a unit of a place, in the upper four bits.
RocketMoves:
        dad     d
        mov     a,h
        ral
        jc      RisesFast
        lxi     d,-RIDEFAST-1
        xchg
        dad     d
        xchg
        jnc     HasRideYM
        lxi     h,RIDEFAST
        jmp     HasRideYM
RisesFast:
        lxi     d,RIDEFAST
        xchg
        dad     d
        xchg
        jc      HasRideYM
        lxi     h,-RIDEFAST
HasRideYM:
        shld    RideYM
        dad     h
        dad     h
        dad     h
        dad     h
        lda     RideLow
        add     l
        sta     RideLow
        mov     a,h
        aci     0
        mov     e,a
        ral
        sbb     a
        mov     d,a
        lhld    SolidAt
        inx     h
        inx     h
        inx     h
        inx     h
AddsTo:                          ; DE to the place at HL, and HL = that
        mov     a,m
        add     e
        mov     m,a
        mov     e,a
        inx     h
        mov     a,m
        adc     d
        mov     m,a
        mov     d,a
        xchg
        ret

ShutHolds:
        lxi     d,THINGY+1
        dad     d
        lda     SelfY+1
        sub     m
        adi     2
        cpi     2*2+1
        rnc                      ; most are too far from him, in half tiles
        dcx     h
        dcx     h
        lda     SelfX+1
        sub     m
        adi     3
        cpi     2*3+1
        rnc
        call    IsBeforeIt
        mvi     b,8
        jnc     ShutBehind
        mvi     b,16             ; it reaches further to where he is
ShutBehind:
        lxi     d,8*256+8
        lxi     h,0
        call    HardHolds
        rnc
        lhld    SolidAt
        lxi     d,THINGACT
        dad     d
        mov     a,m
        sui     10
        jz      ShutHarms
        inx     h                ; in the tick in which it stops, too
        sui     10
        ora     m
        rnz
ShutHarms:
        mvi     a,PRESSHARM
        jmp     HarmHim

; The press at SolidAt by a tick.
ShutGoes:
        lhld    SolidAt
        lxi     d,THINGACT
        dad     d
        mov     a,m
        inx     h
        cpi     2
        jc      ShutWatches
        inr     m
        cpi     20
        mov     a,m
        jz      ShutStays
        jnc     ShutLeaves
        cpi     PRESSOUT
        lxi     d,6*32
        jnz     ShutMoves
        mvi     m,0
        dcx     h
        mvi     m,20
        lxi     b,5
        dad     b
        mov     a,m              ; its count
        ori     1
        mov     m,a
ShutMoves:                       ; DE to where it looks
        lhld    SolidAt
        lxi     b,THINGBITS
        dad     b
        mov     a,m
        ani     FACESRIGHT
        jnz     ShutsRight
        xchg
        call    Negate
        xchg
ShutsRight:
        lhld    SolidAt
        inx     h
        inx     h
        jmp     AddsTo
ShutStays:
        cpi     PRESSSTAYS
        rc
        mvi     m,0
        dcx     h
        mvi     m,30
        dcx     h                ; its eye is shut
        dcr     m
        ret
ShutLeaves:
        cpi     PRESSBACK
        lxi     d,-4*32
        jc      ShutMoves
        mvi     m,0
        dcx     h
        mvi     m,1
        jmp     ShutMoves
; He is before it, from 4 pixels above its middle to 8 below.
ShutWatches:
        push    h
        lxi     d,THINGY-THINGACT ; half a tile further up or down at the most
        dad     d
        lda     SelfY+1
        sub     m
        adi     1
        cpi     2*1+1
        pop     h
        rnc
        push    h
        lxi     b,THINGY
        lxi     h,SelfY
        call    Apart
        mvi     a,8
        jnc     ShutsBelow
        mvi     a,4
ShutsBelow:
        call    IsLess
        pop     h
        rnc
        push    h
        call    IsBeforeIt
        pop     h
        rnc
        mvi     m,0
        dcx     h
        mvi     m,10
        dcx     h                ; its eye is open
        inr     m
        ret

; Carry if he is on the side of SolidAt to which it looks.
IsBeforeIt:
        lxi     b,THINGX
        lxi     h,SelfX
        call    Apart
        sbb     a
        mov     b,a              ; $FF: to its left
        lhld    SolidAt
        lxi     d,THINGBITS
        dad     d
        mov     a,m
        ani     FACESRIGHT
        sui     1
        sbb     a
        xra     b
        sui     1
        ret
        .fi
        .do     SHAFTED
        .el
        ret
        .fi

        .in     game/hard.inc
