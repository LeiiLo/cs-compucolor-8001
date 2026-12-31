; Puu Black, in the clinic's hut. It falls on him, stands there until he hits it, and spits bubbles whenever that hurts. Then it leaps off through the
; roof, and falls again on where he is. The bubbles are drawn to where it is, all the time.
; 0: it falls through the roof. 1: into the room. 2: it is down. 3: it stands. 4: it leaps off. 5: it is above.
PUUFALLS .eq    512              ; 5 pixels a tick, in the units of a place for a frame
PUULEAPS .eq    614
PUUDOWN .eq     $78              ; the same as PUUFALLS, nearly, as a speed
ROOFEND .eq     8*2              ; the row from which something stops it, in half tiles
LIESLOW .eq     8                ; frames
SPITS   .eq     19               ; it is hurt so many frames, and a bubble comes in 3 of 4
UPFOR   .eq     19
ABOVEFOR .eq    35
PUUCRUSHES .eq  20
BUBBLEPULL .eq  10
BUBBLEFAST .eq  117              ; and with BUBBLEPULL more it is still no negative number
WAYDOWN .eq     $4000            ; far enough
WAYUP   .eq     $c000            ; -$4000: the bubbles need not come down again
SINKSAT .eq     50
SINKSLOW .eq    SINKSAT+15
ONLYHEAD .eq    SINKSAT+42
ISAWAY  .eq     SINKSAT+75
PUUENDS .eq     ISAWAY+19

ActPuu:
        call    SeeRival
        call    ShowBoss
        lhld    MyX
        shld    PulledX
        lhld    MyY
        shld    PulledY
        lda     MyAct
        ora     a
        jz      ThroughRoof
        dcr     a
        jz      IntoRoom
        dcr     a
        jz      IsDown
        dcr     a
        jz      StandsThere
        dcr     a
        jz      LeapsOff
        lhld    SelfX            ; it is above
        shld    PulledX
        lxi     h,WAYDOWN
        shld    PulledY
        mvi     b,ABOVEFOR
        call    MyTime
        rc
        lhld    SelfX
        shld    MyX
        lxi     h,0
        shld    MyY
        shld    MyAct            ; and MyTimer
        ret
ThroughRoof:
        call    FaceHim
        mvi     a,1
        call    ShowPicture
        lhld    MyY
        lxi     d,PUUFALLS
        dad     d
        shld    MyY
        mov     a,h
        cpi     ROOFEND
        rc
        jmp     NextAct
IntoRoom:
        mvi     a,PUUDOWN
        sta     MyYM
        call    MoveMe
        push    psw
        lda     Touching         ; is he under it, and on the floor?
        ani     FLOOR
        jz      CrushesNobody
        mvi     b,19
        lxi     d,0*256+20
        call    HeIsNear
        mvi     a,PUUCRUSHES
        cc      HarmHim
CrushesNobody:
        pop     psw
        ani     FLOOR
        rz
        call    NoBubbles
        call    ShakeHouse
        mvi     a,2
        call    ShowPicture
        jmp     NextAct
IsDown:
        mvi     b,LIESLOW
        call    MyTime
        rc
        lxi     h,3
        shld    MyAct
        xra     a
        sta     MyCount
        jmp     ShowPicture
StandsThere:
        lda     MyShock
        ora     a
        rz
        lxi     h,MyCount
        inr     m
        mov     a,m
        cpi     SPITS
        jnc     HasSpat
        ani     3
        rz
        call    Random
        call    SomeSpeed
        mov     e,a
        push    d
        call    Random
        call    SomeSpeed
        pop     d
        mov     d,a
; A bubble from somewhere in Me, E fast across and D down.
Bubbles:
        push    d
        call    StoreMe
        lxi     h,MyX
        call    Somewhere
        lxi     h,MyY
        call    Somewhere
        pop     d
        mvi     b,KIND161
        jmp     SendStored
SomeSpeed:
        ani     127
        sui     64
        ret
; The place at HL, 8 pixels at most to either side.
Somewhere:
        push    h
        call    Random
        mov     l,a
        ral
        sbb     a
        mov     h,a
        dad     h
        xchg
        pop     h
        mov     a,m
        add     e
        mov     m,a
        inx     h
        mov     a,m
        adc     d
        mov     m,a
        ret
HasSpat:
        mvi     a,1
        call    ShowPicture
        xra     a
        sta     MyTimer
        jmp     NextAct
LeapsOff:
        lhld    MyY
        lxi     d,-PUULEAPS
        dad     d
        shld    MyY
        mvi     b,UPFOR
        call    MyTime
        rc
        xra     a
        sta     MyTimer
        jmp     NextAct

; All that there are burst, or have never been.
NoBubbles:
        lxi     h,Things
        lxi     d,THINGSIZE
        mvi     b,MOSTTHINGS
NextBubble:
        mov     a,m
        cpi     KIND161
        jnz     NoBubble
        push    h
        push    d
        lxi     d,THINGBITS
        xra     a
        mov     m,a
        dad     d
        mov     m,a
        inx     h
        inx     h
        mov     m,a              ; and the picture
        pop     d
        pop     h
NoBubble:
        dad     d
        dcr     b
        jnz     NextBubble
        ret

ActBubble:
        lda     MyShock
        ora     a
        jnz     BubbleBursts
        call    Random
        cpi     24
        sbb     a
        inr     a                ; it blinks
        call    ShowPicture
        lxi     h,MyX
        lxi     d,PulledX
        call    Pulled
        lda     MyXM
        call    Quicken
        sta     MyXM
        lxi     h,MyY
        lxi     d,PulledY
        call    Pulled
        lda     MyYM
        call    Quicken
        sta     MyYM
        call    Drift
        lda     MyY+1            ; below the room it is not seen again, nor above it at the end
        ora     a
        jm      OverRoof
        cpi     14*2
        rc
        jmp     RemoveMe
OverRoof:
        lda     PulledY+1
        cpi     /WAYUP
        rnz
        jmp     RemoveMe
BubbleBursts:
        mvi     a,KIND4
        jmp     BecomeKind
; C = how much faster what is at HL becomes on its way to DE, and B = how fast at most.
Pulled:
        ldax    d
        sub     m
        inx     d
        inx     h
        ldax    d
        sbb     m
        mvi     c,BUBBLEPULL
        mvi     b,BUBBLEFAST
        rp
        mvi     c,-BUBBLEPULL&$ff
        ret

; Its end: it stands there and bubbles rise from it, sinks into the floor, and is gone.
ActSinks:
        lxi     h,WAYUP
        shld    PulledY
        lxi     h,MyTimer
        mov     a,m
        inr     m
        ora     a
        jnz     GoesOnSinking
        call    NoBubbles
        call    FaceHim
        xra     a
GoesOnSinking:
        cpi     PUUENDS
        jnc     HasSunk
        mov     c,a
        ani     1
        push    b
        lxi     d,0
        cz      Bubbles
        pop     b
        mov     a,c
        cpi     ISAWAY
        jnc     ShowNothing
        cpi     SINKSAT
        mvi     b,0
        jc      ShowsIt
        mvi     a,1
        sta     Shake
        mov     a,c
        ani     3
        mvi     a,SND21
        push    b
        pop     b
        lxi     h,MyX            ; it trembles
        mov     a,m
        xri     32
        mov     m,a
        mov     a,c
        cpi     SINKSLOW
        jc      ShowsIt
        mvi     b,2
        cpi     ONLYHEAD
        jc      ShowsIt
        inr     b
ShowsIt:
        mov     a,b
        jmp     ShowPicture
ShowNothing:
        xra     a
        jmp     ShowThis
HasSunk:
        call    NoBubbles
        jmp     RemoveMe
