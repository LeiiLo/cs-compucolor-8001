; The Sanctuary's third part, chapter 11 B: who fights with a sword, who shoots with a bow, who throws blocks, the bombs in the wall, Curly awake.
; Times are the original's ticks, 3.2 in a frame, and speeds eighths of its pixels in a frame.

        .in     game/hellacts.inc

; Who fights with a sword. 0: he waits, 1: he stands, and nothing hurts him, 2: he walks, 3: he leaps up, 4: he comes down with his sword, 5: he has landed.
SWORDGAINS .eq  5
ActSwordsman:
        lxi     h,SwordActs
        lda     MyAct
        jmp     ActsBy
SwordActs:
        .dw     SwordWaits,SwordStands,SwordWalks,SwordLeaps,SwordComes,SwordLands
SwordWaits:
        call    IsArmoured
        call    FaceHim
        mvi     b,127
        lxi     d,127*256+16
        call    HeIsNear
        cc      ActComes
SwordRests:
        xra     a
        call    ShowPicture
; Whoever stands is looked at only now and then: there are ten of them.
StandsOrFalls:
        lda     MyYM
        ora     a
        jnz     SwordFalls
        lda     FrameCount
        ani     7
        rnz
        jmp     SwordFalls
SwordStands:
        call    IsArmoured
        call    SwordRests
        mvi     c,31
        call    TicksGo
        rc
        lxi     h,MyBits
        mov     a,m
        ani     $ff-UNHURT
        mov     m,a
        call    FaceHim
        jmp     ActComes
SwordWalks:
        mvi     a,51
        call    LooksSpeed
        mov     a,e
        sta     MyXM
        lda     FrameCount
        ani     1
        call    ShowPicture
        call    SwordFalls
        mvi     c,51
        call    TicksGo
        jnc     SwordStops
        mvi     b,40
        lxi     d,127*256+127
        call    HeIsNear
        rnc
        lxi     h,MyXM
        mov     a,m
        call    HalfOf
        mov     m,a
        inx     h
        mvi     m,-38&$ff
        mvi     a,SND30
        jmp     ActComes
SwordStops:
        mvi     a,1
        call    ToAct
        xra     a
        sta     MyXM
        ret
SwordLeaps:
        mvi     a,2
        call    ShowPicture
        call    SwordFalls
        lda     MyYM
        adi     6
        rm
        jmp     ActComes
SwordComes:
        mvi     a,3
        call    ShowPicture
        call    Touches
        mvi     a,9
        cc      HarmHim
        call    SwordFalls
        ani     FLOOR
        rz
        call    DoesHarm
        xra     a
        sta     MyXM
        jmp     ActComes
SwordLands:
        mvi     a,4
        call    ShowPicture
        mvi     c,31
        call    TicksGo
        jnc     SwordStops
        jmp     StandsOrFalls
SwordFalls:
        mvi     c,SWORDGAINS
        jmp     FallMe

; Who shoots with a bow. 0: he waits for him on the side that he looks to, 1: he aims, 2: he draws, 3: he has shot, 4: he rests. MyCount = 3 if he aims high.
ActArcher:
        lxi     h,BowActs
        lda     MyAct
        jmp     ActsBy
BowActs:
        .dw     BowWaits,BowAims,BowDraws,BowHasShot,BowRests
BowWaits:
        xra     a
        call    ShowPicture
        call    AcrossTo
        mov     c,a
        sbb     a
        lxi     h,MyBits
        xra     m
        ani     FACESRIGHT
        rz                       ; he is behind it
        mov     a,c
        cpi     40
        rnc
        call    DownTo
        cpi     20
        rnc
        jmp     ActComes
BowAims:
        call    FaceHim
        call    AcrossTo
        cpi     28
        jnc     AimsHigh
        lhld    MyY
        xchg
        lhld    SelfY
        lxi     b,8*32
        dad     b
        call    Subtract
        mvi     a,0
        jnc     AimsSo
AimsHigh:
        mvi     a,3
AimsSo:
        sta     MyCount
        mvi     a,1
        call    BowShows
        mvi     c,11
        call    TicksGo
        rc
        jmp     ActComes
BowDraws:
        lda     FrameCount
        ani     1
        inr     a
        call    BowShows
        mvi     c,31
        call    TicksGo
        rc
        call    ActComes
        mvi     a,TOPFALL
        call    LooksSpeed
        lda     MyCount
        ora     a
        mvi     d,0
        jz      ShootsLevel
        mvi     d,-TOPFALL&$ff
ShootsLevel:
        mvi     a,KIND312
        call    SendThing
BowHasShot:
        mvi     a,3
        call    BowShows
        mvi     c,31
        call    TicksGo
        rc
        call    ActComes
        call    Random
        ani     127
        cpi     100
        jc      RestsSo
        rrc
RestsSo:
        ani     127
        sta     MyTimer
        ret
BowRests:
        xra     a
        call    ShowPicture
        call    AcrossTo
        cpi     44
        jnc     BowForgets
        call    DownTo
        cpi     30
        jnc     BowForgets
        mvi     c,151
        call    TicksGo
        rc
        mvi     a,1
        jmp     ToAct
BowForgets:
        xra     a
        sta     MyTimer
        ret
BowShows:
        lxi     h,MyCount
        add     m
        jmp     ShowPicture

        .in     game/arrow.inc
; A Mesa. 1: it looks at him, 2: it holds a block up, 3: it has thrown it.
ActMesa:
        lxi     h,MesaActs
        lda     MyAct
        jmp     ActsBy
MesaActs:
        .dw     MesaComes,MesaLooks,MesaHolds,MesaHasThrown
MesaComes:
        lxi     h,MyY+1
        dcr     m                ; 8 pixels up
        jmp     ActComes
MesaLooks:
        call    FaceHim
        lda     FrameCount
        rrc
        rrc
        rrc
        ani     1
        call    ShowPicture
        call    MesaFalls
        call    AcrossTo
        cpi     40
        jnc     BowForgets
        call    DownTo
        cpi     20
        jnc     BowForgets
MesaWaits:
        mvi     c,51
        call    TicksGo
        rc
        jmp     ActComes
MesaHolds:
        mvi     a,2
        call    ShowPicture
        call    FaceHim
        call    MesaFalls
        call    MesaWaits
        rc
        mvi     a,SND39
        lxi     h,MyY+1
        dcr     m
        mvi     a,51
        call    LooksSpeed
        mvi     d,-51&$ff
        mvi     a,KIND319
        call    SendThing
        lxi     h,MyY+1
        inr     m
MesaHasThrown:
        mvi     a,3
        call    ShowPicture
        call    MesaFalls
        mvi     c,21
        call    TicksGo
        rc
        mvi     a,1
        jmp     ToAct
MesaFalls:
        mvi     c,14
        jmp     FallMe
; What is left of it. It falls and lies there as a Bute's does.
MesaDies:
        mvi     a,KIND318
        call    BecomeKind
        lxi     h,-26*256&$ff00+3
        shld    MyXM
        mvi     a,SND54
        ret
; Its block breaks on the floor.
ActMesaBlock:
        xra     a
        call    ShowPicture
        mvi     c,7
        >FALLSTO
        rz
        mvi     a,SND12
        call    SmokeHere
        call    SmokeHere
        jmp     RemoveMe

; Eight of them come out of a hole in the rock, one after the other: 11 up, 13 down.
ActGenerator:
        lda     MyAct
        cpi     10
        rc
        lxi     h,MyCount
        mov     a,m
        ora     a
        jz      NextComesOut
        push    h
        mvi     c,50
        call    TicksGo
        pop     h
        rc
NextComesOut:
        inr     m
        mov     a,m
        cpi     9
        jc      OneComesOut
        mvi     m,0
        xra     a
        jmp     ToAct
OneComesOut:
        lxi     d,TOPFALL*256
        lda     MyAct
        cpi     13
        jz      ComesDown
        lxi     d,-TOPFALL*256&$ff00
ComesDown:
        mvi     a,KIND323
        jmp     SendThing
; It spins, for its first 16 ticks through rock. Once it has nearly got to him, or meets rock, it is a Bute.
ActSpinner:
        lda     FrameCount
        ani     3
        call    ShowPicture
        lda     MyTimer
        cpi     16
        jnc     SpinnerMeets
        call    Drift
        jmp     SpinnerGoesOn
SpinnerMeets:
        call    MoveMe
        ora     a
        jnz     IsAButeNow
SpinnerGoesOn:
        mvi     c,250
        call    TicksGo
        lda     MyTimer
        cpi     21
        rc
        call    DownTo           ; carry if he is further up
        jc      HeIsHigher
        lda     MyYM
        ral
        jc      IsAButeNow       ; it goes up, and he is below it
        jmp     IsNearlyThere
HeIsHigher:
        lda     MyYM
        ral
        jnc     IsAButeNow
IsNearlyThere:
        call    DownTo
        cpi     4
        rnc
IsAButeNow:
        mvi     a,KIND309
        call    BecomeKind
        mvi     a,1
        jmp     ToAct

; Tiles that are gone for good. A seam unpacks the other piece as it was, so they are noted: columns of the whole hall, and rows. See MarkedOpen in main.asm.
MOSTOPEN .eq    34               ; ten bombs have two each, two walls three and four, and the floor of the last hall seven
; The tile at column B, row C of this piece goes.
OpensTile:
        lda     MapFrom2         ; this piece's first column, with its sign turned
        mov     e,a
        mov     a,b
        sub     e
        mov     b,a
; The same with a column of the whole hall, which need not be on this piece.
OpensInHall:
        call    SetInHall
        lxi     h,OpenCount
        mov     a,m
        cpi     MOSTOPEN
        rnc
        inr     m
        add     a
        mov     e,a
        mvi     d,0
        lxi     h,MarkedOpen
        dad     d
        mov     m,b
        inx     h
        mov     m,c
        ret
SetInHall:
        mvi     a,TILEEMPTY
; Column B of the whole hall, row C becomes tile A, if it is on this piece. Keeps BC.
SetsInHall:
        mov     d,a
        lda     MapWidth
        mov     e,a
        lda     MapFrom2
        add     b
        cmp     e
        rnc
        push    b
        mov     b,a
        mov     a,d
        call    SetTile
        pop     b
        ret
; After a seam all of them go again that are on this piece.
OpensAgain:
        lxi     h,MarkedOpen
        lda     OpenCount
NextOpen:
        ora     a
        rz
        push    psw
        mov     b,m
        inx     h
        mov     c,m
        inx     h
        push    h
        call    SetInHall
        call    PeekKeys
        pop     h
        pop     psw
        dcr     a
        jmp     NextOpen
; B, C = the tile that Me is in.
WhereIsMe:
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
        ret

; A Deleet, a bomb in the wall, two tiles high. 0: it rests, 1: it is lit, and counts down from five.
BLASTREACH .eq  48
ActDeleet:
        lda     MyAct
        ora     a
        jz      ShowPicture      ; its first
        lxi     h,MyCount
        mov     a,m
        call    ShowPicture
        mvi     c,50
        call    TicksGo
        rc
        lxi     h,MyCount
        inr     m
        mov     a,m
        cpi     6
        rc
        mvi     b,BLASTREACH
        lxi     d,BLASTREACH*256+BLASTREACH
        call    HeIsNear
        mvi     a,12
        cc      HarmHim
        mvi     a,20
        sta     Shake
        call    WhereIsMe
        push    b
        call    OpensTile
        pop     b
        inr     c
        call    OpensTile
        call    SmokeHere
        call    SmokeHere
        call    SmokeHere
        jmp     RemoveMe
; From LeaveWorth: it has been shot often enough.
LightsBomb:
        call    IsHarmless
        ori     UNTOUCHED+BUSY
        mov     m,a
        mvi     a,1
        sta     MyLife
        sta     MyCount
        call    ToAct
        mvi     a,SND22
        ret

; It rolls round and round where there was a tile that held it. 0: that goes, 1: left, 2: up, 3: right, 4: down.
ActRoller:
        lda     FrameCount
        ani     1
        call    ShowPicture
        lda     MyAct
        ora     a
        jnz     Rolls
        call    WhereIsMe
        mvi     a,TILEEMPTY      ; each time that it comes
        call    SetTile
        >WHICHWAY
        mvi     a,1
        jz      ToAct
        mvi     a,3
        jmp     ToAct
Rolls:
        lxi     h,MyXM
        rrc
        jc      RollsAcross
        lxi     h,MyYM
RollsAcross:
        rrc                      ; carry for 3, and for 2
        mvi     c,10
        lda     MyAct
        cpi     3
        jnc     RollsOnward
        mvi     c,-10&$ff
RollsOnward:
        mov     a,m
        add     c
        cpi     52
        jc      RollsSo
        cpi     -51&$ff
        jnc     RollsSo
        ora     a
        mvi     a,51
        jp      RollsSo
        mvi     a,-51&$ff
RollsSo:
        mov     m,a
        call    MoveMe
        mov     c,a
        lda     MyAct
        rrc
        mov     a,c              ; along the floor only walls count
        jnc     RollsUpright
        ani     WALL
RollsUpright:
        ora     a
        rz
        lxi     h,0
        shld    MyXM
        lda     MyAct
        ani     3
        inr     a
        jmp     ToAct

; A press hangs over the way until he is under it. It kills whom it falls on, and is a tile of the map from then on.
ActPress:
        xra     a
        call    ShowPicture
        lda     MyAct
        ora     a
        jnz     PressComes
        mvi     b,8
        lxi     d,8*256+127
        call    HeIsNear
        rnc
        jmp     ActComes
PressComes:
        lda     MyY+1
        mov     b,a
        lda     SelfY+1
        cmp     b
        jc      PressFallsOn     ; he is above it
        call    Touches
        mvi     a,127
        cc      HarmHim
PressFallsOn:
        mvi     c,20
        >FALLSTO
        rz
        call    WhereIsMe
        mvi     a,TILEHANG
        call    SetTile
        call    SmokeHere
        call    SmokeHere
        mvi     a,10
        sta     Shake
        jmp     RemoveMe

        .in     game/hercurly.inc
        .in     game/press.inc
