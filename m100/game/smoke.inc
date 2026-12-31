; Smoke, up to 16 pixels from Me.
SmokeHere:
        .do     EAST
        call    StoreMe
        call    Random
        sta     MyXM
        call    Random
        sta     MyYM
        call    Drift
        lxi     d,0
        mvi     b,KIND4
        jmp     SendStored
        .el
        lhld    MyX
        push    h
        lhld    MyY
        push    h
        call    Random
        call    ToPlace
        xchg
        lhld    MyX
        dad     d
        shld    MyX
        call    Random
        call    ToPlace
        xchg
        lhld    MyY
        dad     d
        shld    MyY
        lxi     d,0
        mvi     a,KIND4
        call    SendThing
        pop     h
        shld    MyY
        pop     h
        shld    MyX
        ret
        .fi
