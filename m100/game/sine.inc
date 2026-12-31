; HL = 128 times the sine of A, of 256 to a turn.
SineOf:
        mov     b,a
        ani     $7f
        cpi     64
        jc      IsFirstQuarter
        cma
        adi     128+1
IsFirstQuarter:
        rrc
        rrc
        ani     $1f
        lxi     h,Sines
        add     l
        mov     l,a
        jnc     SineIsThere
        inr     h
SineIsThere:
        mov     l,m
        mvi     h,0
        mov     a,b
        ora     a
        rp
        jmp     Negate
Sines   .db     0,13,25,37,49,60,71,81,91,99,106,113,118,122,126,127,128
