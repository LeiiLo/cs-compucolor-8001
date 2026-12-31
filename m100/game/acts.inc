; What the acts of the Doctor, and those of the Undead Core and its two, are made of.

; Act A of the table at HL.
DoesAct:
        add     a
        mov     e,a
        mvi     d,0
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        xchg
        pchl
        .do     KINGS
; What he has beyond a byte comes as soon as there is room.
HasTheRest:
        lda     MyLife
        ora     a                ; what is to come may be his other shape's already
        rz
        cpi     256-FEWATONCE
        rnc
        lxi     h,LifeToCome
        mov     b,m
        mvi     m,0
        add     b
        sta     MyLife
        ret
; This is where the crystal flies to.
CrystalComes:
        lhld    MyX
        shld    HerX
        lhld    MyY
        shld    HerY
        ret
        .fi
CanBeShot:
        lxi     h,MyBits
        mov     a,m
        ani     $ff-UNTOUCHED-UNHURT
        ori     HARMS
        mov     m,a
        ret
IsNoTarget:
        lxi     h,MyBits
        mov     a,m
        ani     $ff-HARMS-UNHURT
        ori     UNTOUCHED
        mov     m,a
        ret
        .do     KINGS
NoteLife:
        call    LifeInAll
        shld    HerLife
        ret
; Carry if he has lost more than A since then.
HasLost:
        push    psw
        call    LifeInAll
        xchg
        lhld    HerLife
        call    Subtract
        pop     psw
        mov     e,a
        mvi     d,0
        xchg
        jmp     Subtract
        .fi
        .do     UNDEAD
        .el
; To the right, too, if he is right above him, as when he has come there unseen.
LooksAtHim:
        lhld    MyX
        xchg
        lhld    SelfX
        call    Subtract
        sbb     a
        cma
        jmp     FaceRight
Trembles:
        lxi     h,MyX
        mvi     a,32
        xra     m
        mov     m,a
        ret
        .fi
; Picture A in every second frame.
BlinksSo:
        mov     b,a
        lda     FrameCount
        rrc
        mov     a,b
        jc      ShowPicture
        xra     a
        sta     MyPicture
        ret
; Act L begins.
NowAct:
        xra     a
        jmp     ActNow
        .do     UNDEAD
        .el
; The next act begins, with those that were over when the one before ended.
ActAfter:
        lxi     h,MyAct
        inr     m
        ret
        .fi
