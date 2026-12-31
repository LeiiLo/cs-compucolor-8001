; C = C, or -C if the place at HL is beyond that at DE.
WayTo:
        ldax    d
        push    b
        mov     c,a
        inx     d
        ldax    d
        mov     b,a
        mov     a,m
        sub     c
        inx     h
        mov     a,m
        sbb     b
        pop     b
        rm
        xra     a
        sub     c
        mov     c,a
        ret
