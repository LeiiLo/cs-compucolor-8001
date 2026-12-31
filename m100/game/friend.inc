; Curly at his side. She goes to where he is, or to whoever has just begun to shoot (HerWait frames long): runs until her time is over or she is
; there, and leaps when a wall has held her for four frames. If he is far below she looks for the way down, at the right end of the uppermost
; halls and at the left end of the others. Nothing hurts her. The creatures say where they are by SheAims.
        .do     CORE             ; acts. From 2 on they go on however far he is, see UpdateNext
WAITSBY .eq     2
WALKSTO .eq     3
LEAPSTO .eq     4
        .el
WAITSBY .eq     1
WALKSTO .eq     2
LEAPSTO .eq     3
        .fi
JOINS   .eq     20               ; as the scripts say it: she comes out of him
HERSPEED .eq    38               ; eighths of a pixel in a frame
HERHASTE .eq    5
HERLEAP .eq     -77
HERPULL .eq     8
HOLDSON .eq     3                ; the original's slip: she falls slower where she touches something and he is far away
BURSTAT .eq     22               ; of HerWait
LEAPAT  .eq     19
BURSTFOR .eq    19               ; frames, a shot in every second one
HERSHOT .eq     4+3              ; HERS, at level 3

; From a creature that begins to shoot: she aims at it.
SheAims:
        lhld    MyX
        shld    HerX
        lhld    MyY
        shld    HerY
        call    Random
        ani     7
        adi     25
        sta     HerWait
        ret

ActFriend:
        .do     CORE             ; there she never comes out of him, and the room is one piece
        .el
        lda     MyAct
        ora     a
        rz
        cpi     JOINS
        jz      JoinsHim
        lda     MapWidth         ; she is not on this piece, or has run off it
        add     a
        sui     2
        lxi     h,MyX+1
        cmp     m
        jnc     KnowsWhither
JoinsHim:
        lhld    SelfX
        shld    MyX
        lhld    SelfY
        shld    MyY
        lxi     h,WAITSBY
        shld    MyAct            ; and MyTimer
        lxi     h,0
        shld    MyXM             ; and MyYM
        ret
        .fi

; DE = the place to go to, HL = how high it is.
KnowsWhither:
        lda     HerWait
        ora     a
        lhld    HerX
        xchg
        lhld    HerY
        jnz     HasATarget
        lhld    SelfX
        xchg
        lhld    SelfY
HasATarget:
        push    h
        lxi     h,MyY+1
        lda     SelfY+1
        sub     m
        jc      SheIsBelow
        cpi     20+1             ; more than 10 tiles
        jc      SheIsBelow
        pop     h
        lhld    MyY
        push    h
        .do     CORE             ; that hall ends at row 25
        lxi     d,$f000
        .el
        mov     a,h
        cpi     32               ; of the first 16 rows
        lxi     d,$f000
        jc      SheIsBelow
        lxi     d,0
        .fi
SheIsBelow:
        lhld    MyX              ; C = 0 if it is to the left, else 1. HL = how far
        mvi     c,0
        call    SoFar
        xthl
        push    b
        xchg
        lhld    MyY
        mov     a,l
        sub     e
        mov     l,a
        mov     a,h
        sbb     d
        mov     h,a              ; HL = how far above her
        pop     b
        pop     d                ; and DE = how far to the side
        mvi     b,0
        jc      LooksAhead
        push    h
        lxi     h,64
        dad     d
        xchg
        pop     h
        mov     a,e              ; she looks up if it is steeper than that
        sub     l
        mov     a,d
        sbb     h
        jnc     NotAbove
        mvi     b,2
NotAbove:
        lxi     h,-64
        dad     d
        xchg
LooksAhead:
        mov     a,b
        sta     HerLook
        lda     MyAct
        cpi     WALKSTO
        jz      SheWalks
        jnc     SheSpeeds
; She stands, and slows down.
        push    b
        push    d
        lda     MyXM
        call    WithoutSign
        mov     b,a
        rrc
        rrc
        ani     $3f
        mov     c,a
        rrc
        rrc
        ani     $0f
        add     c
        mov     c,a
        mov     a,b
        sub     c                ; 11 parts of 16
        jz      IsSlow
        dcr     a
IsSlow:
        mov     b,a
        lda     MyXM
        ora     a
        mov     a,b
        jp      SheSlides
        cma
        inr     a
SheSlides:
        sta     MyXM
        pop     d
        pop     b
SheDecides:
        lxi     h,WAITSBY
        shld    MyAct
        lxi     h,-512
        dad     d
        jnc     SheMoves         ; it is within a tile
        mov     a,c
        .do     CORE
        call    FaceRight
        .el
        ora     a
        mvi     a,FACESRIGHT
        jnz     TurnsHer
        xra     a
TurnsHer:
        mov     b,a
        lxi     h,MyBits
        mov     a,m
        ani     $ff-FACESRIGHT
        ora     b
        mov     m,a
        .fi
        call    Random
        ani     15
        adi     5
        mov     h,a              ; frames
        mvi     l,WALKSTO
        shld    MyAct
        xra     a
        sta     MyCount
        jmp     SheMoves
SheWalks:
        lxi     h,MyTimer
        dcr     m
        jz      SheDecides
        lda     MyCount
        cpi     4
        mvi     a,LEAPSTO
        cnc     SheLeaps
SheSpeeds:
        lxi     b,HERSPEED*256+HERHASTE
        call    HastenBy
SheMoves:
        lxi     h,HerWait
        mov     a,m
        ora     a
        jz      NobodyShoots
        dcr     m
        mov     a,m
        cpi     BURSTAT
        jnz     NoBurstYet
        mvi     a,BURSTFOR
        sta     HerBurst
        jmp     NobodyShoots
NoBurstYet:
        cpi     LEAPAT
        jnz     NobodyShoots
        lda     HerFeet
        ani     FLOOR
        jz      NobodyShoots
        call    Random
        cpi     86               ; two times in three
        jc      NobodyShoots
        mvi     a,LEAPSTO
        call    SheLeaps
NobodyShoots:
        lda     HerFeet
        ora     a
        mvi     c,HERPULL
        jz      SheFalls
        push    b
        lhld    SelfX
        xchg
        lhld    MyX
        call    SoFar
        pop     b
        mov     a,h
        cpi     10               ; 5 tiles
        jc      SheFalls
        mvi     c,HOLDSON
SheFalls:
        call    FallMe
        sta     HerFeet
        mov     b,a
        ani     WALL
        lxi     h,MyCount
        jnz     HeldByWall
        mov     m,a
        dcr     m
HeldByWall:
        inr     m
        ani     WALL
        jz      SheIsFree
        xra     a
        sta     MyXM
SheIsFree:
        mov     a,b
        ani     FLOOR
        mov     b,a
        lda     MyAct
        jz      SheIsUp
        cpi     LEAPSTO
        jnz     OnHerFeet
        mvi     a,WAITSBY
        sta     MyAct
OnHerFeet:
        cpi     WALKSTO
        lda     FrameCount
        jz      SheSteps
        xra     a
        jmp     SheSteps
SheIsUp:
        mvi     a,2
SheSteps:
        rrc
        ani     1
        lxi     h,HerLook
        add     m
        call    ShowPicture

; Each second frame of her time she shoots, or each fourth with the Polar Star.
        lxi     h,HerBurst
        mov     a,m
        ora     a
        rz
        dcr     m
        rrc
        rnc
        rar
        jc      ShootsNow
        lda     Rounds           ; he has hers
        ora     a
        rnz
ShootsNow:
        lxi     h,MOSTHIS*SHOTSIZE+Shots
        lxi     d,SHOTSIZE
        mvi     b,HERSHOTS
FreeForHer:
        mov     a,m
        ora     a
        jz      SheShoots
        dad     d
        dcr     b
        jnz     FreeForHer
        ret
SheShoots:
        mvi     a,1
        sta     AnyShots
        lda     Rounds           ; he has either her Machine Gun, or his own Polar Star, and she the other one
        ora     a
        mvi     m,17
        jnz     HasHisStar
        mvi     m,21
HasHisStar:
        inx     h
        >WHICHWAY
        mvi     c,0
        lxi     d,-384
        jz      SheAimsAcross
        mvi     c,2
        lxi     d,384
SheAimsAcross:
        lda     HerLook
        ora     a
        jz      KnowsHerWay
        mov     a,d              ; 2 pixels to the side
        ora     a
        lxi     d,64
        jp      SheAimsUp
        lxi     d,-64
SheAimsUp:
        mvi     c,1
KnowsHerWay:
        mov     m,c
        inx     h
        mvi     m,HERSHOT
        inx     h
        push    h
        lhld    MyX
        dad     d
        xchg
        pop     h
        mov     m,e
        inx     h
        mov     m,d
        inx     h
        lxi     d,96             ; 3 pixels down, or 14 up
        mov     a,c
        dcr     a
        jnz     BesideHer
        lxi     d,-448
BesideHer:
        push    h
        lhld    MyY
        dad     d
        xchg
        pop     h
        mov     m,e
        inx     h
        mov     m,d
        inx     h
        mvi     m,0
        ret

; A = the act.
SheLeaps:
        sta     MyAct
        mvi     a,HERLEAP&$ff
        sta     MyYM
        xra     a
        sta     MyCount
        mvi     a,SND15
        ret
; HL = how far HL and DE are from each other, C = 1 if DE is more.
SoFar:
        mvi     c,0
        mov     a,l
        sub     e
        mov     l,a
        mov     a,h
        sbb     d
        mov     h,a
        rnc
        inr     c
        jmp     Negate

; Of the shot in ThisShot with level A: C = the level, and NZ if the Machine Gun shot it.
WhoseShot:
        mov     c,a
        ani     HERS
        lda     Rounds
        jz      IsHisShot
        dcr     c                ; hers are HERS more
        dcr     c
        dcr     c
        dcr     c
        sui     1                ; and she has the one that he has not
        sbb     a
IsHisShot:
        ora     a
        ret
