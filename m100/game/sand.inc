; The creatures of the Sand Zone. Speeds are in eighths of an original pixel a frame. One that was hit goes half as fast for a while.

        .do     CHAPTER=6
; A Sunstone lies over the way down. 10: it slides into the rock, to the side that it looks to.
STONEROW .eq    21               ; half tiles
STONESPEED .eq  26               ; 128 of the original's in a tick
ActStone:
        mvi     a,STONEROW
        sta     MyY+1
        lda     MyAct
        ora     a
        jz      StoneIsThere
        lxi     h,MyTimer
        mov     a,m
        inr     m
        ani     3
        cz      ShakeHouse
        >WHICHWAY
        lxi     d,STONESPEED
        jnz     StoneSlides
        lxi     d,-STONESPEED
StoneSlides:
        lhld    MyX
        dad     d
        shld    MyX
        mvi     a,1
StoneIsThere:
        call    ShowPicture
        jmp     TakesPlace
        .fi

        .do     DEEP
; The saving and the healing spot: over the last dog's ledge they stand on star blocks, and fall when he shoots those.
ActFalls:
        mvi     c,CRITTERFALL
        jmp     FallTo
        .fi

        .in     game/puppy.inc

        .do     CHAPTER=6
; A Polish rolls along whatever it leans on, and hops a little. Its act is 4 and what that is: 0 the ground, 1 the wall ahead of it, 2 the
; ceiling, 3 the wall behind it. It goes on towards the next of these.
ROLLSPEED .eq   26
ROLLHOP .eq     13
ROLLWEIGHT .eq  5
ActPolish:
        call    TakesTurns
        lda     MyShock
        rar
        rc
        lxi     h,MyAct
        mov     a,m
        ora     a
        jnz     PolishRolls
        inr     a                ; is there a wall right at its side?
        sta     MyXM
        >WHICHWAY
        mvi     m,4
        jnz     PolishBegins
        mvi     m,6
PolishBegins:
        call    RollsOn
        xra     a
        sta     MyXM
        ret
PolishRolls:
        rrc
        cnc     SwapAxes         ; now what it leans on is to one side of it
        xra     a
        mvi     c,ROLLWEIGHT
        call    Pulled
        call    RollAcross
        jnc     PolishInAir
        xra     a
        mvi     c,-ROLLHOP&$ff
        call    Pulled
        call    SwapAxes
        mvi     a,1
        mvi     c,ROLLHOP
        call    Pulled
        jmp     RollsOn
PolishInAir:
        call    SwapAxes
RollsOn:
        call    RollAcross
        jnc     AxesBack
        lxi     h,MyAct
        mov     a,m
        inr     a
        ani     3
        ori     4
        mov     m,a
AxesBack:
        lda     Swapped
        ora     a
        rz
; What is across for Me is down from now on, and the other way round.
SwapAxes:
        lhld    MyX
        xchg
        lhld    MyY
        shld    MyX
        xchg
        shld    MyY
        lhld    MyXM             ; and MyYM
        mov     a,h
        mov     h,l
        mov     l,a
        shld    MyXM
        lxi     h,Swapped
        mov     a,m
        cma
        mov     m,a
        ret
; Me gets faster by C towards what it leans on, or with A = 1 towards the next, or away from that if C is less than nothing.
Pulled:
        lxi     h,MyAct
        add     m
        mov     b,a
        rrc
        jnc     WayIsKnown
        >WHICHWAY
        jnz     WayIsKnown
        inr     b                ; it looks left: its walls are the other way round
        inr     b
WayIsKnown:
        mov     a,b
        ani     2
        jz      RollsFaster
        xra     a
        sub     c
        mov     c,a
RollsFaster:
        mvi     b,ROLLSPEED
        jmp     HastenRight
; Me goes across by MyXM. If its box meets anything solid it stops there: carry, and MyXM = 0.
RollAcross:
        lda     MyXM
        ora     a
        rz
        call    ToPlace
        xchg
        lhld    MyX
        dad     d
        shld    MyX
        lxi     b,KINDBOX
        call    MyEdge
        push    h
        lxi     d,-3*32          ; its corners are blunt
        dad     d
        mov     b,h
        mov     c,l
        pop     h
        lda     MyXM
        ora     a
        cm      Negate
        push    h
        xchg
        lhld    MyX
        dad     d
        shld    RollsTo
        lhld    MyY
        mov     a,l
        sub     c
        mov     l,a
        mov     a,h
        sbb     b
        mov     h,a
        mvi     a,3              ; both corners and the middle
NextCorner:
        push    psw
        push    b
        push    h
        xchg
        lhld    RollsTo
        lda     Swapped
        ora     a
        jz      RollsAcross
        xchg
RollsAcross:
        call    IsInside
        lda     Swapped
        jc      RollStops
        pop     h
        pop     b
        dad     b
        pop     psw
        dcr     a
        jnz     NextCorner
        pop     d
        ora     a
        ret
RollStops:
        pop     h
        pop     h
        pop     h
        ora     a
        jz      ItsColumn
        mov     b,c
ItsColumn:
        mov     a,b
        add     a
        mov     h,a
        mvi     l,0              ; the middle of that tile
        inr     h
        pop     d
        mov     a,d
        ora     a
        jm      RollsBeside
        dcr     h
        dcr     h
RollsBeside:
        call    Subtract
        shld    MyX
        xra     a
        sta     MyXM
        stc
        ret

; What it falls apart into. The original has ten of these.
BABIES  .eq     4
PolishBursts:
        mvi     a,BABIES-1
NextBaby:
        push    psw
        lxi     d,0
        mvi     b,KIND45
        call    SendStored
        pop     psw
        dcr     a
        jnz     NextBaby
        call    RemoveMe         ; and it does not come back when that part of the room does
        mvi     a,KIND45
        jmp     BecomeKind
; They fly about and bounce from everything.
ActBaby:
        call    TakesTurns
        lda     MyAct
        ora     a
        jnz     BabyFlies
        inr     a
        sta     MyAct
        call    AnySpeed
        sta     MyXM
        call    AnySpeed
        sta     MyYM
BabyFlies:
        lda     MyShock
        rar
        rc
        call    BabyAcross
        call    SwapAxes
        call    BabyAcross
        jmp     SwapAxes
BabyAcross:
        lda     MyXM
        push    psw
        call    RollAcross
        pop     b
        rnc
        mov     a,b
        cma
        inr     a
        sta     MyXM
        ret
; A = a speed from 12 to 27, one way or the other.
AnySpeed:
        call    Random
        mov     b,a
        ani     15
        adi     12
        mov     c,a
        mov     a,b
        ral
        mov     a,c
        rnc
        cma
        inr     a
        ret

; A beetle sits at a wall until he is as high up as it is. Then it flies to the other. Acts: 0 it flies, 1 it sits.
BEETLEFAST .eq  51
ActBeetle:
        lda     MyAct
        ora     a
        jnz     BeetleSits
        lda     FrameCount
        ani     1
        inr     a
        call    ShowPicture
        lda     MyShock
        rar
        rc
        lda     FrameCount       ; by 2.5 a frame
        ani     1
        adi     2
        mov     c,a
        mvi     b,BEETLEFAST
        call    HastenBy
        call    MovesMeAcross
        lda     Hits
        ora     a
        rz
        lxi     h,1
        shld    MyAct            ; and MyTimer
        lda     MyBits
        xri     FACESRIGHT
        sta     MyBits
        xra     a
        sta     MyXM
BeetleSits:
        xra     a
        call    ShowPicture
        lxi     b,8*256+8
        lhld    MyY
        xchg
        lhld    SelfY
        call    IsWithin
        rnc
        xra     a
        sta     MyAct
        ret
        .fi

; A Sandcroc follows him under the sand, and bites if he stands on it. Then it sticks out, solid, until it is hit and sinks. Its timer: 0
; it follows him, 1 to 4 it comes out, 5 it is there, up to 15 it sinks, and then it stays away for a while.
CROCSPEED .eq   51
CROCHARM .eq    10
CROCISOUT .eq   5
CROCISGONE .eq  16
CROCRETURNS .eq 47
CrocPictures .db 0,0,1,2,2,3,2,2,2,2,2,1,1,1,1,1
ActSandcroc:
        lxi     h,MyAct          ; the first time: its middle is 8 pixels higher than the map has it, as its box and its pictures are
        mov     a,m
        ora     a
        jnz     CrocIsRaised
        inr     m
        lxi     h,MyY+1
        dcr     m
CrocIsRaised:
        lxi     h,MyTimer
        mov     a,m
        ora     a
        jz      CrocFollows
        cpi     CROCISOUT
        jnz     CrocGoesOn
        lda     MyShock
        ora     a
        jz      CrocIsThere
CrocGoesOn:
        inr     m
CrocIsThere:
        mov     a,m
        cpi     CROCRETURNS
        jc      CrocFollows
        mvi     m,0
CrocFollows:
        mov     c,m
        mvi     b,0
        mov     a,c
        cpi     CROCISGONE
        jc      CrocShows
        mov     c,b
CrocShows:
        push    b
        lxi     h,CrocPictures
        dad     b
        mov     a,m
        call    ShowPicture
        pop     b
        lxi     h,MyBits
        mov     a,m
        ori     UNTOUCHED
        mov     m,a
        mov     a,c
        cpi     CROCISOUT-1
        jz      CrocBites
        jnc     CrocHolds
        ora     a
        rnz
        lda     MyTimer
        ora     a
        rnz                      ; it is away
; It creeps to him, and bites whoever stands above it.
        lda     Touching
        ani     FLOOR
        mvi     a,CROCSPEED
        jz      CrocCreeps
        mvi     b,8
        lxi     d,16
        call    HeIsNear
        mvi     a,CROCSPEED
        jnc     CrocCreeps
        mvi     a,1
        sta     MyTimer
        mvi     a,16             ; in the original it goes on for this one tick: 2 pixels
CrocCreeps:
        push    psw
        mvi     b,4
        lxi     d,127*256+127
        call    HeIsNear
        jc      CrocIsHere
        call    FaceHim
        pop     psw
        call    GoAhead
        jmp     MovesMeAcross
CrocIsHere:
        pop     psw
        ret
CrocBites:
        call    Touches
        rnc
        mvi     a,CROCHARM
        jmp     HarmHim
CrocHolds:
        mov     a,m
        ani     $ff-UNTOUCHED
        mov     m,a
        jmp     TakesPlace
