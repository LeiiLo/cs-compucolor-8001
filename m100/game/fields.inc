; What lives in the Plantation.
        .in     game/wayto.inc

        .do     PIGNONS          ; nobody is left there
        .el
; Its guard stands until a script has it leap, act 10. A Droll that is hit leaps towards its first place, MyCount in half tiles, and throws a
; blade at him when it begins to fall. 11: it is in the air, and MyTimer is 1 once it has thrown. 12: it has landed.
DROLLUP .eq     -77&$ff
DROLLFAR .eq    26
DROLLWAITS .eq    4
DROLLHAND .eq   -10*32
ActDroll:
        lda     MyCount
        ora     a
        jnz     DrollHasPlace
        call    HalfTile
        sta     MyCount
DrollHasPlace:
        lda     MyShock
        ora     a
        lxi     h,MyAct
        jz      ActGuard
        mov     a,m
        ora     a
        jnz     ActGuard
        mvi     m,10
ActGuard:
        lda     MyAct
        cpi     11
        jz      DrollIsUp
        jnc     DrollLands
        ora     a
        jnz     DrollCrouches
        sta     MyXM
        call    FaceHim
        xra     a
        call    ShowPicture
        jmp     DrollFalls
DrollCrouches:
        mvi     a,1
        call    ShowPicture
        mvi     b,DROLLWAITS
        call    MyTime
        jc      DrollFalls
        lxi     h,11
        shld    MyAct            ; and MyTimer
        mvi     a,DROLLUP
        sta     MyYM
        call    IsGuard
        mvi     a,DROLLFAR
        jz      GuardGoesAhead
        call    HalfTile
        mov     b,a
        lda     MyCount
        cmp     b
        mvi     a,-DROLLFAR&$ff
        jc      DrollGoes
        jz      DrollGoes
        mvi     a,DROLLFAR
DrollGoes:
        sta     MyXM
        jmp     DrollFalls
GuardGoesAhead:
        call    GoAhead
        jmp     DrollFalls
DrollIsUp:
        lda     MyYM
        ora     a
        mvi     a,2
        jm      DrollIsSeen
        call    IsGuard
        mvi     a,2
        jz      DrollIsSeen
        lxi     h,MyTimer
        mov     a,m
        ora     a
        mvi     m,1
        cz      DrollThrows
        mvi     a,3
DrollIsSeen:
        call    ShowPicture
        call    DrollFalls
        ani     FLOOR
        rz
        lxi     h,12
        shld    MyAct
        ret
DrollLands:
        xra     a
        sta     MyXM
        inr     a
        call    ShowPicture
        mvi     b,DROLLWAITS
        call    MyTime
        jc      DrollFalls
        lxi     h,0
        shld    MyAct
DrollFalls:
        call    IsGuard
        mvi     c,10
        jz      FallMe
        mvi     c,14
        jmp     FallMe
DrollThrows:
        call    StoreMe
        lxi     d,DROLLHAND
        call    BobBy
        call    AimAtHim
        mov     a,e
        add     a
        mov     e,a
        mov     a,d
        add     a
        mov     d,a
        mvi     b,KIND273
        .fi
ThrowsIt:
        call    SendStored
        mvi     a,SND39
        ret
        .do     PIGNONS
        .el
; Z if Me is a guard.
IsGuard:
        lda     MyKind
        .do     LAKE
        cpi     KIND228
        .el
        ora     a                ; there is none in part B
        .fi
        ret
; A = the half tile across that Me is nearest to.
HalfTile:
        lhld    MyX
        lxi     d,128
        dad     d
        mov     a,h
        ret

; What a Droll throws flies straight on to a wall.
ActBlade:
        lda     FrameCount
        ani     3
        cpi     3
        jnz     BladeTurns
        xra     a
BladeTurns:
        call    ShowPicture
        call    MoveMe
        ora     a
        rz
        call    SmokeHere
        jmp     RemoveMe
        .fi

        .do     LAKE
; A Gunfish. 0: it waits, for as long as chance has it. 1: it counts while he is near. 2: it fills its cheeks. 3: it spits, six times.
FISHBOBS .eq    5
FISHSEES .eq    127
FISHWAITS .eq   26
FISHPUFFS .eq   7
FISHSPITS .eq   19
SPITS   .eq     51
SPITUP  .eq     -8*32
ActFish:
        lda     MyAct
        ora     a
        jnz     FishSwims
        call    Random
        ani     7
        rnz
        lxi     h,1
        shld    MyAct
        mov     a,l
FishSwims:
        dcr     a
        call    ShowPicture
        mvi     b,FISHBOBS
        call    Bobs
        dad     h
        xchg
        call    BobBy
        lda     MyAct
        sui     2
        jz      FishSwells
        jnc     FishIsSpitting
        call    FaceHim
        mvi     b,FISHSEES
        lxi     d,160*256+32
        call    HeIsNear
        rnc
        mvi     b,FISHWAITS
        jmp     FishGoesOn
FishSwells:
        mvi     b,FISHPUFFS
FishGoesOn:
        call    MyTime
        rc
        mvi     m,0
        dcx     h
        inr     m
        ret
FishIsSpitting:
        mvi     b,FISHSPITS
        call    MyTime
        jc      FishAims
        lxi     h,1
        shld    MyAct
        ret
FishAims:
        sui     3                ; the first, the fourth and so on
        jp      FishAims
        cpi     -2
        rnz
        call    StoreMe
        lxi     d,SPITUP
        call    BobBy
        >WHICHWAY
        lxi     h,-8*32
        lxi     d,-SPITS*256-SPITS
        jz      SpitsLeft
        lxi     h,8*32
        lxi     d,-SPITS*256+SPITS
SpitsLeft:
        push    d
        xchg
        lhld    MyX
        dad     d
        shld    MyX
        pop     d
        mvi     b,KIND237
        jmp     ThrowsIt

; What it spits bursts at the rock, or when it falls back into the water.
ActSpit:
        mvi     c,5
        call    FallMe
        ora     a
        jnz     SpitBursts
        mvi     b,4
        call    MyTime
        rc
        call    MyWater
        rz
SpitBursts:
        mvi     a,SND21
        jmp     RemoveMe
; NZ if the middle of Me is in the water.
MyWater:
        lda     MyX+1
        inr     a
        ora     a
        rar
        mov     b,a
        lda     MyY+1
        inr     a
        ora     a
        rar
        mov     c,a
        call    AttrAt
        ani     $20
        ret

        .fi
; An Orangebell flies from wall to wall, and up and down. It brings eight bats that fly around where it is.
BELLFAST .eq    13
BELLBOBS .eq    20
BELLSBATS .eq   8
ActBell:
        lxi     h,MyAct
        mov     a,m
        ora     a
        jnz     BellFlies
        inr     m
        mvi     b,BELLSBATS
BringsBats:
        push    b
        lxi     d,0
        mvi     a,KIND233
        call    SendThing
        pop     b
        dcr     b
        jnz     BringsBats
BellFlies:
        call    BeatsWings
        mvi     a,BELLFAST
        call    GoAhead
        xra     a
        sta     MyYM
        call    MoveMe
        ani     WALL
        cnz     TurnsBack
        lhld    MyX
        shld    BellX
        lhld    MyY
        shld    BellY
        mvi     b,BELLBOBS
        call    Bobs
        xchg
; Up or down by DE.
BobBy:
        lhld    MyY
        dad     d
        shld    MyY
        ret
; HL = how far down Me goes in this frame, or up, who bobs up and down in 4 times B frames.
Bobs:
        lxi     h,MyCount
        inr     m
        mov     a,b
        add     a
        add     a
        cmp     m
        jnz     BobsOn
        mvi     m,0
BobsOn:
        mov     a,m
        sub     b
        sub     b
        call    WithoutSign
        sub     b
        mov     e,a
        ral
        sbb     a
        mov     d,a
        mov     a,e
        call    ToPlace
        dad     d                ; 5 times that
        ret
TurnsBack:
        lxi     h,MyBits
        mvi     a,FACESRIGHT
        xra     m
        mov     m,a
        ret
; Two pictures in turn, and each for two frames.
BeatsWings:
        lda     FrameCount
        rrc
        ani     1
        jmp     ShowPicture

; A bat flies through all, about a place as far above or below the Orangebell as chance had it. When he is below it, it falls to the floor, act 2,
; and does so again only after some time. MyCount: how much lower, in pixels.
BATFLIES .eq    GLIDES+1
BATFAST .eq     51
BATRESTS .eq    19               ; turns
ActLampBat:
        lda     MyAct
        cpi     2
        jz      BatFalls
        ora     a
        jnz     BatIsUp
        mvi     a,BATFLIES
        sta     MyAct
        call    Somewhat
        sta     MyXM
        call    Somewhat
        sta     MyYM
        call    Somewhat
        sta     MyCount
BatIsUp:
        call    BeatsWings
        call    Random
        ani     1
        adi     2                ; 2.56 a turn
        lxi     h,MyX
        lxi     d,BellX
        mov     c,a
        lda     MyXM
        call    Chases
        sta     MyXM
        lda     MyCount
        call    ToPlace
        dad     h
        dad     h
        dad     h
        xchg
        lhld    BellY
        dad     d
        shld    BatY
        lxi     h,MyY
        lxi     d,BatY
        mvi     c,10
        lda     MyYM
        call    Chases
        sta     MyYM
        call    Drift
        lxi     h,MyTimer
        mov     a,m
        ora     a
        jz      BatLooks
        dcr     m
        ret
BatLooks:
        mvi     b,8
        lxi     d,176
        call    HeIsNear
        rnc
        lxi     h,MyXM
        mov     a,m
        ral
        mov     a,m
        rar
        mov     m,a
        ral
        mov     a,m
        rar
        mov     m,a
        xra     a
        sta     MyYM
        mvi     a,2
        sta     MyAct
        ret
BatFalls:
        call    ShowPicture
        mvi     c,10
        call    FallMe
        ani     FLOOR
        rz
        lxi     h,BATRESTS*256+BATFLIES
        shld    MyAct
        lxi     h,MyXM
        mov     a,m
        add     a
        mov     m,a
        ret
; A = the speed A, by C more towards the place at DE from that at HL.
Chases:
        push    psw
        call    WayTo
        pop     psw
        mvi     b,BATFAST
        jmp     Quicken
; A = -32 to 31.
Somewhat:
        call    Random
        ani     63
        sui     32
        ret

        .do     PIGNONS
        .el
; A Midorin stands, blinks, act 1, or runs, act 2, both with the same chance.
MIDORINRUNS .eq 51
ActMidorin:
        lda     MyAct
        ora     a
        jnz     MidorinMoves
        sta     MyXM
        call    ShowPicture
        call    Random
        cpi     52
        jnc     MidorinFalls
        lxi     h,3*256+1
        cpi     26
        jc      MidorinBegins
        mov     b,a
        ani     4
        call    FaceRight
        mov     a,b
        ani     3
        adi     16
        mov     h,a
        mvi     l,2
MidorinBegins:
        shld    MyAct            ; and MyTimer
        jmp     MidorinFalls
MidorinMoves:
        dcr     a
        mvi     a,1
        jz      MidorinIsSeen
        mvi     a,MIDORINRUNS
        call    GoAhead
        lda     FrameCount
        ani     1
        add     a
MidorinIsSeen:
        call    ShowPicture
        lxi     h,MyTimer
        dcr     m
        jnz     MidorinFalls
        xra     a
        sta     MyAct
MidorinFalls:
        mvi     c,5
        call    FallMe
        ani     WALL
        rz
        jmp     TurnsBack
        .fi

        .do     LAKE
; A Stumpy. BLINKS: it hovers, since the frame MyCount. STUMPYDARTS: it flies to where he was, and off what it meets.
STUMPYDARTS .eq GLIDES+1
HOVERS  .eq     14
DARTS   .eq     8                ; turns
ActStumpy:
        lxi     h,MyAct
        mov     a,m
        cpi     STUMPYDARTS
        jz      StumpyFlies
        ora     a
        mvi     m,BLINKS
        lda     FrameCount
        lxi     h,MyCount
        jnz     StumpyHovers
        mov     m,a
StumpyHovers:
        sub     m
        push    psw
        lda     FrameCount
        rrc
        rrc
        ani     1
        call    ShowPicture
        pop     psw
        cpi     HOVERS
        rc
        lxi     h,STUMPYDARTS
        shld    MyAct            ; and MyTimer
        call    AimAtHim
        push    d
        call    ALittle
        pop     d
        add     e
        sta     MyXM
        push    d
        call    ALittle
        pop     d
        add     d
        sta     MyYM
        ret
; A = -4 to 3.
ALittle:
        call    Random
        ani     7
        sui     4
        ret
StumpyFlies:
        call    BeatsWings
        call    MyWater
        mvi     a,-26
        jnz     StumpyRises
        lda     MyYM
StumpyRises:
        sta     MyYM
        push    psw
        call    MoveMe
        pop     b
        push    psw
        ani     FLOOR+CEILING
        mov     a,b
        jz      StumpyGoesOn
        cma
        inr     a
StumpyGoesOn:
        sta     MyYM
        pop     psw
        ani     WALL
        jz      StumpyCounts
        lxi     h,MyXM
        xra     a
        sub     m
        mov     m,a
StumpyCounts:
        mvi     b,DARTS
        call    MyTime
        rc
        lxi     h,BLINKS
        shld    MyAct            ; and MyTimer
        lda     FrameCount
        sta     MyCount
        ret

        .do     PIGNONS
        .el
; Who has a part in a scene: his first picture, and from act 2 on his second. 10: he is struck down, and his only picture is that he lies there.
ActPlayer:
        lxi     h,MyAct
        mov     a,m
        cpi     10
        jnz     PlaysOn
        mvi     m,1
        mvi     a,SND71
        call    SmokeHere
PlaysOn:
        lda     MyAct
        cpi     2
        cmc
        mvi     a,0
        ral
        jmp     ShowPicture
        .fi

        .fi
        .do     PIGNONS
        .el
; One of the Shovel Brigade: he stands, and now and then goes a little way, to either side.
STROLLS .eq     26               ; a pixel of the original's in a tick
ActStroller:
        lxi     h,MyAct
        mov     a,m
        ora     a
        jnz     StrollsOn
        sta     MyXM
        call    ShowPicture
        call    Random
        cpi     14               ; 1 of 61 ticks
        jnc     StrollerFalls
        rrc
        mvi     h,0
        jnc     StrollsFrom
        mvi     h,FACESRIGHT
StrollsFrom:
        lda     MyBits
        ani     $ff-FACESRIGHT
        ora     h
        sta     MyBits
        call    Random
        ani     3
        mov     h,a              ; up to so many frames less
        mvi     l,1
        shld    MyAct            ; and MyTimer
        jmp     StrollerFalls
StrollsOn:
        mvi     a,STROLLS
        call    GoAhead
        lda     MyTimer
        ani     1
        inr     a
        call    ShowPicture
        mvi     b,10
        call    MyTime
        jc      StrollerFalls
        lxi     h,0
        shld    MyAct
StrollerFalls:
        mvi     c,CRITTERFALL
        call    FallMe
        ani     WALL
        rz
        jmp     TurnsBack
        .fi
        .do     MASKED+PIGNONS

; Whoever has nothing to do but blink. Momorin and Chie look at him when he is as high up as they are, and act 3 is Momorin's open mouth.
BLINKS1 .eq     5                ; 1 of 160 ticks, of 256 a frame
BLINKFOR .eq    4
ActMomorin:
        lda     MyAct
        cpi     3
        mvi     a,2
        jz      ShowPicture
ActChie:
        mvi     b,127
        lxi     d,16*256+16
        call    HeIsNear
        cc      FaceHim
ActMegane:
        lxi     h,MyTimer
        mov     a,m
        ora     a
        jnz     BlinksOn
        call    Random
        cpi     BLINKS1
        mvi     a,0
        jnc     ShowPicture
        mvi     a,BLINKFOR
        sta     MyTimer
        ret
BlinksOn:
        dcr     m
        mvi     a,1
        jmp     ShowPicture
        .do     MASKED
; A sprinkler sprays if it faces left. The original sends off five drops in a frame, this one every third.
SPRAYEVERY .eq  3
SPRAYSIDE .eq   51               ; two pixels a tick, to either side
SPRAYUP .eq     77               ; three up, to 3/4 down
SPRAYRANGE .eq  96
DROPFALL .eq    5
ActSprinkler:
        lda     MyBits
        ani     FACESRIGHT
        rnz
        lda     FrameCount
        ani     1
        call    ShowPicture
        lxi     h,MyTimer
        dcr     m
        rp
        mvi     m,SPRAYEVERY-1
        lxi     b,2*SPRAYSIDE+1*256+SPRAYSIDE
        call    BySpray
        mov     e,a
        push    d
        lxi     b,SPRAYRANGE*256+SPRAYUP
        call    BySpray
        pop     d
        mov     d,a
        mvi     a,KIND272
        jmp     SendThing
; A number by chance from -C up, of B.
BySpray:
        call    Random
        ani     $7f
        cmp     b
        jnc     BySpray
        sub     c
        ret
ActDrop:
        mvi     c,DROPFALL
        call    FallMe
        ora     a
        rz
        jmp     RemoveMe
        .fi
; Itoh is frightened, act 10, or not.
ActItoh:
        lda     MyAct
        ora     a
        jz      ShowPicture
        mvi     a,1
        jmp     ShowPicture
        .fi
