; The falling island: rock comes down on the Balcony, Sue runs ahead of him, Itoh and Momorin wait at the helicopter, and he falls until Kazuma's dragon is there.
; Times are the original's ticks, 3.2 in a frame, and speeds eighths of its pixels in a frame.

; Once flag 1341 is set everything trembles, but in the sky; and on the Balcony a block comes down every 9 to 24 ticks from wherever he has not yet come to the last
; six columns, up to 11 tiles to either side of a place that is 6 to his right, but not all the way to either end. With the Booster v2.0 it is up to 14, and 4.
; BlocksIn is 0 until the first is on its way.
BLOCKSFROM .eq  114*2            ; everything here in half tiles
BLOCKEVERY .eq  25
BLOCKSABOVE .eq 14*2
IslandFalls:
        mvi     a,FLAG1341
        call    TestFlag
        rz
        lda     Stage
        cpi     STAGEFALL
        rz
        lxi     h,Shake
        mov     b,m
        inr     b
        dcr     b
        jnz     Trembles
        mvi     m,2
Trembles:
        sui     STAGEBLCNY2
        cpi     STAGEBLCNY28-STAGEBLCNY2+1
        lxi     h,BlocksIn
        jc      OnBalcony
        mvi     m,0
        ret
OnBalcony:
        lda     ScriptOn         ; past the line that waits for him at the edge
        ora     a
        lda     TileX
        jnz     NotOverTheEdge
        ral
        mvi     a,EVENTLEAP
        jc      StartEvent
NotOverTheEdge:
        mov     a,m
        ora     a
        jnz     BlocksCome
        lda     SelfX+1
        cpi     BLOCKSFROM
        rnc
BlocksCome:
        lda     TicksNow
        add     m
        mov     m,a
        cpi     BLOCKEVERY
        rc
        push    h
        call    Random
        pop     h
        ani     15
        inr     a                ; 0 is before the first
        mov     m,a
        mvi     a,FLAGITEM23
        call    TestFlag
        lxi     b,12*256+46      ; so far to his right, and no further left than that
        lxi     d,23*256+22      ; so many places, and the half of that
        jz      HasNoneOfThose
        lxi     b,8*256+52
        lxi     d,29*256+28
HasNoneOfThose:
        lda     SelfX+1
        add     b
        cmp     c
        jnc     NotTooFarLeft
        mov     a,c
NotTooFarLeft:
        cpi     110*2
        jc      NotTooFarRight
        mvi     a,110*2
NotTooFarRight:
        sub     e
        mov     e,a
AnyPlace:
        push    d
        call    Random
        pop     d
        ani     31
        cmp     d
        jnc     AnyPlace
        add     a
        add     e
        mov     h,a
        lda     SelfX
        mov     l,a
        shld    MyX
        lhld    SelfY
        lxi     d,-BLOCKSABOVE*256
        dad     d
        shld    MyY
        call    Random
        rrc
        mvi     b,KIND279
        jc      BlockIsBig
        mvi     b,KIND1279
BlockIsBig:
        lxi     d,0
        jmp     SendStored
