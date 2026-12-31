; What runs along the floor or the ceiling from where Ballos has struck it. It throws up a bone every 6 ticks.
ActShock:
        lxi     h,MyCount
        inr     m
        mov     a,m
        cpi     3
        jc      ShockShows
        xra     a
        mov     m,a
ShockShows:
        call    ShowPicture
        lda     MyAct
        ora     a
        jnz     ShockRuns
        call    ActComes
        mvi     a,SND44
        jmp     ThrowsBone
ShockRuns:
        .do     ORB
        call    Drift
        lda     MyX+1            ; the walls are straight
        sui     3
        cpi     72
        jnc     RemoveMe
        .el
        call    MoveMe
        ani     WALL
        jnz     RemoveMe
        .fi
        mvi     c,6
        call    TicksGo
        rc
ThrowsBone:
        call    StoreMe
        call    Random
        mov     b,a
        ani     31
        mov     c,a
        mov     a,b
        rlc
        rlc
        rlc
        ani     7
        add     c
        adi     13               ; 13 to 51
        mov     e,a
        lda     MyXM
        ora     a
        jp      BoneOnward
        mov     a,e
        cma
        inr     a
        mov     e,a
BoneOnward:
        mvi     d,-51&$ff
        mvi     b,KIND331
        call    SendStored
        mvi     a,SND12
        ret
; It bounces once. There are 32 of them at times: the floor here is level and the walls are straight, so they are asked for by their places and not by the map.
BONELIES .eq    308*32
BONETOP .eq     77
ActBone:
        .do     ORB              ; every second frame it only goes on: see Gliding
        lxi     h,MyAct
        mov     a,m
        ori     GLIDES
        mov     m,a
        lxi     h,MyYM
        mov     a,m
        adi     20
        .el
        lxi     h,MyYM
        mov     a,m
        adi     10
        .fi
        jm      BoneFalls
        cpi     BONETOP
        jc      BoneFalls
        mvi     a,BONETOP
BoneFalls:
        mov     m,a
        call    Drift
        lda     MyX+1            ; half tiles
        sui     3
        cpi     72
        jc      NoBoneWall
        xra     a
        sta     MyXM
NoBoneWall:
        lhld    MyY
        lxi     d,BONELIES
        call    Subtract
        jc      BoneTurns
        xchg
        shld    MyY
        lxi     h,MyAct
        mov     a,m
        inr     m
        rrc
        jc      RemoveMe
        mvi     a,-26&$ff
        sta     MyYM
BoneTurns:
        lda     FrameCount
        ani     3
        jmp     ShowPicture

