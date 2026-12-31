; Omega, at the end of the way along the top of the Sand Zone. It is three things, one right after the other: its shell, which knows
; what all of it does and can be hurt, the machine under that, which is solid, and its legs. The place of the shell is 24 pixels above the
; middle of the whole. Times are frames.
OMEGAHOME .eq   $8600            ; where it comes up first
UNDERGROUND .eq $1d00
RISEBY  .eq     102              ; a pixel in every tick
WILDFROM .eq    140              ; half of the life with which it stays above the ground
OMEGALEAPS .eq  -77&$ff
OMEGAWEIGHT .eq 6
OMEGAHARM .eq   20
; What it does, one after the other. 1 is what the script tells it.
RISES   .eq     2
WAITS   .eq     3
OPENS   .eq     4                ; then it shoots, and shuts
RESTS   .eq     7
ISBELOW .eq     9
LEAPS   .eq     10
ENDING  .eq     11
OmegaActs:                       ; for how long, and what it does then
        .db     255
        .dw     StirsFirst
        .db     15
        .dw     RisesUp
        .db     15
        .dw     ActNothing
        .db     3
        .dw     ActNothing
        .db     62
        .dw     ShootsUp
        .db     3
        .dw     Snaps
        .db     15
        .dw     ActNothing
        .db     15
        .dw     SinksDown
        .db     37
        .dw     ActNothing
        .db     255
        .dw     LeapsOn
        .db     31
        .dw     BreaksUp
        .db     16
        .dw     ShakesOn
        .db     255
        .dw     OmegaGoes

ActOmega:
        lda     MyAct
        ora     a
        jz      PutParts
        call    SeeRival
        call    ShowBoss
        lda     MyLife
        ora     a
        lda     MyAct
        jnz     OmegaLives
        cpi     ENDING
        jnc     OmegaLives
        lxi     h,ENDING
        shld    MyAct            ; and MyTimer
        mvi     a,ENDING
OmegaLives:
        mov     e,a
        add     a
        add     e
        mov     e,a
        mvi     d,0
        lxi     h,OmegaActs-3
        dad     d
        mov     b,m
        inx     h
        mov     e,m
        inx     h
        mov     d,m
        lxi     h,OmegaActed
        push    b
        push    h
        xchg
        pchl
OmegaActed:
        pop     b
        call    MyTime
        cnc     DoesTheNext

; Open it has another picture and another place to stand on, and can be hurt.
        lda     MyAct
        cpi     ISBELOW
        mvi     a,0
        jz      PutParts
        lda     MyAct
        sui     OPENS
        cpi     3
        sbb     a
        mov     b,a              ; $ff if it is open
        ani     16-36
        adi     36
        sta     KindTable+OMEGATOP
        mov     a,b
        ani     1
        call    ShowPicture
        lda     MyCount
        ora     b
        mvi     a,BUSY
        jz      HurtsNotNow
        mvi     a,BUSY+SHOOTABLE+4
HurtsNotNow:
        sta     KindTable+OMEGAFLAGS
; Where the others are. In the sand the legs are as high as its middle, on the ground 8 pixels lower, and 24 where it leaps, but never in
; the ground.
        lxi     b,3
        xra     a
        sta     LeapsAbove
        lda     MyCount
        ora     a
        jz      HaveLegs
        inr     c
        lda     MyAct
        cpi     LEAPS
        jnz     HaveLegs
; It leaps 5 lines and more in a frame, so nobody sees that it is drawn at whole pages.
        lhld    MyY
        push    b
        call    ToPixels
        pop     b
        mov     a,l
        sui     4
        ani     6
        sta     LeapsAbove
        lda     MyYM
        ral
        mov     a,b
        ral
        mov     b,a              ; stretched while it rises
        lda     MyY+1
        mov     c,a
        mvi     a,$19
        sub     c
        mvi     c,6
        cmp     c
        jnc     HaveLegs
        mov     c,a
HaveLegs:
        lda     KindTable+LEGSPICTURE
        add     b
        mov     b,a
        lxi     d,2*THINGSIZE+THINGX
        call    PutPart
        mvi     c,3
        lda     KindTable+MACHINEPICTURE
        jmp     PutMachine
; None of it is to be seen.
PutParts:
        sta     MyPicture
        mov     b,a
        lxi     d,2*THINGSIZE+THINGX
        call    PutPart
        xra     a
PutMachine:
        mov     b,a
        lxi     d,THINGSIZE+THINGX
; The thing DE after my slot is where I am, but C half tiles further down, and shows picture B.
PutPart:
        lhld    Slot
        dad     d
        push    b
        xchg
        lxi     h,MyX
        mvi     b,4
        call    CopyBytes
        pop     b
        xchg
        dcx     h
        mov     a,m
        add     c
        mov     m,a
        inx     h
        inx     h
        inx     h
        mov     m,b
        ret

DoesTheNext:
        lxi     h,MyTimer
        mvi     m,0
        dcx     h
        inr     m
        mov     a,m
        cpi     WAITS
        jz      HasRisen
        cpi     RESTS
        jz      HasShut
        cpi     ISBELOW+1
        rnz
        call    Random           ; it comes up again up to 64 pixels from where it did first
        mov     l,a
        ani     15
        adi     /OMEGAHOME-$800
        mov     h,a
        jmp     RisesAt
StirsFirst:
        lxi     h,OMEGAHOME
RisesAt:
        shld    MyX
        lxi     h,UNDERGROUND
        shld    MyY
        lxi     h,RISES
        shld    MyAct            ; and MyTimer
        ret
HasRisen:
        lda     MyLife
        cpi     WILDFROM+1
        rnc
        mvi     m,OPENS
        mvi     a,1
        sta     MyCount
        ret
HasShut:
        lda     MyCount
        ora     a
        rz
        lxi     h,LEAPS
        shld    MyAct            ; and MyTimer
        mvi     a,OMEGALEAPS
        sta     MyYM
        call    FaceHim
        mvi     a,13
        jmp     GoAhead

RisesUp:
        lxi     d,-RISEBY
        jmp     ThroughTheSand
SinksDown:
        lxi     d,RISEBY
ThroughTheSand:
        lhld    MyY
        dad     d
        shld    MyY
ShakesOn:
        lda     FrameCount
        rrc
        rnc
        jmp     ShakeHouse
LeapsOn:
        mvi     c,OMEGAWEIGHT
        >FALLSTO
        rz
        lxi     h,OPENS
        shld    MyAct            ; and MyTimer
        jmp     HitsGround

; It shoots balls into the air, until a missile of his bursts. On the ground they are fewer. There are half as many as in the original, 10 and
; 3: with more of them too few pictures could be shown.
ShootsUp:
        lda     HasBurst
        ora     a
        jnz     HadEnough
        lxi     b,13*256+27
        lda     MyCount
        ora     a
        lda     MyTimer
        jnz     WildShoots
        rrc
        rc
        sui     3
        cpi     10
        rnc
        jmp     SendsBall
WildShoots:
        lxi     b,17*256+35
        sui     2
        cpi     13
        jz      TheLastBall
        ani     $fb              ; 0 or 4
        rnz
        jmp     SendsBall
TheLastBall:
        call    SendsBall
HadEnough:
        mvi     a,254
        sta     MyTimer
        ret
; B is how fast it is to a side at most, and C twice that and one more.
SendsBall:
        call    Random
        ani     63
        cmp     c
        jnc     SendsBall
        sub     b
        mov     e,a
        push    d
        call    StoreMe
        lxi     h,MyY+1
        inr     m
        mvi     a,SND39
        pop     d
        mvi     d,-42&$ff
        mvi     b,KIND48
        jmp     SendStored

; Who stands in it then is hurt.
Snaps:
        lda     MyTimer
        dcr     a
        rnz
        call    Touches
        jmp     HurtsBadly

BreaksUp:
        call    ShakesOn
        call    SmokeHere
        lda     MyTimer
        ani     3
        mvi     a,SND52
        rz
        ret
OmegaGoes:
        pop     h                ; OmegaActed
        pop     b
        xra     a
        call    PutParts
        lhld    Slot
        lxi     d,THINGSIZE
        dad     d
        mvi     m,0
        dad     d
        mvi     m,0
        jmp     RemoveMe

; What is solid of it. He is hurt by it when it comes down on him.
ActMachine:
        lda     MyPicture
        ora     a
        rz
        call    TakesPlace
        lhld    Slot
        lxi     d,THINGACT-THINGSIZE
        dad     d
        mov     a,m
        cpi     LEAPS
        rnz
        inx     h
        inx     h
        inx     h
        mov     a,m
        dcr     a
        rm
        lda     Touching
        ani     FLOOR
        rz
        call    Touches
HurtsBadly:
        mvi     a,OMEGAHARM
        jc      HarmHim
        ret
OMEGAFLAGS .eq  KINDSIZE*KIND1100+KINDFLAGS
OMEGATOP .eq    KINDSIZE*KIND1101+KINDBOX+1
MACHINEPICTURE .eq KINDSIZE*KIND1101+KINDPICTURE
LEGSPICTURE .eq KINDSIZE*KIND1102+KINDPICTURE

; One of its balls bounces from the walls, and twice from the ground. One in five cannot be broken, looks so, and does not bounce there.
ActBalls:
        lda     ScriptOn         ; it is beaten, or he is
        ora     a
        jnz     RemoveMe
        lda     MyAct
        ora     a
        jnz     BallFlies
        inr     a
        sta     MyAct
        call    Random
        cpi     51
        sbb     a
        ani     UNHURT+FACESRIGHT ; so that Kept has room for both kinds
        lxi     h,MyBits
        ora     m
        mov     m,a
BallFlies:
        lda     MyBits
        ani     UNHURT
        mvi     a,0
        jz      BallLooks
        inr     a
BallLooks:
        call    ShowPicture
        lda     FrameCount       ; it gets faster in 13 of 16 frames, evenly
        mov     b,a
        add     a
        add     b
        ani     15
        mov     b,a
; High up there is nothing to touch, and every second frame is enough.
        lda     MyY+1
        cpi     22               ; half tiles
        jnc     BallMayTouch
        lda     MyX+1
        sui     118
        cpi     149-118
        jnc     BallMayTouch
        lxi     h,MyAct
        mov     a,m
        mvi     m,GLIDES+1
        ani     GLIDES
        mvi     a,1              ; its first frame up there
        jz      BallGlides
        mov     a,b
        cpi     6
        sbb     a
        adi     2
BallGlides:
        lxi     h,MyYM
        add     m
        mov     m,a
        mov     b,a
        dcx     h
        mov     c,m
        lxi     h,MyX
        call    GlideBy
        mov     c,b
        jmp     GlideBy
BallMayTouch:
        mvi     a,1
        sta     MyAct
        mov     a,b
        cpi     3
        sbb     a
        inr     a
        mov     c,a
        call    FallMe
        mov     b,a
        ani     WALL
        jz      NoWallHit
        lxi     h,MyXM
        xra     a
        sub     m
        mov     m,a
NoWallHit:
        mov     a,b
        ani     FLOOR
        rz
        mvi     a,-13&$ff
        sta     MyYM
        lxi     h,MyCount
        inr     m
        lda     MyBits
        ani     UNHURT
        jnz     RemoveMe
        mov     a,m
        cpi     3
        rc
        jmp     RemoveMe
