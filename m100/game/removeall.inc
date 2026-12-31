; No more things of kind A.
RemoveAll:
        mov     b,a
        mvi     c,MOSTTHINGS
        lxi     h,Things
NextOfAll:
        lxi     d,THINGSIZE
        mov     a,m
        cmp     b
        jnz     NotOfThose
        mvi     m,0
        push    h
        lxi     d,THINGBITS
        dad     d
        mvi     m,0
        inx     h
        inx     h
        mvi     m,0              ; its picture
        pop     h
        lxi     d,THINGSIZE
NotOfThose:
        dad     d
        dcr     c
        jnz     NextOfAll
        ret

