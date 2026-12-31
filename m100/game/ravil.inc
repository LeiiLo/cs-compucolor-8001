; The Ravil lies in wait. Awake it hops to him, and every third time it leaps and bites. 1: on the ground, 2: in the air. 50: it is dead.
RAVILWAITS .eq  9
RAVILHOPS .eq   26
RAVILLEAPS .eq  51
RAVILRISES .eq  -50&$ff
RAVILFALL .eq   9
RAVILHARM .eq   5
ActRavil:
        lda     MyAct
        .do     THRONE           ; only a scene of chapter 3 has it lie there dead
        ora     a
        jz      RavilRests
        .el
        cpi     50
        jz      RavilDies
        jnc     DropsDead
        .fi
        dcr     a
        jz      RavilStands
        jp      RavilFlies
        xra     a
RavilRests:
        call    ShowPicture
        lda     MyShock
        ora     a
        jnz     RavilWakes
        mvi     b,96
        lxi     d,96*256+32
        call    HeIsNear
        rnc
RavilWakes:
        lxi     h,1
        shld    MyAct            ; and MyTimer
RavilStands:
        call    FaceHim
        call    MyTime
        cpi     RAVILWAITS-1
        mvi     a,1
        jc      ShowPicture
        mvi     a,2
        jz      ShowPicture
        sta     MyAct
        lxi     h,MyCount
        mov     a,m
        inr     m
        cpi     2
        mvi     a,RAVILHOPS
        lxi     b,SND30*256+3
        jc      RavilUp
        mvi     m,0
        mvi     a,RAVILLEAPS
        lxi     b,SND34*256+4
RavilUp:
        push    b
        call    GoAhead
        mvi     a,RAVILRISES
        sta     MyYM
        pop     b
        push    b
        mov     a,c
        call    ShowPicture
        pop     psw
RavilFlies:
        mvi     c,RAVILFALL
        >FALLSTO
        jnz     RavilLands
        lda     MyCount
        ora     a
        rnz
        call    Touches
        mvi     a,RAVILHARM
        jc      HarmHim
        ret
RavilLands:
        xra     a
        sta     MyXM
        lxi     h,RAVILWAITS-2*256+1
        shld    MyAct            ; and MyTimer
        mvi     b,127
        lxi     d,127*256+48
        call    HeIsNear
        rc
        xra     a
        sta     MyAct
        ret
        .do     THRONE
        .el
RavilDies:
        inr     a
        sta     MyAct
        mvi     a,-26&$ff
        sta     MyYM
        mvi     a,4
        call    ShowPicture
        mvi     a,SND51
DropsDead:
        mvi     c,PRESSFALL
        >FALLSTO
        rz
        mvi     a,5
        jmp     LiesThere
        .fi
