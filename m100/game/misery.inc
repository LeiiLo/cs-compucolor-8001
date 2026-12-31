; Misery appears in the air. 13: she comes down. 25: lightning. 20: she flies off.
APPEARSFOR .eq  10
ActMisery:
        lda     MyAct
        ora     a
        jz      SheAppears
        cpi     13
        jc      JustStands
        jz      SheComesDown
        cpi     20
        rc                       ; she stands
        lxi     d,-FLIGHT
        .do     CHAPTER>5-CORE
        jmp     MoveUpBy
        .el
        jz      MoveUpBy
        mvi     a,14
        sta     MyAct
        mvi     a,2
        call    ShowPicture
        jmp     ShakeHouse
        .fi
        .do     CHAPTER>5
JustStands:
        xra     a
        jmp     ShowPicture
        .fi
SheAppears:
        inr     a
        sta     MyAct
        mvi     a,APPEARSFOR
BlinksFor:
        sta     MyShock          ; so that she blinks
        mvi     a,SND34
        ret
SheComesDown:
        mvi     c,CRITTERFALL
        >FALLSTO
        rz
        mvi     a,14
        sta     MyAct
        mvi     a,1
        call    ShowPicture
        mvi     a,SND23
        ret
