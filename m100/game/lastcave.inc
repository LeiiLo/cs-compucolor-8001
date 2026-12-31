; What lives in the Last Cave.

; A press in the ceiling. Act 0: it is new, 1: it watches, 5: he is under it and it falls, 19: it has just come down, 20: it lies there.
; They do all in their slots, too: UpdateThings comes here with that in HL. The rest is done after each of his ticks, see HoldsHim.
HANGSUP .eq     4*32             ; it hangs a bit higher than its place
HANGWATCHES .eq 1
HANGFALLS .eq   5
HANGLANDED .eq  19
HANGLIES .eq    20
HANGSEEN .eq    14               ; half tiles from the middle of the view: it is no target further off
HANGPULLS .eq   8                ; a tick, 32 to a pixel, as its speed
HANGFAST .eq    96
HANGFLOOR .eq   3968             ; as MyY, 7 rows and 3 quarters: all of them are over one floor. In the hidden cave four are
                                 ; over the spikes in it, and fall a row further: the columns 14, 15, 19 and 20
HangsTurn:
        shld    Slot
        shld    SolidAt
        lxi     d,THINGACT
        dad     d
        mov     a,m
        cpi     HANGFALLS
        jc      HangWaits
        cpi     HANGLANDED
        jc      HangIsSolid
        jnz     HangNear
        inr     m
        call    LoadMe
        call    SmokeHere
        call    SmokeHere
        call    ShakeHouse
HangNear:
        lhld    SolidAt
        lxi     d,THINGX+1
        dad     d
        lda     SelfX+1
        sub     m
        adi     4
        cpi     2*4+1
        jnc     StaysForShots
HangIsSolid:
        call    ListSolid
        jmp     StaysForShots
HangWaits:
        ora     a
        jnz     HangLooks
        mvi     m,HANGWATCHES
        lhld    SolidAt
        lxi     d,THINGY
        dad     d
        mov     a,m
        sui     HANGSUP
        mov     m,a
        inx     h
        mov     a,m
        sbi     0
        mov     m,a
HangLooks:
        lhld    SolidAt
        lxi     d,THINGX+1
        dad     d
        lda     SelfX+1
        sub     m
        inr     a
        cpi     2+1
        jnc     HangsAside
        inx     h
        inx     h
        lda     SelfY+1
        dcr     a
        sub     m
        cpi     15               ; half tiles: from 8 pixels below it to 128
        jnc     StaysForShots
        lxi     b,THINGX
        lxi     h,SelfX
        call    Apart
        mvi     a,8
        call    IsLess
        jnc     StaysForShots
        lhld    SolidAt
        lxi     d,THINGPICTURE
        dad     d
        inr     m                ; it opens its eyes
        inx     h
        mvi     m,HANGFALLS
        jmp     HangIsSolid

; It is a target only where it can be seen.
HangsAside:
        lda     EyeX+1
        sub     m
        adi     HANGSEEN
        cpi     2*HANGSEEN+1
        jc      StaysForShots
        jmp     TooFar

; By a tick. HL is its slot.
HangGoes:
        lxi     d,THINGACT
        dad     d
        mov     a,m
        sui     HANGFALLS
        cpi     HANGLANDED-HANGFALLS
        rnc
        xchg
        lxi     h,THINGYM-THINGACT
        dad     d
        mov     a,m
        adi     HANGPULLS
        cpi     HANGFAST
        jc      HangSpeed
        mvi     a,HANGFAST
HangSpeed:
        mov     m,a
        push    d
        mov     c,a
        mvi     b,0
        lxi     d,THINGY-THINGYM
        dad     d
        mov     a,m
        add     c
        mov     e,a
        inx     h
        mov     a,m
        adc     b
        mov     d,a
        .do     MANYTHINGS
        dcx     h
        dcx     h
        mov     a,m
        inx     h
        inx     h
        mvi     b,/HANGFLOOR
        sui     2*14
        cpi     2*2
        jc      HangsDeep
        sui     2*5
        cpi     2*2
        jnc     HangsFlat
HangsDeep:
        inr     b
        inr     b
HangsFlat:
        mov     a,e
        sui     #HANGFLOOR
        mov     a,d
        sbb     b
        jnc     HangLands
        .el
        push    h
        lxi     h,-HANGFLOOR
        dad     d
        pop     h
        jc      HangLands
        .fi
        mov     m,d
        dcx     h
        mov     m,e
        pop     d
        ret
HangLands:
        .do     MANYTHINGS
        mov     m,b
        .el
        mvi     m,/HANGFLOOR
        .fi
        dcx     h
        mvi     m,#HANGFLOOR
        pop     h
        mvi     m,HANGLANDED
        dcx     h
        dcr     m                ; it shuts its eyes
        ret

; While it falls it kills who is below its middle. Else it is as hard as the others.
HangHolds:
        lxi     d,THINGACT
        dad     d
        mov     a,m
        cpi     HANGLANDED
        jnc     HangHard
        lxi     b,THINGY
        lxi     h,SelfY
        call    Apart
        jc      HangHard
        mvi     a,14
        call    IsLess
        rnc
        lxi     b,THINGX
        lxi     h,SelfX
        call    Apart
        mvi     a,10
        call    IsLess
        rnc
        mvi     a,PRESSHARM
        jmp     HarmHim
HangHard:
        mvi     b,8
        lxi     d,13*256+12
        lxi     h,0
        jmp     HardHolds

; A fan is hard on all sides. One that is on lifts him by so much in each of his ticks.
FANLIFTS .eq    $88
FANREACH .eq    96
ActFan:
        >WHICHWAY
        cnz     TakesTurns
        jmp     ListSolid
FanBlows:
        push    h
        mvi     b,8
        lxi     d,9*256+8
        lxi     h,0
        call    HardHolds
        pop     h
        lxi     d,THINGBITS
        dad     d
        mov     a,m
        ani     FACESRIGHT
        rz
        lxi     b,THINGY
        lxi     h,SelfY
        call    Apart
        rnc                      ; he is not above it
        mvi     a,FANREACH
        call    IsLess
        rnc
        lxi     b,THINGX
        lxi     h,SelfX
        call    Apart
        mvi     a,8
        call    IsLess
        rnc
        lhld    PlayerYM
        lxi     d,-FANLIFTS
        dad     d
        shld    PlayerYM
        ret

; What drips. Its event says when it begins and how often, see tools/export.py. MyTimer counts ticks to MyCount, and in the last of them it swells.
DRIPSWELLS .eq  44
ActDrips:
        lda     MyAct
        ora     a
        jnz     DripGoesOn
        inr     a
        sta     MyAct
        lda     MyEvent
        rlc
        rlc
        rlc
        ani     3
        lxi     h,DripTimes
        mov     e,a
        mvi     d,0
        dad     d
        mov     a,m
        sta     MyCount
        sui     DRIPSWELLS
        mov     b,a
        lda     MyEvent
        ani     $1f
        mov     c,a
        add     a
        add     a
        add     c                ; it is in fives
        cma
        inr     a
        add     b
        sta     MyTimer
DripGoesOn:
        lxi     h,MyTimer
        lda     TicksNow
        add     m
        mov     m,a
        jm      NothingYet
        lxi     h,MyCount
        sub     m
        jnc     DripFalls
        adi     DRIPSWELLS
        jnc     NothingYet
        mvi     c,-1&$ff
DripStage:
        inr     c
        sui     11
        jnc     DripStage
        mov     a,c
        ora     a
        jz      NothingYet
        dcr     a
        jmp     ShowPicture
DripFalls:
        sta     MyTimer
        lxi     d,0
        mvi     a,KIND244
        call    SendThing
NothingYet:
        xra     a
        sta     MyPicture
        ret
DripTimes:
        .do     SHAFTED
        .db     55,60,65,95
        .el
        .db     55,85,95
        .fi

LAVAPULLS .eq   10
ActLava:
        mvi     c,LAVAPULLS
        call    FallMe
        ora     a
        rz
        call    RemoveMe
        mvi     a,SND21
        ret

; In the middle cave a bat comes out of its left end every few seconds and flies through all of it, 15 at once. We have only those near him. They are
; as if they flew in a row that goes on to the right, with one or none in every 4 tiles of it: when a piece of it comes near, on either side, a bat may.
BATSTAGE .eq    STAGESEAMS+2     ; and the one after it
BATLANE .eq     51               ; how far one flies in a frame, 256 to a half tile
BATFLY  .eq     13
BATSROW .eq     34+SHAFTED
BATSBEGIN .eq   10               ; half tiles
BATSEND .eq     200
BATSNEAR .eq    16               ; half tiles from the middle of the view
        .do     SHAFTED
BATCHANCE .eq   160              ; of 256
        .el
BATCHANCE .eq   130              ; one comes every 252 ticks on average: every 126 pixels of this row
        .fi
BATSWING .eq    38
BatsCome:
        lda     Stage
        sui     BATSTAGE
        cpi     2
        rnc
        lhld    BatRow
        lxi     d,-BATLANE
        dad     d
        shld    BatRow
        xchg
        lhld    EyeX
        dad     d
        lda     BatCell
        mov     b,a
        mov     a,h
        ani     $f8
        sta     BatCell
        sub     b
        rz
        mvi     c,-BATSNEAR&$ff
        jm      BatFromLeft
        mvi     c,BATSNEAR
BatFromLeft:
        lda     EyeX+1
        add     c
        mov     c,a
        sui     BATSBEGIN
        cpi     BATSEND-BATSBEGIN
        rnc
        push    b
        call    Random
        pop     b
        cpi     BATCHANCE
        rnc
        ani     7
        adi     2*BATSROW-4
        mov     b,a
        push    b
        call    FreeSlot
        pop     b
        rc
        lda     MapFrom2
        add     a
        add     b
        mov     h,a
        mvi     l,0
        shld    MyY
        mov     h,c
        shld    MyX
        mov     h,l
        shld    MyEvent-1
        shld    MyBits           ; and MyFlag
        mvi     a,KIND242
        call    BecomeKind
        jmp     StoreMe

ActBat:
        lda     EyeX+1
        lxi     h,MyX+1
        sub     m
        adi     BATSNEAR+2
        cpi     2*BATSNEAR+4+1
        jnc     RemoveMe
        call    TakesTurns
        lxi     h,MyAct
        mov     a,m
        ora     a
        jnz     BatSwings
        inr     m
        lda     MyY+1
        sta     MyCount
        lxi     h,BATSWING*256+BATFLY
        shld    MyXM             ; and MyYM
        lda     MyBits
        ori     FACESRIGHT
        sta     MyBits
BatSwings:
        lda     FrameCount       ; 2.5 a frame
        ani     1
        adi     2
        mov     c,a
        mvi     b,BATSWING
        call    SwingBack
        lhld    MyX              ; rock is before it, and hides it
        call    WhichTile
        push    psw
        lhld    MyY
        call    WhichTile
        pop     b
        mov     c,a
        call    AttrAt
        cpi     SOLID
        rnz
        xra     a
        sta     MyPicture
        ret
; A = the tile of the place HL.
WhichTile:
        mov     a,h
        inr     a
        ora     a
        rar
        ret
