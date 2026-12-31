; HL = A times C. Both have signs, and A is no more than 63.
Times:
        mov     b,a
        mov     a,c
        mov     e,a
        ral
        sbb     a
        mov     d,a              ; DE = C
        lxi     h,0
        mov     a,b
        ora     a
        jp      TimesNext
        cma
        inr     a
        push    psw
        call    TimesNext
        pop     psw
        jmp     Negate
TimesNext:
        rar
        jnc     TimesNone
        dad     d
TimesNone:
        xchg
        dad     h
        xchg
        ora     a
        jnz     TimesNext
        ret
