; The Professor, whom the first room knows as Booster. 3: he walks, by a pixel of the original's a tick. 5: he turns his back.
; 30: he comes out of the teleporter beside him, there and not there at first, half a tile above the floor, and lands.
COMESFOR .eq    20               ; frames
HANGSFOR .eq    26
PROFWALKS .eq   26
ActProfessor:
        lda     MyAct
        cpi     3
        jz      ProfGoes
        cpi     30
        jz      ProfComes
        cpi     31
        jz      ProfHangs
        ani     5
        cpi     5
        mvi     a,2
        jz      ProfStands
        xra     a
ProfStands:
        call    ShowPicture
        xra     a
        sta     MyXM
        mvi     c,CRITTERFALL
        jmp     FallMe
ProfGoes:
        call    TakesTurns
        mvi     a,PROFWALKS
        jmp     WalkAlong
ProfComes:
        lxi     h,31             ; and MyTimer
        shld    MyAct
        lxi     h,MyX+1
        dcr     m
        dcr     m
        lhld    MyY
        inr     h
        shld    MyY
        mvi     a,COMESFOR
        sta     MyShock
        mvi     a,SND29
ProfHangs:
        xra     a
        call    ShowPicture
        mvi     b,HANGSFOR
        call    MyTime
        rc
        xra     a
        sta     MyAct
        ret
