; What the bosses and creatures of chapter 11 have in common, from part B on. DE, HL and BC change unless it says so.
; Act A of the table at HL.
ActsBy:
        add     a
        mov     e,a
        mvi     d,0
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        xchg
        pchl
; The next act begins, or act A.
ActComes:
        lda     MyAct
        inr     a
ToAct:
        sta     MyAct
        xra     a
        sta     MyTimer
        ret
; A = how many half tiles he is away, carry if he is further left or up. B changes.
AcrossTo:
        lda     MyX+1
        mov     b,a
        lda     SelfX+1
        jmp     HowManyHalves
DownTo:
        lda     MyY+1
        mov     b,a
        lda     SelfY+1
HowManyHalves:
        sub     b
        rnc
        cma
        inr     a
        stc
        ret
; E = A as a speed, the way that Me looks.
LooksSpeed:
        mov     e,a
        push    d
        >WHICHWAY
        pop     d
        rnz
        mov     a,e
        cma
        inr     a
        mov     e,a
        ret
; He is not to be hurt by it, or by its kind's harm.
IsHarmless:
        lxi     h,MyBits
        mov     a,m
        ani     $ff-HARMS
        mov     m,a
        ret
DoesHarm:
        lxi     h,MyBits
        mov     a,m
        ori     HARMS
        mov     m,a
        ret
; It has armour, or none.
IsArmoured:
        call    IsHarmless
        ori     UNHURT
        mov     m,a
        ret
