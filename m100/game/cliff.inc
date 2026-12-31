; The Outer Wall and what lives there, the dragon, Itoh and the Little family.
; Kazuma, or he himself when a script leads him. 0: stands, 5: turns his back, any other: walks.
WALKSBY .eq     26               ; eighths of a pixel in a frame
ActKazuma:
        lda     MyAct
        ora     a
        mov     b,a
        jz      StandsSo
        mvi     b,2
        cpi     5
        jz      StandsSo
        lda     FrameCount
        rrc
        ani     1
        push    psw
        mvi     a,WALKSBY
        call    GoAhead
        pop     psw
        jmp     PersonIsSo
StandsSo:
        xra     a
        sta     MyXM
        mov     a,b
PersonIsSo:
        call    ShowPicture
        mvi     c,CRITTERFALL
        jmp     FallMe

; The dragon stands. 10: it flies to and fro about a place above it. 20: it flies away to the right.
DRAGONRISES .eq 4*32
DRAGONLEFT .eq  6*32
DRAGONUP .eq    16*32
DRAGONFAST .eq  77
DRAGONGAINS .eq 5
ActDragon:
        lxi     h,MyAct
        mov     a,m
        ora     a
        jnz     DragonFlies
        inr     m
        lhld    MyY
        lxi     d,-DRAGONRISES
        dad     d
        shld    MyY
        ret
DragonFlies:
        cpi     10
        rc
        jnz     IsFlying
        inr     m
        lhld    MyX
        lxi     d,-DRAGONLEFT
        dad     d
        shld    DragonX
        lhld    MyY
        lxi     d,-DRAGONUP
        dad     d
        shld    DragonY
        xra     a
        sta     MyYM
IsFlying:
        lxi     h,MyTimer
        inr     m
        mov     b,m
        lda     MyAct
        cpi     20
        jnc     FliesAway
        mov     a,b
        ani     3
        mvi     c,1
        jnz     HoversSo
        inr     c                ; 1.28 a frame
HoversSo:
        push    b
        lxi     h,MyX
        lxi     d,DragonX
        lda     MyXM
        call    SwingsTo
        sta     MyXM
        pop     b
        mov     a,b
        rrc
        jmp     BeatsWings
FliesAway:
        push    b
        lxi     b,DRAGONFAST*256+DRAGONGAINS
        lda     MyXM
        call    Quicken
        sta     MyXM
        pop     b
        mov     a,b
        ani     1
        adi     2
        mov     c,a              ; 2.56 a frame
        mov     a,b
BeatsWings:
        ani     1
        inr     a
        push    b
        call    ShowPicture
        pop     b
        lxi     h,MyY
        lxi     d,DragonY
        lda     MyYM
        call    SwingsTo
        sta     MyYM
        jmp     Drift
; A = the speed A, by C more toward the place at DE from that at HL.
SwingsTo:
        push    psw
        call    WayTo
        pop     psw
        add     c
        ret
        .in     game/wayto.inc

; A Night Spirit waits unseen until he is at its height. Then it comes from 15 rows above or below there, swings about him, and now and then
; spits 11 eyes. When he is further than that from its place it goes home. MyCount is the row of its place on the whole wall.
SPIRITSEES .eq  8
SPIRITFROM .eq  30               ; half tiles
SPIRITFAST .eq  51
SPIRITGAINS .eq 4
HOMEGAINS .eq   10
REBOUNDS .eq     26
WAITSFOR .eq    63
OPENSFOR .eq    16               ; and as long it spits
ActSpirit:
        lda     MyAct
        ora     a
        jnz     SpiritIsAwake
        sta     MyPicture
        lxi     h,MyBits
        mov     a,m
        ori     UNTOUCHED
        mov     m,a
        mvi     b,SPIRITSEES
        mov     c,b
        lhld    MyY
        xchg
        lhld    SelfY
        call    IsWithin
        rnc
        lxi     h,MyBits
        mov     a,m
        ani     $ff-UNTOUCHED
        mov     m,a
        ani     FACESRIGHT
        push    psw
        call    PieceTop
        mov     b,a
        lda     MyY+1
        ora     a
        rar
        add     b
        sta     MyCount
        lxi     h,1
        shld    MyAct            ; and MyTimer
        dcr     l
        mov     a,l
        sta     MyYM
        pop     psw
        lda     MyY+1
        jz      FromAbove
        adi     2*SPIRITFROM
FromAbove:
        sui     SPIRITFROM
        sta     MyY+1
        jmp     StaysInPiece
SpiritIsAwake:
        call    PieceTop
        mov     b,a
        lda     MyCount
        sub     b
        add     a
        mov     d,a              ; its place in this piece, or beyond it
        mvi     e,$80
        xchg
        shld    HomeY
        lda     SelfY+1
        sub     h
        adi     SPIRITFROM
        cpi     2*SPIRITFROM
        lxi     h,MyAct
        jc      HeIsInReach
        mvi     m,4
        jmp     SpiritActs
HeIsInReach:
        mov     a,m
        cpi     4
        jnz     SpiritActs
        lxi     h,2
        shld    MyAct
SpiritActs:
        lda     MyAct
        lxi     d,SelfY
        mvi     c,SPIRITGAINS
        cpi     4
        jnz     StaysWithHim
        lxi     d,HomeY
        mvi     c,HOMEGAINS
StaysWithHim:
        push    psw
        lxi     h,MyY
        call    WayTo
        mvi     b,SPIRITFAST
        lda     MyYM
        call    Quicken
        sta     MyYM
        call    MoveSlowed
        ani     FLOOR+CEILING
        jz      SpiritSwings
        ani     FLOOR
        mvi     a,-REBOUNDS
        jnz     SpiritBounces
        mvi     a,REBOUNDS
SpiritBounces:
        sta     MyYM
SpiritSwings:
        call    StaysInPiece
        pop     psw
        cpi     4
        mvi     b,1
        jz      SpiritShows
        mov     b,a
        dcr     b
SpiritShows:
        push    psw
        mov     a,b
        call    ShowPicture
        pop     psw
        cpi     4
        rz
        cpi     1
        mvi     b,WAITSFOR+1
        jz      SpiritCounts
        mvi     b,OPENSFOR+1
SpiritCounts:
        push    psw
        call    MyTime
        jc      SpiritGoesOn
        mvi     m,1              ; this frame is the first of the next
        lxi     h,MyAct
        inr     m
        mov     a,m
        cpi     4
        jnz     SpiritGoesOn
        mvi     m,1
SpiritGoesOn:
        pop     psw
        lda     MyAct
        cpi     3
        rnz
        lda     MyTimer          ; 11 in 16 frames
        mov     b,a
        add     a
        add     a
        add     b
        add     a
        add     b
        adi     5
        ani     15
        cpi     11
        rnc
        mvi     a,SND21
        call    Random
        mov     d,a
        ani     63
        adi     14               ; it turns back a third of a frame early here
        mov     e,a
        call    Random
        ani     63
        cpi     51
        jc      EyeGoesDown
        sui     32
EyeGoesDown:
        sui     25
        mov     d,a
        mvi     a,KIND214
        jmp     SendThing
; Not beyond the ends of this piece: there it is out of sight, and waits.
StaysInPiece:
        lda     MapHeight
        add     a
        dcr     a
        mov     b,a
        lxi     h,MyY+1
        mov     a,m
        cmp     b
        rc
        ora     a
        mov     m,b
        rp
        mvi     m,0
        ret
; A = the row of the whole wall with which this piece begins.
PieceTop:
        lda     Stage
        adi     #PieceTops-STAGEOSIDE
        mov     l,a
        mvi     a,0
        aci     /PieceTops-STAGEOSIDE
        mov     h,a
        mov     a,m
        ret
PieceTops .db   0,16,50,80,106,132

; What it spits: it flies to the right through everything, turns back, and bursts at the wall.
EYETURNS .eq    4
ActEye:
        lda     FrameCount
        ani     1
        call    ShowPicture
        lxi     h,MyXM
        mov     a,m
        ora     a
        jp      EyeIsSlower
        cpi     -128+EYETURNS&$ff
        jc      EyeFlies         ; as fast as we can say
EyeIsSlower:
        sui     EYETURNS
        mov     m,a
EyeFlies:
        mov     a,m
        ora     a
        jp      Drift
        call    MoveMe
        ora     a
        jnz     EyeBursts
        lda     MyX+1
        cpi     $e0              ; there was no wall
        jnc     RemoveMe
        ret
EyeBursts:
        call    SmokeHere
        mvi     a,SND28
        jmp     RemoveMe

; A Sandcroc bites who stands on it, sticks out, solid, until it is hit, and sinks. MyTimer: 0 it waits, CROCBITES, CROCISOUT until it is
; hit, up to CROCISGONE, and then it stays away until CROCRETURNS.
CROCSEES .eq    12
CROCHARM .eq    15
CROCSNAPS .eq   4
CROCBITES .eq   8
CROCISOUT .eq   9
CROCISGONE .eq  19
CROCRETURNS .eq 50
CrocPictures .db 0,0,0,0,0,1,1,2,2,3,2,2,2,2,2,1,1,1,1
ActCroc:
        lxi     h,MyAct          ; the first time: its middle is 8 pixels higher than the map has it, as its box and its pictures are
        mov     a,m
        ora     a
        jnz     CrocIsRaised
        inr     m
        lxi     h,MyY+1
        dcr     m
CrocIsRaised:
        lxi     h,MyTimer
        mov     a,m
        ora     a
        jz      CrocWaits
        cpi     CROCISOUT
        jnz     CrocGoesOn
        lda     MyShock
        ora     a
        jz      CrocIsThere
CrocGoesOn:
        inr     m
        mov     a,m
        cpi     CROCRETURNS
        jc      CrocIsThere
        mvi     m,0
CrocIsThere:
        mov     a,m
CrocShows:
        push    psw
        cpi     CROCISGONE
        jc      CrocIsSeen
        xra     a
CrocIsSeen:
        mov     e,a
        mvi     d,0
        lxi     h,CrocPictures
        dad     d
        mov     a,m
        call    ShowPicture
        pop     psw
        lxi     h,MyBits
        cpi     CROCISOUT
        jc      CrocIsBelow
        cpi     CROCISGONE
        jc      CrocHolds
CrocIsBelow:
        mov     b,a
        mov     a,m
        ori     UNTOUCHED
        mov     m,a
        mov     a,b
        cpi     CROCSNAPS
        mvi     a,SND34
        rz
        mov     a,b
        cpi     CROCBITES
        rnz
        call    Touches
        rnc
        mvi     a,CROCHARM
        jmp     HarmHim
CrocHolds:
        mov     a,m
        ani     $ff-UNTOUCHED
        mov     m,a
        jmp     TakesPlace
CrocWaits:
        lda     Touching
        ani     FLOOR
        mvi     b,CROCSEES
        lxi     d,16             ; its middle is 8 higher than there
        cnz     HeIsNear
        mvi     a,0
        jnc     CrocShows
        inr     a
        sta     MyTimer
        jmp     CrocShows

; The Littles stand, move an ear, or go a few steps. 0: it stands. 1: an ear. 2: it walks.
LITTLEWALKS .eq 13
ActLittle:
        lda     MyAct
        ora     a
        jnz     LittleMoves
        call    ShowPicture
        call    Random
        cpi     26
        rnc
        lxi     h,1
        cpi     13
        jnc     LittleBegins
        rrc
        mvi     l,2
        push    psw
        ani     3
        mov     h,a              ; up to so many frames less
        pop     psw
        lxi     d,MyBits
        ldax    d
        jc      LittleBegins
        xri     FACESRIGHT
        stax    d
LittleBegins:
        shld    MyAct            ; and MyTimer
        ret
LittleMoves:
        dcr     a
        mvi     b,3
        jz      LittleIsSeen
        mvi     a,LITTLEWALKS
        call    GoAhead
        call    MoveMe
        ani     WALL
        lxi     h,MyBits
        mvi     a,FACESRIGHT
        jz      LittleGoesOn
        xra     m
        mov     m,a
LittleGoesOn:
        mvi     b,10
LittleIsSeen:
        lda     MyTimer
        cma
        rrc
        ani     1
        push    b
        call    ShowPicture
        pop     b
        call    MyTime
        rc
        lxi     h,0
        shld    MyAct
        ret

; Itoh. 10: he is frightened. 20: he leaps back, and shakes where he lands.
ITOHSPEED .eq   -51*256+26
ActItoh:
        lda     MyAct
        ora     a
        jz      ShowPicture
        push    psw
        mvi     a,1
        call    ShowPicture
        pop     psw
        cpi     20
        rc
        jz      ItohLeaps
        cpi     30
        jz      ItohShakes
ItohFlies:
        mvi     c,10
        call    FallMe
        ani     FLOOR
        rz
        mvi     a,30
        sta     MyAct
        ret
ItohLeaps:
        inr     a
        sta     MyAct
        lxi     h,ITOHSPEED
        shld    MyXM             ; and MyYM
        jmp     ItohFlies
ItohShakes:
        lxi     h,MyX
        mov     a,m
        xri     64
        mov     m,a
        ret

; A Hoppy sits on the rock to its left. When he is not too far above or below it opens its eye, leaps, and comes back to the rock at a place
; that is nearer to him.
HOPPYSEES .eq   127
HOPPYFAST .eq   90
HOPPYMOST .eq   77
HOPPYWAY .eq    8
ActHoppy:
        lda     MyAct
        dcr     a
        jz      HoppyCrouches
        jm      HoppySits
        dcr     a
        jz      HoppyLeaps
        mvi     a,1              ; it is back
        call    ShowPicture
        mvi     b,5
        call    MyTime
        rc
        lxi     h,0
        shld    MyAct
        ret
HoppySits:
        xra     a
        call    ShowPicture
        mvi     b,HOPPYSEES
        mov     c,b
        lhld    MyY
        xchg
        lhld    SelfY
        call    IsWithin
        rnc
        lxi     h,1
        shld    MyAct            ; and MyTimer
        ret
HoppyCrouches:
        mvi     a,1
        call    ShowPicture
        mvi     b,4
        call    MyTime
        rc
        lxi     h,2
        shld    MyAct
        mvi     a,HOPPYFAST
        sta     MyXM
        mvi     a,SND30
        ret
HoppyLeaps:
        mvi     a,2
        call    ShowPicture
        lxi     h,MyTimer
        inr     m
        mov     a,m
        ani     3
        mvi     c,-7&$ff
        jnz     HoppySlows
        inr     c                ; 6.72 a frame
HoppySlows:
        mvi     b,HOPPYFAST
        lda     MyXM
        ora     a
        jp      HoppyIsRising
        mvi     b,HOPPYMOST
HoppyIsRising:
        call    Quicken
        sta     MyXM
        lxi     h,MyY
        lxi     d,SelfY
        mvi     c,HOPPYWAY
        xra     a
        call    SwingsTo
        sta     MyYM
        call    MoveMe
        ani     WALL
        rz
        lda     MyXM
        ora     a
        rp                       ; the wall to its right does not matter
        xra     a
        sta     MyXM
        sta     MyYM
        lxi     h,3
        shld    MyAct
        ret
