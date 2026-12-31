; An arrow. 0: it flies, for its first four ticks through rock, 1: it falls, 2: it sticks somewhere, and does no more harm.
ActArrow:
        .do     ORB              ; it has a turn in every second frame, see Gliding
        lxi     h,MyAct
        mov     a,m
        ori     GLIDES
        mov     m,a
        ani     15
ARROWTICKS .eq  2
        .el
        lda     MyAct
ARROWTICKS .eq  1
        .fi
        cpi     2
        jz      ArrowSticks
        ora     a
        jnz     ArrowFalls
        lda     MyTimer
        ora     a
        jnz     ArrowMeets
        lda     MyXM             ; it looks where it goes
        cma
        rlc
        ani     1
        call    FaceRight
        call    Drift
        jmp     ArrowGoesOn
ArrowMeets:
        .do     ORB              ; in the middle of the room there is nothing that it could meet
        lda     MyX+1
        sui     6
        cpi     68
        jnc     ArrowTries
        lda     MyY+1
        sui     6
        cpi     32
        jnc     ArrowTries
        call    Drift
        jmp     ArrowGoesOn
ArrowTries:
        .fi
        call    MoveMe
        ora     a
        jnz     ArrowHits
ArrowGoesOn:
        mvi     c,10/ARROWTICKS+1
        call    TicksGo
        jc      ArrowShows
        mvi     a,1
        call    ToAct
        lxi     h,MyXM
        call    ThreeQuarters
        inx     h
        call    ThreeQuarters
        jmp     ArrowShows
ThreeQuarters:
        mov     a,m
        call    Quarter
        cma
        inr     a
        add     m
        mov     m,a
        ret
ArrowFalls:
        mvi     c,5*ARROWTICKS
        call    FallMe
        ora     a
        jz      ArrowShows
ArrowHits:
        mvi     a,2
        call    ToAct
        call    IsHarmless
ArrowShows:                      ; 0: up, 1: level, 2: down
        lda     MyYM
        adi     20
        mvi     b,0
        jm      ArrowPoints
        inr     b
        cpi     40
        jc      ArrowPoints
        inr     b
ArrowPoints:
        mov     a,b
        jmp     ShowPicture
ArrowSticks:
        mvi     c,60/ARROWTICKS+1
        call    TicksGo
        jnc     RemoveMe
        lda     MyTimer
        cpi     30/ARROWTICKS+1
        rc
        lda     FrameCount
        .do     ORB
        rrc
        .fi
        rrc
        jnc     ArrowShows
        xra     a
        sta     MyPicture
        ret

