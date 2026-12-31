; The Boulder Chamber: Curly and the rock that they push, and what Balrog shoots at him there. He himself is in balrog.inc. Speeds are eighths
; of a pixel a frame, so 51 is the original's $400.

; Curly. 20: she pushes. 30: she is thrown away, against the way she looks, and lies there.
CURLYFALL .eq   10
ActPushes:
        lda     MyAct
        cpi     20
        mvi     b,0
        jc      ShowHer
        mvi     b,1
        jz      ShowHer
        cpi     31
        jz      SheFlies
        mvi     b,3
        jnc     ShowHer
        lxi     h,31
        shld    MyAct            ; and MyTimer
        mvi     a,-51&$ff
        sta     MyYM
SheFlies:
        mvi     a,2
        call    ShowPicture
        mvi     a,-26&$ff
        call    GoAhead
        mvi     c,CURLYFALL
        call    FallMe
        ani     FLOOR
        rz
        lxi     h,MyAct
        inr     m
        ret
ShowHer:
        mov     a,b
        jmp     ShowPicture

; The rock. 10: it trembles. 20: it flies off, over there. DrawMonster draws it, at whole pages, for Monster is 1.
ROCKWIDE .eq    28
ROCKTOP .eq     12*64            ; so far above its middle it begins, and half a page more
ActRock:
        lda     MyAct
        sui     10
        jc      RockAt
        sui     20-10
        jc      RockAt
        jnz     RockFlies
        lxi     h,21
        shld    MyAct            ; and MyTimer
        lxi     h,-51*256+13     ; and across
        shld    MyXM
        mvi     a,SND25
RockFlies:
        lda     FrameCount
        ani     1
        adi     2                ; 2.5 a frame
        mov     c,a
        call    FallMe
        ani     FLOOR
        jz      RockAt
        call    ShakeHouse
        xra     a
        sta     MyAct
RockAt:
        lxi     h,1
        shld    Monster
        lxi     d,-ROCKTOP
        lhld    MyY
        dad     d
        mov     a,h
        rar                      ; no carry: it is far below the top of the room
        ani     31
        sta     RockPage
        lhld    MyX
        lda     MyAct
        cpi     10
        jnz     RockIsStill
        lda     FrameCount
        rar
        jnc     RockIsStill
        lxi     d,64
        dad     d
RockIsStill:
        shld    MonsterX
        ret
DrawRock:
        mvi     a,TAKENASIS
        sta     PartStep
        lhld    MonsterX
        mvi     a,ROCKWIDE
        call    PlacePart
        lxi     h,BOULDER
        lda     RockPage
        mov     b,a
        mvi     c,$0f            ; its upper half page is empty
        call    PartRow
        call    PartRow
        jmp     PartRow

; A missile. At first it goes backwards, then ever faster forward, and for 50 ticks up or down after him.
SEEKSFOR .eq    17
HUNTFAST .eq    77
ActHunts:
        lxi     h,MyAct
        mov     a,m
        ora     a
        jnz     HuntsOn
        inr     m
        call    FaceHim
        call    Random
        rar
        mvi     a,-26&$ff
        jc      BacksOff
        add     a
BacksOff:
        call    GoAhead
        call    Random
        mvi     b,0
        cpi     85
        jc      GoesUpBy
        mvi     b,-26&$ff
        cpi     170
        jc      GoesUpBy
        mvi     b,-51&$ff
GoesUpBy:
        mov     a,b
        sta     MyYM
HuntsOn:
        lda     MyXM
        mov     b,a
        >WHICHWAY
        mov     a,b
        jnz     HuntsRight
        cma
        inr     a
HuntsRight:
        adi     5
        sta     MyCount          ; only a wall before it matters
        jm      HuntsBack
        cpi     52
        jc      HuntsBack
        mvi     a,HUNTFAST
HuntsBack:
        call    GoAhead
        mvi     b,SEEKSFOR
        call    MyTime
        mvi     a,0
        jnc     HuntsLevel
        lhld    MyY
        xchg
        lhld    SelfY
        mov     a,e
        sub     l
        mov     a,d
        sbb     h
        mvi     b,5
        jc      HuntsDown
        mvi     b,-5&$ff
HuntsDown:
        lda     MyYM
        add     b
        mov     b,a
        sui     121              ; it stays a number with a sign
        cpi     15
        jc      HuntMoves
        mov     a,b
HuntsLevel:
        sta     MyYM
HuntMoves:
        call    MoveMe
        ani     WALL
        rz
        lda     MyCount
        ora     a
        rm
        mvi     a,SND44
        lxi     h,0
        shld    MyXM
        mvi     a,KIND4
        jmp     BecomeKind
