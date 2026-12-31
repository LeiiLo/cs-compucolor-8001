; The crystal flies to where he is, faster and faster. While he goes there unseen it goes before him.
CRYSTALBY .eq   14
ActCrystal:
        lda     FrameCount
        rrc
        rrc
        ani     1
        call    ShowPicture
        lda     HerX+1
        ora     a
        rz                       ; he does not look for it yet
        lhld    HerX
        xchg
        lhld    MyX
        call    Subtract
        lxi     d,MyXM
        call    FliesThere
        lhld    HerY
        xchg
        lhld    MyY
        call    Subtract
        lxi     d,MyYM
        call    FliesThere
        jmp     Drift
; HL = how far it is beyond him, DE = where its speed is.
FliesThere:
        mov     a,h
        ora     l
        rz
        mov     a,h
        ral
        mvi     c,CRYSTALBY
        jc      GoesOnBeyond
        mvi     c,-CRYSTALBY&$ff
GoesOnBeyond:
        ldax    d
        add     c
        adi     TWICE
        jp      NotTooFarBack
        xra     a
NotTooFarBack:
        cpi     2*TWICE
        jc      NotTooFarOn
        mvi     a,2*TWICE
NotTooFarOn:
        sui     TWICE
        stax    d
        ret

