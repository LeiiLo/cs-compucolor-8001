; Those he fights in Grasstown, in part B. Their times are frames, 3.2 of the original's ticks.

; Balrog in the Power Room stands, opens his mouth and shoots three times. Then he leaps at him, hovers unless
; he is weak, and falls. That alone hurts who is under him.
MOUTHOPENS .eq  5
SHOTEVERY .eq   5
LEAPSAT .eq     22
HOVERLASTS .eq  33
ISWEAK  .eq     61
LEAPRISES .eq   -77&$ff
LEAPFALL .eq    8
HOVERSPEED .eq  26
FALLHARM .eq    10
ActShoots:
        call    SeeRival
        call    ShowBoss
        lda     MyAct
        cpi     5
        jz      IsHovering
        call    FaceHim
        lda     MyAct
        cpi     4
        jz      IsLeaping
        jnc     FallsOnHim
        call    MyTime
        ora     a                ; it begins with 0 or 1
        mvi     b,DUCKS
        jz      StandsNow        ; he has just come down
        mvi     b,0
        cpi     MOUTHOPENS
        jc      StandsNow
        inr     b
        cpi     LEAPSAT
        jz      LeapsAtHim
StandsNow:
        mov     a,b
        call    ShowPicture
        lda     MyTimer
        sui     MOUTHOPENS
IsItTime:
        jc      FallFast
        jz      FallFast
        sui     SHOTEVERY
        jnz     IsItTime
        call    StoreMe
        lxi     b,4*32           ; from below my middle
        call    LowerBy
        mvi     b,KIND11
        call    ShootStored
FallFast:
        mvi     c,LEAPFALL
; FallMe for wide ones: what is under one of their edges holds them, too.
EDGEINSIDE .eq  32
FallWide:
        >FALLSTO
        rnz
        lda     MyYM
        ani     $80              ; no FLOOR while I rise
        rnz
        lxi     b,KINDBOX
        call    MyEdge
        lxi     d,-EDGEINSIDE
        dad     d
        push    h
        call    IsUnder
        pop     h
        jc      RestsOnEdge
        call    Negate
        call    IsUnder
        mvi     a,0
        rnc
RestsOnEdge:
        mov     a,c              ; the top of that tile
        add     a
        dcr     a
        mov     h,a
        mvi     l,0
        push    h
        lxi     b,KINDBOX+2
        call    MyEdge
        xchg
        pop     h
        call    Subtract
        shld    MyY
        xra     a
        sta     MyYM
        mvi     a,FLOOR
        ret
; Carry if the ground is HL beside my middle, and C = its tile.
IsUnder:
        xchg
        lhld    MyX
        dad     d
        push    h
        lxi     b,KINDBOX+2
        call    MyEdge
        xchg
        lhld    MyY
        dad     d
        xchg
        pop     h
        jmp     IsInside
; Shoot one of kind B at him, from where Me has gone since StoreMe.
ShootStored:
        push    b
        call    AimAtHim
        mvi     a,SND39
        pop     b
        jmp     SendStored
LowerBy:
        lhld    MyY
        dad     b
        shld    MyY
        ret

LeapsAtHim:
        lhld    MyX
        xchg
        lhld    SelfX
        call    Subtract
        dad     h                ; he would be there in 78 ticks
        mov     a,h
        sta     MyXM
        mvi     a,LEAPRISES
        sta     MyYM
        mvi     a,4
        sta     MyAct
IsLeaping:
        call    HighUp
        lda     MyYM
        adi     HOVERSPEED
        rm
        mvi     a,6
        sta     MyAct
        lda     MyLife
        cpi     ISWEAK
        rc
        lxi     h,5
        shld    MyAct            ; and MyTimer
        mvi     a,-HOVERSPEED&$ff
        sta     MyYM
        mvi     a,10
        sta     MyCount
        ret
; He flaps, up and down in ten frames.
IsHovering:
        lda     FrameCount
        ani     1
        adi     FLAPPING
        call    ShowPicture
        lxi     h,MyCount
        mov     a,m
        dcr     m
        jnz     GoesOnFlapping
        mvi     m,10
GoesOnFlapping:
        cpi     6
        mvi     b,10
        jnc     FlapsDown
        mvi     b,-10&$ff
FlapsDown:
        lda     MyYM
        add     b
        sta     MyYM
        call    MoveMe
        mvi     b,HOVERLASTS
        call    MyTime
        rc
        mvi     a,6
        sta     MyAct
        ret
FallsOnHim:
        lhld    MyY
        push    h
        call    HighUp
        pop     h
        ani     FLOOR
        jnz     HasComeDown
        lxi     d,16*32          ; only who was below him before this frame
        dad     d
        xchg
        lhld    SelfY
        call    Subtract
        rc
        call    Touches
        mvi     a,FALLHARM
        jc      HarmHim
        ret
HasComeDown:
        xra     a
        sta     MyXM
        lxi     h,$ff01
        shld    MyAct            ; and MyTimer
HitsGround:
        call    SmokeHere
        call    SmokeHere
        jmp     ShakeHouse
HighUp:
        mvi     a,SPRINGS
        call    ShowPicture
        jmp     FallFast

        .in     game/smoke.inc
