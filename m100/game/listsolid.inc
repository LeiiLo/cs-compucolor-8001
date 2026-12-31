; Me is one of them.
ListSolid:
        lxi     h,SolidCount
        mov     a,m
        cpi     MOSTSOLIDS
        rnc
        inr     m
        add     a
        mov     e,a
        mvi     d,0
        lxi     h,Solids
        dad     d
        xchg
        lhld    Slot
        xchg
        mov     m,e
        inx     h
        mov     m,d
        ret

