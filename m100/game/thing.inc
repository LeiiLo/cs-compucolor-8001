; People, animals, doors, chests: everything that is not the map, Quote or a shot.
; Each has a slot of THINGSIZE bytes in Things. What never moves or changes is drawn
; into the map by tools/export.py, and has a slot only if it runs an event or hurts.
;
; Along each axis a place is one number, 512 to a tile and 0 in the middle of the
; first, so 32 to a pixel of the original and 64 to one of ours.

        .do     CHAPTER=1
MOSTTHINGS  .eq     32
        .el
        .do     UNDEAD
MOSTTHINGS  .eq     41              ; as many as there is room for
        .el
        .do     DESCENT           ; its first room has 46
MOSTTHINGS  .eq     54
        .el
        .do     DEPTHS            ; and a piece of this hall has 56
MOSTTHINGS  .eq     63
        .el
        .do     ORB               ; rings of eight, and eight at a time that fly in and shoot
MOSTTHINGS  .eq     40
        .el
        .do     CHAPTER>4+CAVERN  ; true is -1: the shaft has 36 presses, and there is smoke
MOSTTHINGS  .eq     42
        .el
MOSTTHINGS  .eq     44
        .fi
        .fi
        .fi
        .fi
        .fi
        .fi
THINGSIZE .eq   16
; Of a slot. A free one has 0 for the kind, the event, the bits and the picture.
THINGEVENT .eq  1
THINGX  .eq     2
THINGY  .eq     4
THINGBITS .eq   6
THINGPICTURE .eq 8
THINGACT .eq    9                ; what it is at. $80 or more: it rests, see there
THINGYM .eq     12
THINGSHOCK .eq  13

; Bits of MyBits, from the original's data.
RUNSONTOUCH .eq $01
RUNSONKILL .eq  $02
HARMS   .eq     $04              ; ours: its kind hurts him
APPEARS .eq     $08              ; only with its flag
FACESRIGHT .eq  $10
RUNSONDOWN .eq  $20
HIDES   .eq     $40              ; with its flag
BUSY    .eq     $80              ; ours: its kind moves, or shots hit it
        .do     CHAPTER>5
; Once it is there the two for its flag mean something else.
UNHURT  .eq     $08              ; shots stop at it and do it no harm
UNTOUCHED .eq   $40              ; they go by it
        .fi

; Fields of KindTable.
KINDPICTURE .eq 2
KINDBOX .eq     3                ; how far it reaches to a side, up and down, in pixels
KINDFLAGS .eq   6
SOLIDSOFT .eq   $01              ; in KINDFLAGS: he touches it with all of himself
SHOOTABLE .eq   $20
        .do     CHAPTER>1
ARMOUR  .eq     $08              ; stops shots and takes no harm
SAFEBEHIND .eq  $10              ; hurts only who is in its way
        .fi
VOICE   .eq     $06              ; twice how big it sounds, 0 to 2
KINDLIFE .eq    7
KINDHARM .eq    8
KINDWORTH .eq   9                ; energy

; Nothing further from him, or from what the view follows, moves. In half tiles. The view
; shows no more to any side.
        .do     CHAPTER<3
NEARACROSS .eq  25
        .el
; There is such a crowd in Grasstown that only what shows, or almost, has a turn. And what flies in the act GLIDES has one in every
; second frame: in the others it only goes on as it went, which takes a fifth of the time.
NEARACROSS .eq  17
NEARDOWN .eq    15
GLIDES  .eq     $40
        .fi
        .do     EAST
ROOMWIDTH .eq   21               ; tiles. In a room no wider than this all has a turn that is not too far up or down
        .do     CHAPTER=6
OMEGASMIDDLE .eq 134             ; half tiles: from wall to wall
        .fi
        .fi
        .do     CHAPTER=1
NEARDOWN .eq    17
        .fi
        .do     CHAPTER=2+RUIN
; Up and down none is too far: the lift must come to who stands under it, and rooms are low.
; An act with this bit goes on until he is further away than this.
FOLLOWS .eq     $40
STILLNEAR .eq   50
        .fi
; A mushroom that rests is sure to be out of sight from here on.
SEENACROSS .eq  15
SEENDOWN .eq    11

; Put the things of this stage in their places, but not those their flags keep away.
SpawnThings:
        .do     NEST
LOWESTHALL .eq  40               ; rows. The next hall ends 5 above and that one begins 8 below
        .fi
        .do     CHAPTER=4
        .el
        lxi     h,0
        shld    Watched
        .do     CAVERN
        shld    BatRow
        shld    BatRow+1         ; and BatCell
        .fi
        .do     GIANT+CORE
        shld    Monster
        .do     CORE
        mvi     h,$7e            ; no water, if nothing here brings it
        shld    WaterY
        .fi
        .fi
        .fi
        lxi     h,Things
        .do     CHAPTER=1
        lxi     b,Targets-Things ; and the shots
        .el
        .do     EAST
        .do     UNDEAD
        lxi     b,PanelKeptEnd-Things
        call    ClearBytes
        lxi     h,OfTheFight
        lxi     b,AfterPicture-OfTheFight
        .el
        lxi     b,ClearFrom-Things
        .fi
        call    ClearBytes
        lxi     h,Shots
        lxi     b,BeforeTargets-Shots
        .el
        lxi     b,BeforeTargets-Things
        .fi
        .fi
        call    ClearBytes
        .do     CHAPTER>1
        sta     TitleThere       ; A is 0 now
        .fi
        .do     DIVIDED
        .el
        lxi     h,Things
        shld    Slot
        .fi
        .do     DIVIDED
        lxi     h,Taken
        .do     FIELDS           ; and those that stay behind
        lxi     b,2*THINGSPLACED+7/8
        .el
        lxi     b,THINGSPLACED+7/8
        .fi
        call    ClearBytes
        lxi     h,Origins
        lxi     b,MOSTTHINGS
        call    ClearBytes
        .do     DEPTHS
        xra     a
        sta     OpenCount
        .fi
        call    FirstOrigin
        .do     CHAPTER=2
        call    PlaceBasil
        .fi
; Those that are not there yet, see seam.inc.
SpawnMore:
        mvi     a,MOSTTHINGS
        sta     SlotsLeft
        lxi     h,Things
        shld    Slot
        .fi
        lhld    StageThings
        .do     EAST
        lda     MapThings
        .el
        mov     a,m
        inx     h
        .fi
SpawnNext:
        sta     ThingsLeft
        ora     a
        rz
        .do     MANYTHINGS       ; so many that going through all of them takes most of a frame
        push    h
        ani     31
        cz      PeekKeys
        pop     h
        .fi
        .do     DIVIDED
        push    h
        lda     ThisOrigin
        call    TestFlag
        pop     h
        .do     FIELDS
; There the list has the things of the whole room, and those that are not on this piece are passed by.
        jz      IsItHere
        lda     ThisOrigin       ; what stayed behind at a seam can be there again once its place cannot be seen
        .do     MANYTHINGS
        push    h
        call    StayedFlag
        ana     m
        .el
        adi     THINGSPLACED
        push    h
        call    TestFlag
        .fi
        pop     h
        jz      PassedBy
        call    OffPiece
        jnc     PassedBy
        push    h
        lda     ThisOrigin
        call    ClearFlag
        lda     ThisOrigin
        .do     MANYTHINGS
        call    StayedFlag
        cma
        ana     m
        mov     m,a
        .el
        adi     THINGSPLACED
        call    ClearFlag
        .fi
        pop     h
        jmp     PassedBy
IsItHere:
        call    OffPiece
        jnc     IsNotTaken
PassedBy:
        .el
        jz      IsNotTaken
        .fi
        .do     CHAPTER>4        ; one with a row over 127 has no event and no flag, and is 3 bytes long
        inx     h
        mov     a,m
        ora     a
        lxi     d,5
        jp      PastLong
        mvi     e,2
PastLong:
        .el
        lxi     d,6
        .fi
        dad     d
        push    h
        jmp     SpawnedThis
IsNotTaken:
        .fi
        .do     HASPIECES
        lda     MapFrom2         ; its row, counted in the whole room, comes first there, and then its column. A short one looks to the left
        add     m
        add     a
        .do     HALL             ; there it is the column that comes first. A trap is two tiles wide, and so half a tile further right
        mov     b,a
        inx     h
        inx     h
        mov     a,m
        dcx     h
        cpi     KIND27
        mov     a,b
        jnz     NotATrap
        inr     a
NotATrap:
        sta     MyX+1
        .el
        sta     MyY+1
        inx     h
        .fi
        mov     a,m
        mov     b,a
        ani     $7f
        add     a
        .do     HALL
        sta     MyY+1
        .el
        sta     MyX+1
        .fi
        xra     a
        sta     MyX
        sta     MyY
        inx     h
        mov     c,m              ; kind
        inx     h
        sta     MyBits
        sta     MyEvent
        sta     MyFlag
        ora     b
        jp      IsLong
        push    h
        jmp     SpawnThis
IsLong:
        .el
        .do     EAST
        lda     MapFrom2         ; column, in half tiles and in all parts of the room
        add     m
        .el
        mov     a,m              ; column
        .do     CHAPTER>2
        rlc                      ; its highest bit: half a tile further right
        .el
        add     a
        .fi
        .fi
        sta     MyX+1
        inx     h
        mov     a,m              ; row
        .do     CHAPTER>4
        mov     b,a
        .do     CHAPTER>5
        ani     $3f
        .el
        ani     $1f
        .fi
        .fi
        add     a
        sta     MyY+1
        xra     a
        sta     MyX
        sta     MyY
        inx     h
        mov     c,m              ; kind
        inx     h
        .do     CHAPTER>4
        sta     MyEvent
        sta     MyFlag
        ora     b
        jp      IsLong
        push    h
        .do     CHAPTER>5        ; it looks to the right
        ani     $40
        rrc
        .el
        ani     $20
        .fi
        rrc
        sta     MyBits
        jmp     SpawnThis
IsLong:
        .do     MAZE             ; the shaft is 70 rows deep
        mov     a,b
        add     a
        sta     MyY+1
        .fi
        .fi
        .fi
        mov     a,m
        sta     MyEvent
        inx     h
        mov     a,m
        sta     MyFlag
        inx     h
        mov     b,m
        inx     h
        push    h
        push    b
        call    TestFlag
        pop     b
        mov     a,b
        sta     MyBits
        jnz     FlagIsSet
        ani     APPEARS
        jz      SpawnThis
        jmp     SpawnedThis
FlagIsSet:
        ani     HIDES
        jnz     SpawnedThis
SpawnThis:
        .do     NEST             ; what lives in the lowest hall comes when he is down there, and the rest when he is not: see SpawnRest
        mov     a,c
        cpi     KIND180          ; but Curly may have to come to him anywhere
        jz      ComesAnyway
        lda     MyBits           ; and doors must not have to wait for a place while all are taken
        ani     RUNSONDOWN
        jnz     ComesAnyway
        lda     MyY+1
        cpi     2*LOWESTHALL
        sbb     a
        mov     b,a
        lda     TileY
        cpi     LOWESTHALL
        sbb     a
        cmp     b
        jnz     SpawnedThis
ComesAnyway:
        .fi
        .do     CHAPTER>5
        lxi     h,MyBits
        mvi     a,-UNHURT-UNTOUCHED-1&$ff
        ana     m
        mov     m,a
        .fi
        .do     CLINIC           ; a block of two by two tiles begins half a tile further down, and the exporter has it as much further right
        mov     a,c
        cpi     KIND149
        jz      HalfDown
        cpi     KIND157
        jnz     WholeTiles
HalfDown:
        lxi     h,MyY+1
        inr     m
WholeTiles:
        .fi
        .do     DIVIDED
        .el
        mov     a,c
        call    BecomeKind
        call    StoreMe
        call    NextSlot
SpawnedThis:
        .fi
        .do     DIVIDED
        mov     a,c
        call    BecomeKind
        lxi     h,SlotsLeft
        mov     b,m
        lhld    Slot
        call    TrySlots
        mvi     a,8              ; there may be room for it in 8 frames
        jc      NoRoom
        mov     a,b
        sta     SlotsLeft
        call    StoreMe
        call    OriginOf
        lda     ThisOrigin
        mov     m,a
        call    SetFlag
        jmp     SpawnedThis
NoRoom:
        sta     RestWaits
SpawnedThis:
        lxi     h,ThisOrigin
        inr     m
        .fi
        pop     h
        lda     ThingsLeft
        dcr     a
        jmp     SpawnNext

NextSlot:
        lhld    Slot
        lxi     d,THINGSIZE
        dad     d
        shld    Slot
        ret

; Make Me a thing of kind A that has just begun.
BecomeKind:
        sta     MyKind
        call    FindKind
        lxi     d,KINDPICTURE
        dad     d
        mov     a,m
        sta     MyPicture
        lxi     d,KINDFLAGS-KINDPICTURE
        dad     d
        mov     a,m
        ani     BUSY
        mov     e,a
        lda     MyBits
        ora     e
        sta     MyBits
        inx     h
        mov     a,m
        sta     MyLife
        inx     h
        mov     a,m
        ora     a
        jz      Harmless
        lda     MyBits
        ori     HARMS
        sta     MyBits
Harmless:
        lxi     h,0
        shld    MyAct            ; and MyTimer
        shld    MyXM             ; and MyYM
        shld    MyShock
        ret

; HL and MyRecord = the record of kind A in KindTable.
FindKind:
        add     a
        mov     l,a
        mvi     h,0
        mov     d,h
        mov     e,l
        dad     h
        dad     h
        dad     d                ; 10 times A
        lxi     d,KindTable
        dad     d
        shld    MyRecord
        ret

; Copy the slot at Slot to Me, or back.
        .do     CHAPTER>2
; By the stack, which takes two thirds of the time. No interrupt may come meanwhile. The
; power switch cannot be held off: see SwitchedOn.
LoadMe:
        lxi     h,0
        dad     sp
        shld    LoadedAll+1
        lhld    Slot
        .do     BRISK
        mov     e,m
        inx     h
        mov     d,m
        inx     h
        xchg
        shld    Me
        xchg
        mov     e,m
        inx     h
        mov     d,m
        inx     h
        xchg
        shld    Me+2
        xchg
        .el
        call    NextWord
        shld    Me
        xchg
        call    NextWord
        shld    Me+2
        xchg
        .fi
        di
        sphl
        pop     h
        shld    Me+4
        pop     h
        shld    Me+6
        pop     h
        shld    Me+8
        pop     h
        shld    Me+10
        pop     h
        shld    Me+12
        pop     h
        shld    Me+14
LoadedAll:
        lxi     sp,0
        ret
; HL = the word at HL, DE = the place after it.
NextWord:
        mov     e,m
        inx     h
        mov     d,m
        inx     h
        xchg
        ret
StoreMe:
        lxi     h,0
        dad     sp
        shld    StoredAll+1
        lhld    Me+2
        xchg
        lhld    Slot
        inx     h
        inx     h
        mov     m,e
        inx     h
        mov     m,d
        lxi     d,THINGSIZE-3
        dad     d
        di
        sphl
        lhld    Me+14
        push    h
        lhld    Me+12
        push    h
        lhld    Me+10
        push    h
        lhld    Me+8
        push    h
        lhld    Me+6
        push    h
        lhld    Me+4
        push    h
StoredAll:
        lxi     sp,0
        lhld    Me
        xchg
        lhld    Slot
        mov     m,e
        inx     h
        mov     m,d
        ret
        .el
LoadMe:
        lhld    Slot
        lxi     d,Me
        jmp     CopySlot
StoreMe:
        lhld    Slot
        xchg
        lxi     h,Me
CopySlot:
        mvi     b,THINGSIZE/4
        .fi
CopyFour:
        mov     a,m
        stax    d
        inx     h
        inx     d
        mov     a,m
        stax    d
        inx     h
        inx     d
        mov     a,m
        stax    d
        inx     h
        inx     d
        mov     a,m
        stax    d
        inx     h
        inx     d
        dcr     b
        jnz     CopyFour
        ret

; SelfX and SelfY = where Quote is, in the units of the things.
PlaceSelf:
        lhld    OffsetX
        lda     TileX
        call    OnePlace
        shld    SelfX
        lhld    OffsetY
        lda     TileY
        call    OnePlace
        shld    SelfY
        ret
OnePlace:
        dad     h
        dad     h
        dad     h
        dad     h
        ral
        mov     l,h
        mov     h,a
        ret

; Move all the things that are near, and start the event of one that he touches.
UpdateThings:
        call    PlaceSelf
        call    FindEye
        call    Random           ; so that it depends on when, too
        lxi     h,FrameCount
        inr     m
        .do     ORB              ; there is so much that nothing has a turn in every second frame, and then two: see HasTurn
        mov     a,m
        rrc
        lda     Pressed
        lxi     h,HerKeys
        jnc     ForBoth
        mov     m,a
        ret
ForBoth:
        ora     m
        mov     m,a
        .fi
        .do     CHAPTER=6
        lda     RivalX+1
        sta     Fights
        .fi
        xra     a
        sta     TargetCount
        sta     RivalX+1
        .do     EAST-WITHHER-RIVER-OUTER+RUIN+CLIFF
        sta     WindCount
        .fi
        .do     CHAPTER=2+RUIN
        sta     LiftY+1
        .fi
        .do     UNDEAD           ; the ball in orb.inc does it itself
        sta     SolidCount
        .fi
        .do     CAVERN
        sta     SolidCount
        call    BatsCome
        .fi
        lxi     h,Targets
        shld    TargetEnd
        .do     DESCENT
        call    ButesWake
        .fi
; C = the bits of which one is enough to give a thing something to do. Most have none.
        mvi     c,BUSY
        lda     ScriptOn
        ora     a
        jnz     HaveBits
        mvi     c,BUSY+HARMS+RUNSONTOUCH
        lda     Inspecting
        ora     a
        jz      HaveBits
        mvi     c,BUSY+HARMS+RUNSONTOUCH+RUNSONDOWN
HaveBits:
        .do     CHAPTER=1
        lxi     h,Things+THINGBITS
        lxi     d,THINGSIZE
        mvi     b,MOSTTHINGS
UpdateNext:
        mov     a,m
        ana     c
        jnz     UpdateThis
UpdatedThis:
        dad     d
        dcr     b
        jnz     UpdateNext
        ret
UpdateThis:
        call    PeekSafe
        push    h
        push    b
        mov     a,m
        dcx     h
        ral
        lda     SelfY+1
        jc      ItMoves
        call    IsClose          ; it matters only when he touches it
        jnc     TooFar
        dcx     h
        dcx     h
        lda     SelfX+1
        call    IsClose
        jmp     KnowDistance
ItMoves:
        lda     EyeY+1
        sub     m
        adi     NEARDOWN
        cpi     2*NEARDOWN+1
        jnc     TooFar
        dcx     h
        dcx     h
        lda     EyeX+1
        sub     m
        adi     NEARACROSS
        cpi     2*NEARACROSS+1
KnowDistance:
        jnc     TooFar
        dcx     h
        dcx     h
        dcx     h
        .el
        .do     UNDEAD           ; in one room all have their turn, however far away
        mov     a,c
        sta     UpdateBits
        lxi     h,Things+THINGBITS
        mvi     b,MOSTTHINGS
UpdateNext:
        lda     UpdateBits
        ana     m
        jz      UpdatedThis
UpdateThis:
        call    PeekSafe
        push    h
        push    b
        lxi     d,-THINGBITS
        dad     d
        shld    Slot
        .el
; Most are far away, so that is found out first. How far down does not matter: the lift must come
; to who stands under it, and rooms are low.
        mov     a,c
        sta     UpdateBits
        .do     EAST
        .do     CHAPTER=8
        lxi     b,30+24*256+49 ; the storehouse is wider, but there Toroko fights
        lda     MapWidth
        cpi     30
        jz      AllIsNear
        lxi     b,2*NEARACROSS+1 ; in C, how near
        .fi
        lda     MapWidth         ; in a room all of it is near: whom he fights does not wait for him
        .do     DESCENT          ; but the shaft has a sign in its last column
        cpi     ROOMWIDTH
        .el
        cpi     ROOMWIDTH+1
        .fi
        .do     CHAPTER=6
        mvi     a,ROOMWIDTH+1    ; to the right end of Curly's room, where her bullets break
        .el
        mvi     a,ROOMWIDTH-1    ; from column 1 on, for the Gum room is free from the middle of that
        .fi
        jc      NearInRoom
        .do     CHAPTER=6
        lda     Fights           ; so it is in the arena, all of it, while Omega fights
        ora     a
        mvi     a,OMEGASMIDDLE
        jnz     NearInRoom
        .fi
        .fi
        lda     EyeX+1
NearInRoom:
        adi     NEARACROSS
        .do     CHAPTER=8
        mov     b,a
AllIsNear:
        mov     a,c
        sta     HowNear+1
        mov     a,b
        .fi
        mov     c,a
        .do     SHYDOG           ; the shy dog runs on when it is far away, too, and so comes by again
        lhld    DogIsAt
        mov     a,h
        ora     a
        jz      DogIsDone
        mov     a,m
        cpi     KIND126
        jnz     DogIsDone
        lxi     d,THINGX+1
        dad     d
        mov     a,c
        sub     m
        cpi     2*NEARACROSS+1
        jc      DogIsDone
        push    b
        mvi     b,1              ; only that one
        call    UpdateThis
        pop     b
DogIsDone:
        .fi
        lxi     h,Things+THINGX+1
        lxi     d,THINGSIZE
        mvi     b,MOSTTHINGS
UpdateNext:
        .do     ORB              ; what belongs to the ball has its turn with it, see PartsGo, and all but what is there from the start goes on wherever it is
        dcx     h
        dcx     h
        dcx     h
        mov     a,m
        inx     h
        inx     h
        inx     h
        ora     a
        jz      UpdatedThis
        cpi     KIND4
        jz      UpdateThis
        cpi     KIND1366
        jnc     UpdateThis
        cpi     KIND1361
        jnc     UpdatedThis
        cpi     KIND346
        jnz     NoPlateOfHis
        push    h                ; a plate that is there, until he is beaten
        lxi     d,THINGACT-THINGX-1
        dad     d
        mov     a,m
        pop     h
        lxi     d,THINGSIZE
        ora     a
        jz      UpdateThis
        lda     OrbLastAct
        cpi     ORBOVER
        jc      UpdatedThis
        jmp     UpdateThis
NoPlateOfHis:
        cpi     KIND302
        jc      NotOfHis
        sui     KIND331          ; bones and what throws them go away from him: out of sight they are gone
        cpi     2
        jnc     UpdateThis
        mov     a,c
        sub     m
        cpi     2*NEARACROSS+1
        jc      UpdateThis
        xra     a
        push    h
        dcx     h
        dcx     h
        dcx     h
        mov     m,a
        lxi     d,THINGBITS
        dad     d
        mov     m,a
        inx     h
        inx     h
        mov     m,a              ; its picture
        pop     h
        lxi     d,THINGSIZE
        jmp     UpdatedThis
NotOfHis:
        .fi
        .do     SWIFTRIVER            ; so many slots are empty, or rest, that this comes first
        inx     h
        inx     h
        inx     h
        lda     UpdateBits
        ana     m
        dcx     h
        dcx     h
        dcx     h
        jz      UpdatedThis
        .fi
        .do     CORE             ; there are only two rooms, and in both all goes on wherever he is, but what is of the room
        mov     a,c              ; and rests, which has an event and act 0 or 1. Only the water and the Core begin by themselves
        sub     m
        cpi     2*NEARACROSS+1
        jc      UpdateThis
        push    h
        dcx     h
        dcx     h
        mov     a,m
        ora     a
        jz      GoesOnAfar
        dcx     h
        mov     a,m
        cpi     KIND191          ; and the Core, 1300, is after it. It puts its parts in their places
        jnc     GoesOnAfar
        lxi     d,THINGACT
        dad     d
        mov     a,m
        lxi     d,THINGSIZE
        cpi     2                ; so do shutters that are open or have shut
        jnc     GoesOnAfar
        pop     h
        jmp     UpdatedThis
GoesOnAfar:
        pop     h
        jmp     UpdateThis
        .el
        mov     a,c
        sub     m
HowNear:
        cpi     2*NEARACROSS+1
        jc      UpdateThis
        .do     CLINIC           ; blocks start and go on however far he is
        dcx     h
        dcx     h
        dcx     h
        mov     a,m
        inx     h
        inx     h
        inx     h
        cpi     KIND149
        jz      UpdateThis
        cpi     KIND157
        jz      UpdateThis
        .fi
        .do     CLIFF            ; a Night Spirit comes from far above or below, and its eyes fly until they are at the wall
        dcx     h
        dcx     h
        dcx     h
        mov     a,m
        inx     h
        inx     h
        inx     h
        sui     KIND213
        cpi     2
        jc      UpdateThis
        .fi
        .do     FIELDS           ; what somebody has thrown or spat flies on to the wall
        dcx     h
        dcx     h
        dcx     h
        mov     a,m
        inx     h
        inx     h
        inx     h
        .do     SWIFTDEPTHS           ; the kind serves what follows, too
        ora     a
        jz      UpdatedThis
        mov     e,a
        .fi
        sui     FIRSTTHROWN
        cpi     THROWNKINDS
        jc      UpdateThis
        .fi
        .do     CAVERN           ; of all that rests only three kinds go on
        dcx     h
        dcx     h
        dcx     h
        mov     a,m
        inx     h
        inx     h
        inx     h
        ora     a
        jz      UpdatedThis
        cpi     KIND241
        jz      UpdatedThis
        cpi     KIND246
        jz      UpdatedThis
        call    GoesOnFar
        jc      UpdateThis
        .fi
        .do     THRONE-ORB
        .do     SWIFTDEPTHS
        mov     a,e
        mvi     e,THINGSIZE
        .el
        dcx     h
        dcx     h
        dcx     h
        mov     a,m
        inx     h
        inx     h
        inx     h
        .fi
        .do     DEPTHS           ; so many are far that the shortest way counts. What is GoesOnFar for the rows, but for the triggers: they come up and down while he is near
        cpi     KIND320
        jnc     IsMade
        cpi     KIND310
        jnc     UpdatedThis
        cpi     KIND309
        jz      IfUp
        cpi     KIND4
        jz      UpdateThis
        cpi     KIND259
        jz      UpdateThis
        jmp     UpdatedThis
IfUp:
        call    IsButeUp
        jc      UpdateThis
        jmp     UpdatedThis
IsMade:
        cpi     KIND322
        jz      IfAwake
        cpi     KIND324
        jnz     UpdateThis
IfAwake:
        call    IsButeAwake
        jc      UpdateThis
        .el
        ora     a
        jz      UpdatedThis
        call    GoesOnFar
        jc      UpdateThis
        .fi
        .fi
        .do     NEST             ; Curly comes from however far she is
        dcx     h
        dcx     h
        dcx     h
        mov     a,m
        inx     h
        inx     h
        inx     h
        cpi     KIND180
        jz      UpdateThis
        .fi
        .do     RIVER            ; in the Artery all goes on wherever it is. Curly is made somewhere, and comes to his back from there
        call    IsSwimming
        jz      UpdateThis
        dcx     h
        dcx     h
        dcx     h
        mov     a,m
        inx     h
        inx     h
        inx     h
        cpi     KIND259
        jz      UpdateThis
        .fi
        .do     GIANT            ; Monster X goes on however far he is, and all that is his
        dcx     h
        dcx     h
        dcx     h
        mov     a,m
        inx     h
        inx     h
        inx     h
        cpi     KIND156
        jnc     UpdateThis
        .fi
        .do     RUIN             ; and the Sisters
        dcx     h
        dcx     h
        dcx     h
        mov     a,m
        inx     h
        inx     h
        inx     h
        cpi     KIND1500
        jnc     UpdateThis
        mov     a,c
        sub     m
        .fi
        .do     CHAPTER=2+RUIN
        adi     STILLNEAR-NEARACROSS
        cpi     2*STILLNEAR+1
        jc      MayFollow
        .fi
        .fi
UpdatedThis:
        dad     d
        dcr     b
        .do     DEPTHS+BALLOS+ORB
        rz
        mov     a,b
        ani     15
        jnz     UpdateNext       ; sixteen of them can take 20 ms
        push    b
        push    h
        call    PeekKeys
        pop     h
        pop     b
        lxi     d,THINGSIZE
        jmp     UpdateNext
        .el
        jnz     UpdateNext
        ret
        .fi
        .do     CHAPTER=2+RUIN
MayFollow:
        push    h
        push    d
        lxi     d,THINGACT-THINGX-1
        dad     d
        mov     a,m
        ani     FOLLOWS
        pop     d
        pop     h
        jz      UpdatedThis
        .fi
UpdateThis:
        call    PeekSafe
        push    h
        push    b
        .do     CAVERN
        dcx     h
        dcx     h
        dcx     h
        mov     a,m
        .do     SHAFTED
        cpi     KIND238
        jz      ShutsTurn
        .fi
        cpi     KIND246
        jz      HangsTurn
        inx     h
        inx     h
        inx     h
        .fi
        inx     h
        inx     h
        inx     h
        lda     UpdateBits
        ana     m
        jz      TooFar
        mov     a,m
        dcx     h
        ral
        jc      KnowDistance
        lda     SelfY+1          ; it matters only when he touches it
        call    IsClose
        jnc     TooFar
        dcx     h
        dcx     h
        lda     SelfX+1
        call    IsClose
        jnc     TooFar
        inx     h
        inx     h
KnowDistance:
        .do     RUIN             ; no room is higher than 16 tiles
        .el
        .do     EAST             ; in a room it does not matter how far up something is
        .do     CORE+ORB         ; see UpdateNext
        .el
        lda     MapWidth
        .do     CHAPTER=8
        cpi     30+1
        .el
        cpi     ROOMWIDTH+1
        .fi
        jc      HasATurn
        .do     RIVER
        call    IsSwimming
        jz      HasATurn
        .fi
        .do     CHAPTER=6
        lda     Fights
        ora     a
        jnz     HasATurn
        .fi
        .fi
        .fi
        .do     CHAPTER>2
        .do     CORE+ORB
        .el
        lda     EyeY+1
        sub     m
        adi     NEARDOWN
        cpi     2*NEARDOWN+1
        .do     MAZE
        jc      HasATurn
        push    h
        lxi     d,-THINGY-1
        dad     d
        mov     a,m
        pop     h
        .do     CLINIC
        cpi     KIND149
        jz      HasATurn
        cpi     KIND160          ; and Puu Black and its bubbles, high above
        jnc     HasATurn
        cpi     KIND157
        jnz     TooFar
        .el
        .do     NEST
        cpi     KIND180
        jnz     TooFar
        .el
        .do     RIVER
        cpi     KIND259
        jnz     TooFar
        .el
        .do     CLIFF
        sui     KIND213
        cpi     2
        jnc     TooFar
        .el
        .do     CAVERN+THRONE
        dcx     h
        dcx     h
        call    GoesOnFar
        inx     h
        inx     h
        jc      HasATurn
        push    h
        lxi     d,-THINGY-1
        dad     d
        mov     a,m
        pop     h
        .fi
        .do     FIELDS           ; what somebody has thrown or spat is gone when it flies out of sight above or below
        sui     FIRSTTHROWN
        cpi     THROWNKINDS
        jnc     TooFar
        lxi     d,-THINGY-1
        dad     d
        mvi     m,0
        lxi     d,THINGBITS
        dad     d
        mvi     m,0
        inx     h
        inx     h
        mvi     m,0              ; its picture
        jmp     TooFar
        .el
        .do     OUTER
        jmp     TooFar
        .el
        cpi     KIND156
        jc      TooFar
        .fi
        .fi
        .fi
        .fi
        .fi
        .fi
        .el
        jnc     TooFar
        .fi
        .fi
        .fi
        .fi
        .do     EAST
HasATurn:
        .fi
        lxi     d,-THINGY-1
        dad     d
        .fi
        .fi
        .do     UNDEAD
        .el
        shld    Slot
        lxi     d,THINGACT
        dad     d
        mov     a,m
        ora     a
        jm      Resting
        .do     CHAPTER>2+RUIN+ORB ; true is -1, and in the ruined Egg Corridor that bit is FOLLOWS
        ani     GLIDES
        jz      Awake
        lda     FrameCount
        xra     b                ; not all in the same frame
        rrc
        jnc     Gliding
        .fi
        .fi
Awake:
        .do     CHAPTER>9        ; energy in a frame that is not shown: nobody sees it bounce, and it takes much time where much lies about
        lhld    Slot
        mov     a,m
        cpi     KIND1
        jnz     Matters
        lda     Behind
        cpi     TOOLATE
        jc      Matters
        lxi     d,THINGACT+1     ; its clock goes on
        dad     d
        inr     m
        .do     ORB
        inr     m
        .fi
        jmp     TooFar
Matters:
        .fi
        .do     GIANT            ; an eye has nothing to do while the doors are shut
        lhld    Slot
        mov     a,m
        cpi     KIND1202
        jnz     HasToDo
        lda     DoorsFor
        ora     a
        jz      TooFar
HasToDo:
        .fi
        call    LoadMe
        .do     ORB
        lxi     h,FrameCount     ; the turn of the frame before
        dcr     m
        call    HasTurn
        lxi     h,FrameCount
        inr     m
        lda     MyKind
        cpi     KIND320          ; for her and the view one is enough
        jz      HasMoved
        cpi     KIND302
        jz      HasMoved
        cpi     KIND1366         ; and for the eyes, which go where the ring is
        jz      IsAnEye
        cpi     KIND342
        jnz     HasAnother
IsAnEye:
        lda     OrbLastAct
        cpi     ORBOVER
        jc      HasMoved
HasAnother:
        lda     MyAct
        ani     GLIDES
        lxi     h,HasMoved
        push    h
        jnz     GlidesOn         ; it only goes on: all ticks in such an act are twice as long
HasTurn:
        .fi
        lxi     h,MyShock
        mov     a,m
        ora     a
        jz      NotShocked
        dcr     m
NotShocked:
        lda     MyKind
        call    FindKind
        mov     e,m
        inx     h
        mov     d,m
        .do     ORB
        .el
        lxi     h,HasMoved
        push    h
        .fi
        xchg
        pchl
HasMoved:
        call    TouchThing
        call    StoreMe
ForTheShots:
        .do     ORB              ; one may come before the next turn
        call    ListTarget
        .el
        .do     CHAPTER=1
        lxi     h,Shots
        lda     Shots+SHOTSIZE
        ora     m
        .el
        lda     AnyShots
        ora     a
        .fi
        cnz     ListTarget
        .fi
TooFar:
        pop     b
        pop     h
        .do     UNDEAD
UpdatedThis:
        lxi     d,THINGSIZE
        dad     d
        dcr     b
        jnz     UpdateNext
        ret
        .el
        lxi     d,THINGSIZE
        jmp     UpdatedThis
        .fi

        .do     UNDEAD
        .el
        .do     CHAPTER>2+RUIN
; The act at HL. It goes on as it went.
        .do     ORB
GlidesOn:
        lhld    MyXM             ; and MyYM
        mov     c,l
        mov     b,h
        lxi     h,MyX
        call    GlideBy
        mov     c,b
        .el
Gliding:
        inx     h
        inx     h
        mov     c,m              ; its speeds
        inx     h
        mov     b,m
        inx     h
        mov     a,m              ; its shock
        ora     a
        jz      GlidesOn
        dcr     m
GlidesOn:
        lhld    Slot
        mov     a,m
        push    psw
        inx     h
        inx     h
        call    GlideBy
        mov     c,b
        call    GlideBy
        pop     psw
        call    FindKind
        jmp     ForTheShots
        .fi
; Move the place at HL, which goes on to the next, by a frame at speed C.
GlideBy:
        mov     a,c
        ral
        sbb     a
        mov     d,a
        mov     a,c
        add     a
        add     a
        mov     e,a
        mov     a,c
        rlc
        rlc
        xra     d
        ani     3
        xra     d
        mov     d,a
        mov     a,m
        add     e
        mov     m,a
        inx     h
        mov     a,m
        adc     d
        mov     m,a
        inx     h
        ret
        .fi

; A mushroom that stands on the ground, the act at HL. Copying each of a dozen to Me and back
; in every frame takes too long. It needs that only when it is hit or close to him, or when
; Dice says that it does something now.
Resting:
        .do     CHAPTER=1+VILLAGE
        cpi     BLINKS
        jz      Blinking
        inx     h
        inx     h
        inx     h
        inx     h
        mov     a,m              ; its shock
        ora     a
        jnz     Awake
        call    Random
        sta     Dice
        cpi     WALKS+TURNS
        jnc     NotNow
        lda     Behind           ; nor while there is too little time for those that walk
        ora     a
        jnz     NotNow
        lxi     h,EyeX+1         ; but only where that can be seen
        lxi     b,SEENACROSS*256+SEENDOWN
        call    IsAround
        jc      Awake
        jmp     NotNow
        .el
; A Critter that sits, one that comes when he passes, or an item in a wall: those need it only
; when he is close, or when they were hit.
        cpi     BLINKS
        jz      Blinking
        cpi     STAYSHID
        jz      OnlyHit
        lxi     h,SelfX+1
        lxi     b,3*256+128
        cpi     UNSEEN
        jnz     ItSits
        call    IsAround
        jc      Awake
        jmp     TooFar
ItSits:
        lxi     b,15*256+11
        call    IsAround
        jc      Awake
OnlyHit:
        lhld    Slot
        .do     NEST             ; a shell stays what it is
        lxi     d,THINGBITS
        dad     d
        mov     a,m
        ani     UNTOUCHED
        jnz     StaysAsleep
        lhld    Slot
        .fi
        lxi     d,THINGSHOCK
        dad     d
        mov     a,m
        ora     a
        jnz     Awake
        .do     EAST
        jmp     NotNow           ; a Mannan harms him, too
        .el
        jmp     StaysAsleep
        .fi
        .fi
Blinking:
        lda     FrameCount
        ani     3
        jz      Awake
NotNow:
        lxi     h,SelfX+1
        lxi     b,4*256+4
        call    IsAround
        jnc     StaysAsleep
        lda     SafeTime         ; close to him it can hurt him, or he looks at it
        ora     a
        jz      Awake
        lda     Inspecting
        ora     a
        jnz     Awake
StaysAsleep:
        .do     CHAPTER=1
        lda     Shots
        lxi     h,Shots+SHOTSIZE
        ora     m
        .el
        lda     AnyShots
        ora     a
        .fi
        jz      TooFar
        .do     CAVERN
StaysForShots:
        .fi
        lhld    Slot
        mov     a,m
        call    FindKind
        jmp     ForTheShots

; Carry if the thing at Slot is less than B half tiles across and C down from what HL
; points to: the upper bytes of EyeX and EyeY, or of SelfX and SelfY.
IsAround:
        xchg
        lhld    Slot
        inx     h
        inx     h
        inx     h
        call    IsAlong
        rnc
        inx     h
        inx     h
        inx     d
        inx     d
        mov     b,c
IsAlong:
        ldax    d
        sub     m
        jp      IsAfter
        cma
        inr     a
IsAfter:
        cmp     b
        ret

        .fi
; Note this thing for the shots, if they can hit it.
ListTarget:
        .do     SANDY+MAZE-OUTER ; 4A to 6B, some of which are full: as long as what they had, so nothing else of them moved
        lhld    Slot             ; one that rests is not in Me: there is who was before it
        lxi     b,THINGX+1       ; which is half of THINGBITS and of KINDFLAGS
        dad     b
        mov     d,h
        mov     e,l
        dad     b
        mov     a,m
        ani     UNTOUCHED
        rnz
        lhld    MyRecord
        dad     b
        dad     b
        mov     a,m
        ani     SHOOTABLE+ARMOUR
        rz
        nop
        nop
        .el
        .do     CHAPTER>5
        lhld    Slot             ; the same
        lxi     d,THINGBITS
        dad     d
        mov     a,m
        ani     UNTOUCHED
        rnz
        .fi
        lhld    MyRecord
        lxi     d,KINDFLAGS
        dad     d
        mov     a,m
        .do     CHAPTER=1
        ani     SHOOTABLE
        .el
        ani     SHOOTABLE+ARMOUR
        .fi
        rz
        lhld    Slot
        lxi     d,THINGX+1
        dad     d
        xchg
        .fi
        lhld    TargetEnd
        mov     m,e
        inx     h
        mov     m,d
        inx     h
        shld    TargetEnd
        lxi     h,TargetCount
        inr     m
        ret

; The routines of the kinds. Each moves Me by a frame. More are in enemies.inc.
ActNothing:
        ret

; Two pictures in turn. It needs no more than every fourth frame: see Resting.
BLINKS  .eq     $81
        .do     CHAPTER>1
SITS    .eq     $80              ; more acts for which Resting is enough
UNSEEN  .eq     $82
STAYSHID .eq     $83
        .fi
        .do     RUIN+PIGNONS+CAVERN+THRONE ; nobody needs that there
        .el
ActBlink:
        mvi     a,BLINKS
        sta     MyAct
        lda     FrameCount
        rrc
        rrc
        ani     1
        lhld    MyRecord
        inx     h
        inx     h
        add     m
        sta     MyPicture
        ret
        .fi

        .do     CHAPTER=1
; A line down the whole room. It follows him up and down.
ActTrigger:
        lhld    SelfY
        shld    MyY
        ret
        .el
        .do     FIELDS-THRONE           ; nobody needs that there
        .do     PIGNONS+CAVERN
        .el
; What OnNXT leaves for BASIC, in the room of the line that nobody needs, so that nothing else has another address than before:
; pictures are kept by theirs, and the walks in tests/fields-a and -b would lead nowhere.
        .do     MASKED
        .el
        .fi
        .fi
        .el
        .do     ORB
        .el
; A line from wall to wall: it follows him to both sides, or up and down if its bit to face
; right is set, as fast as anything can be.
ActTrigger:
        lxi     h,0
        shld    MyXM             ; and MyYM
        .do     EAST
        lxi     h,MyBits         ; one that something else becomes has it not yet
        mov     a,m
        ori     RUNSONTOUCH
        mov     m,a
        .el
        lda     MyBits
        .fi
        ani     FACESRIGHT
        jnz     FollowDown
        lhld    MyX
        xchg
        lhld    SelfX
        call    SpeedTo
        sta     MyXM
        jmp     MoveMe
FollowDown:
        lhld    MyY
        xchg
        lhld    SelfY
        call    SpeedTo
        sta     MyYM
        jmp     MoveMe
; A = the speed that brings a place DE to HL in one frame, or the highest that way.
SpeedTo:
        call    Subtract
        call    Halve
        call    Halve
        mov     a,h
        ora     a
        jm      SpeedBack
        mvi     a,TOPFALL
        rnz
        cmp     l
        rc
        mov     a,l
        ret
SpeedBack:
        inr     a
        mvi     a,-TOPFALL&$ff
        rnz
        cmp     l
        rnc
        mov     a,l
        ret
        .fi
        .fi
        .fi

TouchThing:
        lda     ScriptOn
        ora     a
        rnz
        lxi     h,MyX+1
        lda     SelfX+1
        call    IsClose
        rnc
        lxi     h,MyY+1
        lda     SelfY+1
        call    IsClose
        rnc
        lda     MyBits
        ani     RUNSONTOUCH+RUNSONDOWN
        jz      MaybeHarm
        ani     RUNSONTOUCH
        jnz     MaybeRun
        lda     Inspecting
        ora     a
        rz
MaybeRun:
        call    Touches
        rnc
        lda     MyBits
        ani     RUNSONTOUCH
        jnz     RunMyEvent
        mov     h,a
        mov     l,a
        shld    PlayerXM
RunMyEvent:
        lda     MyEvent
        jmp     StartEvent
MaybeHarm:
        .do     RIVER
        lxi     h,MyKind
        mov     a,m
        cpi     KIND197
        jnz     MaybeIron
        lda     MyXM             ; a fish on its way there
        rlc
        rnc
MaybeIron:
        mov     a,m
        cpi     KIND1400
        jnz     DoesHarm
        lda     MyAct
        cpi     IRONDIES
        rnc
DoesHarm:
        .fi
        .do     MANYTHINGS       ; the Demon does none once he is beaten
        lda     MyAct
        cpi     50
        jc      DoesHarm
        lda     MyKind
        cpi     KIND276
        rz
DoesHarm:
        .fi
        .do     KINGS+UNDEAD+DEPTHS+BALLOS+ORB ; neither of the Doctor's shapes does while it is not to be seen, nor lightning that gathers
        lda     MyBits
        ani     HARMS
        rz
        .fi
        lhld    MyRecord
        lxi     d,KINDHARM
        dad     d
        mov     a,m
        ora     a
        rz
        push    psw
        call    Touches
        pop     b
        rnc
        .do     CHAPTER=2
        lhld    MyRecord
        lxi     d,KINDFLAGS
        dad     d
        mov     a,m
        ani     SAFEBEHIND
        jnz     HurtsAhead
        .fi
        .do     FLIERS
        lda     MyAct
        cpi     COMESDOWN
        lda     MyCount          ; one that falls on him hurts so much
        jz      HarmHim
        .fi
        .do     CLINIC+NEST
        lda     MyKind
        cpi     KIND147
        jnz     HurtsAlways
        lda     MyAct            ; a Critter that has flown
        ani     HASFLOWN
        jz      HurtsAlways
        mvi     b,2
        lda     MyAct
        ani     4
        jz      HurtsAlways
        inr     b                ; it is coming down just now
HurtsAlways:
        .fi
        mov     a,b
        jmp     HarmHim

; Carry if he touches Me.
Touches:
        lhld    MyRecord
        lxi     d,KINDFLAGS
        dad     d
        mov     a,m
        ani     SOLIDSOFT
        lxi     b,2*256+2        ; 2 pixels to each side of his middle
        .do     SHAFTED          ; he stands on the rocket when he flips its switch
        jnz     WholeHim
        lda     MyKind
        cpi     KIND97           ; and on a fan when he switches it on
        jz      WholeHim
        cpi     KIND231
        jnz     ThinHim
WholeHim:
        .el
        jz      ThinHim
        .fi
        lxi     b,5*256+8
ThinHim:
        lxi     h,SelfX

; Carry if my box and one around the place at HL touch, which reaches B pixels to the
; sides and C up and down.
InMyBox:
        shld    Point
        mov     h,b
        mov     l,c
        shld    Margins
        lhld    MyRecord
        lxi     d,KINDBOX
        dad     d
        mov     a,m
        add     b
        mov     b,a
        mov     c,a
        inx     h
        push    h
        call    NextPoint
        xchg
        lhld    MyX
        xchg
        call    IsWithin
        pop     h
        rnc
        lda     Margins
        mov     c,a
        add     m
        mov     b,a
        inx     h
        mov     a,m
        add     c
        mov     c,a
        call    NextPoint
        xchg
        lhld    MyY
        xchg
; Carry if HL is less than B pixels before DE and less than C after it.
IsWithin:
        mov     a,l
        sub     e
        mov     l,a
        mov     a,h
        sbb     d
        mov     h,a
        push    h
        mov     l,b
        call    ToUnits
        pop     d
        dad     d
        mov     a,h
        ora     a
        rm                       ; with carry clear, as below
        ora     l
        rz
        xchg
        mov     a,b
        add     c
        mov     l,a
        call    ToUnits
        mov     a,e
        sub     l
        mov     a,d
        sbb     h
        ret
; HL = the word at Point, which goes on to the next.
NextPoint:
        lhld    Point
        mov     e,m
        inx     h
        mov     d,m
        inx     h
        shld    Point
        xchg
        ret
; HL = L pixels of the original.
ToUnits:
        mvi     h,0
        dad     h
        dad     h
        dad     h
        dad     h
        dad     h
        ret

; Call the routine at HL for each thing whose event is Wanted, as Me.
EachWanted:
        shld    WantedDoes+1
        lxi     h,Things
        shld    Slot
        mvi     a,MOSTTHINGS
NextWanted:
        sta     ThingsLeft
        lhld    Slot
        inx     h
        lda     WantedThing
        cmp     m
        jnz     NotWanted
        call    LoadMe
WantedDoes:
        call    ActNothing
        call    StoreMe
NotWanted:
        call    NextSlot
        lda     ThingsLeft
        dcr     a
        jnz     NextWanted
        ret

; What scripts do with things: become another kind, begin to do something, go away
; for good. NewLook is a kind or an act, and in its top bits which way to face: left,
; right, towards him.
ChangeMe:
        lda     NewLook
        ani     63
        call    BecomeKind
        jmp     FaceMe
DirectMe:
        lda     NewLook
        ani     63
        .do     HASBLADE
        mov     l,a              ; whatever he did before, this begins now
        mvi     h,0
        shld    MyAct            ; and MyTimer
        .el
        sta     MyAct
        .fi
FaceMe:
        lda     NewLook
        rlc
        rlc
        ani     3
        cpi     2
        .do     EAST
        jc      FaceRight
        rnz                      ; as before
        .el
        jnz     FaceRight
        .fi
; To him, if he is further right.
FaceHim:
        lhld    SelfX
        xchg
        lhld    MyX
        mov     a,l
        sub     e
        mov     a,h
        sbb     d
        mvi     a,0
        ral
FaceRight:
        ora     a
        lda     MyBits
        jz      FaceLeft
        ori     FACESRIGHT
        jmp     Faced
FaceLeft:
        ani     $ff-FACESRIGHT
Faced:
        sta     MyBits
        ret
RemoveMe:
        .do     DIVIDED
        call    OriginOf
        mvi     m,0
        .fi
        lxi     h,0
        shld    MyKind           ; and MyEvent
        mov     a,h
        sta     MyBits
        sta     MyPicture
        lda     MyFlag
        ora     a
        rz
        jmp     SetFlag
        .do     CHAPTER=4+PIGNONS
        .el
WatchMe:
        lhld    Slot
        shld    Watched
        ret
        .fi

; Draw every thing where it is.
        .do     CHAPTER=4
BIGACROSS .eq   6
ACROSSVIEW .eq  24+4+BIGACROSS
        .el
        .do     CHAPTER=6        ; Omega is as wide as the frog
BIGACROSS .eq   6
ACROSSVIEW .eq  24+4+BIGACROSS
        .el
BIGACROSS .eq   4                ; how far out of view a middle can be, in half tiles, when
ACROSSVIEW .eq  24+2+BIGACROSS   ; the biggest one still shows
        .fi
        .fi
BIGDOWN .eq     3
        .do     CHAPTER=6
; What of Omega is lower than the floor of its room does not show. Nothing that is drawn after it is as low.
OMEGASFLOOR .eq 14               ; tiles
Buries:
        push    psw
        lda     CameraY
        cma
        adi     OMEGASFLOOR+1
        cpi     8
        cc      SetPages
        pop     psw
        ret
SetPages:
        sta     UpperPages+1
        sta     LowerPages+1
        ret
        .fi
DrawThings:
        call    TintPlain
        .do     CHAPTER=1
        lda     CameraX          ; the corner of the view in half tiles, less that
        mov     l,a
        lda     CameraX+1
        rar
        mov     a,l
        rar
        ora     a
        rar
        .el
        lhld    CameraX          ; the corner of the view in half tiles, less that: a quarter,
        dad     h                ; as wide as the corridor is
        dad     h
        dad     h
        dad     h
        dad     h
        dad     h
        mov     a,h
        .fi
        sui     BIGACROSS
        sta     ViewLeft
        lda     CameraY
        add     a
        sui     BIGDOWN
        sta     ViewTop
        .do     GIANT
        call    DrawMonster
        .fi
        .do     CORE
        call    DrawWater
        call    DrawCore
        .fi
        .do     UNDEAD
        call    DrawUndead
        .fi
        .do     ORB
        call    DrawOrb
        .fi
        .do     CHAPTER=6
        mvi     a,8
        call    SetPages
        .fi
        .do     CHAPTER=1
        lxi     h,Things+THINGPICTURE
        lxi     d,THINGSIZE
        mvi     b,MOSTTHINGS
DrawNext:
        mov     a,m
        ora     a
        jnz     DrawThis
DrawnThis:
        dad     d
        dcr     b
        jnz     DrawNext
        ret
DrawThis:
        mov     c,a
        push    h
        dcx     h
        dcx     h
        dcx     h
        lda     ViewTop
        mov     e,a
        mov     a,m
        sub     e
        cpi     16+1+BIGDOWN+KINGS+KINGS+ORB ; of the swollen Doctor the head shows still
        jnc     OutOfView
        dcx     h
        dcx     h
        lda     ViewLeft
        mov     e,a
        mov     a,m
        sub     e
        cpi     24+2+BIGACROSS
        jnc     OutOfView
        pop     h
        push    h
        push    b
        mov     a,c
        call    DrawThing
        pop     b
OutOfView:
        pop     h
        lxi     d,THINGSIZE
        jmp     DrawnThis
        .el
        lxi     h,Things+THINGX+1
        lxi     d,THINGSIZE
        mvi     b,MOSTTHINGS
DrawNext:
        lda     ViewLeft
        mov     c,a
DrawnThis:
        mov     a,m
        sub     c
        cpi     ACROSSVIEW
        jc      DrawThis
OutOfView:
        dad     d
        dcr     b
        jnz     DrawnThis
        ret
DrawThis:
        push    h
        push    b
        inx     h
        inx     h
        lda     ViewTop
        mov     c,a
        mov     a,m
        sub     c
        cpi     16+1+BIGDOWN+KINGS+KINGS+ORB ; of the swollen Doctor the head shows still
        jnc     NotDrawn
        inx     h
        inx     h
        inx     h                ; its picture
        mov     a,m
        ora     a
        cnz     DrawThing
NotDrawn:
        .do     EAST
        call    PeekKeys         ; they can take 50 ms
        .fi
        pop     b
        pop     h
        lxi     d,THINGSIZE
        jmp     OutOfView
        .fi
; Picture A, of the slot that HL points into.
DrawThing:
        call    PeekSafe
        call    TintKind
        cpi     BIGPICTURE
        jnc     DrawBig
        xchg
        mov     l,a
        mvi     h,0
        dad     h
        dad     h
        dad     h
        lxi     b,ThingPictures-8
        dad     b
        push    h
        xchg
        dcx     h
        dcx     h
        mov     a,m
        cma
        ani     FACESRIGHT
        rrc                      ; MIRRORED
        sta     Mirror
        dcx     h
        mov     d,m
        dcx     h
        mov     e,m
        dcx     h
        push    h
        xchg
        call    ToPixels
        mov     b,h
        .do     CHAPTER<3
        mov     c,l
        .el
        mov     a,l              ; at every second line, so that more of them are Kept
        ani     $fe
        mov     c,a
        .fi
        pop     h
        mov     d,m
        dcx     h
        mov     e,m
        xchg
        call    ToPixels
        xchg
        pop     h
        jmp     DrawSprite

        .do     EAST
        .do     CHAPTER=6
WIDTHBITS .eq   $3e
DOUBLED .eq     $40              ; a left half. The right one is the same the other way round
        .el
WIDTHBITS .eq   $7e              ; the last one is for a picture that reaches further down
        .fi
        .el
WIDTHBITS .eq   $7f
        .fi
        .do     CHAPTER=6
MoveBigX:
        lhld    BigX
        dad     d
        shld    BigX
        ret
        .fi
; The same for a big picture. It is made of strips of 8 columns, each of which knows
; the columns beside it.
DrawBig:
        .do     KINGS+ORB
        mov     b,a
        sui     TALLPICTURE
        sta     WhichTall
        mov     a,b
        .fi
        .do     CHAPTER=6
; Turned columns of all three parts of Omega are kept: the shell's where those of any wide picture are, the others' where only a larger map
; has cells.
KEEPSOMEGA .eq  DOUBLEWIDTH+2*2+3 ; for each half of the lines
; What of a Sunstone that slides is beyond the hole is behind the rock.
INHOLE  .eq     32
        cpi     PICTURE124+1
        mov     b,a
        mvi     a,96+8+5
        jnz     InTheView
        mvi     a,INHOLE
InTheView:
        sta     BeginsInView+1
        mov     a,b
        lxi     d,WideUpper
        lxi     b,WIDESIZE
        cpi     PICTURE1101
        jc      HaveWide
        lxi     d,MapCells+OMEGACELLS
        lxi     b,KEEPSOMEGA
        cpi     PICTURE1102
        jc      HaveWide
        lxi     d,MapCells+OMEGACELLS+KEEPSOMEGA+KEEPSOMEGA
HaveWide:
        xchg
        shld    KeepUpper+1
        dad     b
        shld    KeepLower+1
        xchg
        cpi     PICTURE1100
        cnc     Buries
        .fi
        sui     BIGPICTURE
        mov     e,a
        add     a
        add     e
        mov     e,a
        mvi     d,0
        xchg
        lxi     b,BigPictures
        dad     b
        mov     b,m              ; its upper lines
        inx     h
        mov     c,m              ; and its lower
        inx     h
        mov     a,m
        sta     BigShape
        push    b
        lxi     h,THINGSHOCK-8
        dad     d
        mov     a,m
        ani     1
        sta     BigTrembles
        xchg
        dcx     h
        dcx     h
        mov     a,m
        ani     FACESRIGHT
        sta     BigFaces
        dcx     h
        mov     d,m
        dcx     h
        mov     e,m
        dcx     h
        push    h
        xchg
        call    ToPixels
        dcx     h                ; 12 lines are 2 more to each side than 8
        dcx     h
        lda     BigShape
        ora     a
        jp      InTheMiddle
        dcx     h
        dcx     h
InTheMiddle:
        .do     EAST
        rrc
        jnc     NotLower
        inx     h
        inx     h
NotLower:
        .fi
        .do     CHAPTER>2
        mov     a,l              ; as in DrawThing
        ani     $fe
        .do     CHAPTER=6
        lxi     d,LeapsAbove
        xchg
        sub     m
        xchg
        .fi
        mov     l,a
        .fi
        .do     ORB              ; the middle of 24 lines is where that of 16 is, and only the Doctor's are all above his feet
        lda     WhichTall
        cpi     2
        jnc     NotAnEye
        lxi     d,4
        dad     d
NotAnEye:
        pop     d                ; all big ones are at whole pages, but for what he stands on
        push    d
        lda     StandsOn
        adi     THINGX+1
        cmp     e
        jnz     AtWholePage
        lda     StandsOn+1
        cmp     d
        jz      AsHeStands
AtWholePage:
        lxi     d,4
        dad     d
        mov     a,l
        ani     $f8
        mov     l,a
AsHeStands:
        .fi
        shld    BigY
        pop     h
        mov     d,m
        dcx     h
        mov     e,m
        xchg
        call    ToPixels
        lda     BigShape
        .do     EAST
        ani     WIDTHBITS
        rrc
        .el
        add     a                ; twice its width
        rrc
        rrc
        .fi
        cma
        adi     5
        mov     e,a
        .do     CHAPTER=1
        mvi     d,$ff
        .el
        sbb     a                ; one of 8 columns is where a small one is
        cma
        mov     d,a
        .fi
        dad     d
        .do     CHAPTER=1+VILLAGE
        lda     BigShape
        ora     a
        jp      InTheCentre
        lxi     d,2
        lda     BigFaces
        ora     a
        jnz     Forward
        lxi     d,-2
Forward:
        dad     d
InTheCentre:
        .fi
        lda     BigTrembles
        mov     e,a
        mvi     d,0
        dad     d
        shld    BigX
        .do     CHAPTER=6
        lda     BigShape
        ani     DOUBLED
        jz      BothRows
        sta     BigFaces
        lxi     d,-10
        call    MoveBigX
        pop     b
        push    b
        call    TwoRows
        lxi     h,BigY           ; the page of its upper lines again
        mov     a,m
        sui     8
        mov     m,a
        inx     h
        mov     a,m
        sbi     0
        mov     m,a
        xra     a
        sta     BigFaces
        lxi     d,20
        call    MoveBigX
BothRows:
        pop     b
TwoRows:
        push    b
KeepUpper:
        lxi     h,WideUpper
        shld    WideAt
        .el
        .do     KINGS+ORB
        lda     WhichTall
        .do     ORB
        cpi     2
        .el
        cpi     7
        .fi
        jnc     NotTall
        mov     e,a
        .do     KINGS
        lda     CutAway
        cpi     1
        jnc     NoHead
        .fi
        lhld    BigY
        push    h
        lxi     b,-8
        dad     b
        shld    BigY
        lxi     h,WideHead
        shld    WideAt
        mvi     d,0
        lxi     h,TallHeads
        dad     d
        mov     a,m
        call    DrawHalf
        pop     h
        shld    BigY
        .do     KINGS
        lda     CutAway
NoHead:
        cpi     2
        jz      NoChest
        .fi
NotTall:
        .fi
        lxi     h,WideUpper
        shld    WideAt
        pop     b
        push    b
        .fi
        mov     a,b
        call    DrawHalf
        .do     KINGS
NoChest:
        .fi
        .do     CHAPTER=6
KeepLower:
        .fi
        lxi     h,WideLower
        shld    WideAt
        lhld    BigY
        lxi     d,8
        dad     d
        shld    BigY
        pop     b
        mov     a,c
        .do     SHAFTED          ; the rocket and the presses are no higher than a tile
        cpi     NOLOWER
        rz
        .fi
; The lines that begin A times 4 columns into BigColumns.
DrawHalf:
        .do     ORB
        cpi     BLANKHALF
        rz
        .fi
        mov     l,a
        mvi     h,0
        dad     h
        dad     h
        lxi     d,BigColumns
        .do     CHAPTER=4
        lda     BigShape
        ani     WIDTHBITS
        mov     c,a
        cpi     MOSTWIDE+1
        jc      WhichColumns
        lxi     d,FrogColumns
WhichColumns:
        dad     d
        push    h
        .el
        dad     d
        push    h
        lda     BigShape
        ani     WIDTHBITS
        mov     c,a
        .fi
        .do     CHAPTER=6
        lda     BeginsInView+1
        cpi     INHOLE
        lhld    BigX
        lxi     d,-HOLELEFT
        dad     d
        jz      InStrips
        .fi
; At once if the view and its spare columns have room for it. That is much faster.
        lhld    CameraX
        xchg
        lhld    BigX
        call    Subtract
        lxi     d,7
        dad     d
        mov     a,h
        ora     a
        jnz     InStrips
        mov     a,l
        add     c
        cpi     96+8+7
        jnc     InStrips
        mov     a,c
        .do     CHAPTER=4
; The frog's room has few blocks. So where a larger map has more, the last halves of its two pictures are kept.
TURNEDFROG .eq  MOSTBLOCKS-87
        cpi     MOSTWIDE+1
        jc      NotTheFrog
        lxi     h,FrogPart       ; the next of the four
        inr     m
        mov     a,m
        ani     3
        adi     /BLOCKS
        mov     h,a
        mvi     l,TURNEDFROG
        shld    WideAt
        mov     a,c
NotTheFrog:
        .fi
        call    SetColumns
        mvi     b,WHOLE
        mov     a,c
        cpi     MOSTKEPT+1
        jc      NotWide
        mvi     b,WHOLE+BROAD
NotWide:
        lda     BigFaces
        ora     a
        .do     CHAPTER=6
        jnz     TurnsForward
        lda     BigShape
        ani     DOUBLED
        mvi     a,MIRRORED
        jz      TurnsRound
; The columns of the left half in the other order are the right one.
        lxi     h,Frame-STRIDE-8+DOUBLEWIDTH+1
        mvi     a,$2b            ; DCX H
        call    DrawsLike
TurnsForward:
        xra     a
TurnsRound:
        ora     b
        .el
        mov     a,b
        jnz     WholeForward
        ori     MIRRORED
WholeForward:
        .fi
        sta     Mirror
        lhld    BigY
        mov     b,h
        mov     c,l
        lhld    BigX
        xchg
        pop     h
        call    DrawSprite
        .do     CHAPTER=6
        lxi     h,Frame-STRIDE-8
        mvi     a,$23            ; INX H
        call    DrawsLike
        .fi
        mvi     a,8
; Pictures are A columns wide from now on.
SetColumns:
        push    psw              ; so many squares of colour
        adi     3
        rrc
        rrc
        ani     $3f
        sta     TintWide
        pop     psw
        .do     EAST
        adi     3                ; and the edges, and one more if they are odd: DrawPage draws two at a time
        ani     $fe
        .el
        inr     a                ; and the edges
        inr     a
        .fi
        add     a
        sta     ColumnBytes+1
        ret
        .do     CHAPTER=6
; From where on DrawPage draws, and how it goes on.
DrawsLike:
        shld    DrawAt+1
        sta     DrawStep
        sta     DrawStep2
        ret
        .fi

        .do     EAST
; Or else only the columns that the view has room for. HL = where it begins in the view, and 7 more.
InStrips:
        xthl                     ; its columns
        push    b
        call    CopyRow
        pop     b
        pop     h
        mvi     e,0              ; how many are left out before it
        mov     a,h
        ora     a
        jp      BeginsInView
        mov     a,l
        cma
        inr     a
        mov     e,a
        mov     a,c
        sub     e
        rc
        rz
        mov     c,a
        mvi     l,0
BeginsInView:
        mvi     a,96+8+5
        sub     l
        rc
        rz
        cmp     c
        jc      EndsInView
        mov     a,c
EndsInView:
        call    SetColumns
        mvi     a,READY
        sta     Mirror
        mvi     d,0
        lhld    BigX
        dad     d
        push    h
        lxi     h,BigRow
        dad     d
        xchg
        lhld    BigY
        mov     b,h
        mov     c,l
        pop     h
        xchg
        call    DrawSprite
        xra     a                ; what lay there for later is lost
        sta     WideUpper+2
        .do     KINGS+ORB
        sta     WideHead+2
        .fi
        sta     WideLower+2
        mvi     a,8
        jmp     SetColumns
        .el
; Or else 8 columns at a time.
InStrips:
        pop     h
        push    b
        call    CopyRow
        pop     b
        mvi     a,READY
        sta     Mirror
        lhld    BigX
        xchg
        lxi     h,BigRow
NextStrip:
        push    b
        push    d
        push    h
        push    h
        lhld    BigY
        mov     b,h
        mov     c,l
        pop     h
        call    DrawSprite
        pop     h
        lxi     b,8
        dad     b
        xthl
        dad     b
        xchg
        pop     h
        pop     b
        mov     a,c
        sui     8
        mov     c,a
        rz
        jnc     NextStrip
        ret
        .fi

; For DrawSprite: the columns at HL to BigRow.
CopyBig:
        call    CopyRow
        lxi     h,BigRow
        jmp     HaveCopy
CopyRow:
        push    h
        lxi     h,BigRow
        lxi     b,WIDEST
        call    ClearBytes
        pop     h
        lda     BigShape
        ani     WIDTHBITS
        mov     b,a
        lda     BigFaces
        ora     a
        mvi     a,$23            ; INX H
        jnz     BigWay
        .do     CHAPTER=6
        lda     DrawStep         ; what is drawn the other way round is not copied so, too
        cpi     $2b
        mvi     a,$23
        jz      BigWay
        .fi
        mov     e,b
        mvi     d,0
        dad     d
        dcx     h
        mvi     a,$2b            ; DCX H
BigWay:
        sta     BigStep
        lxi     d,BigRow+2
CopyColumns:
        mov     a,m
        stax    d
        inx     d
BigStep:
        inx     h
        dcr     b
        jnz     CopyColumns
        .do     CHAPTER=6
        lda     BigShape         ; half of a picture: beyond the middle there is the same column once more,
        ani     DOUBLED          ; which its clear edge would take away
        rz
        lda     BigStep
        cpi     $23
        xchg
        jz      BeyondTheLast
        lda     BigRow+2
        sta     BigRow+1
        ret
BeyondTheLast:
        dcx     h
        mov     a,m
        inx     h
        mov     m,a
        .fi
        ret

; HL = the pixel where an 8 pixel wide picture at place HL begins.
ToPixels:
        mov     a,l
        rlc
        rlc
        ani     3
        mov     l,h
        mvi     h,0
        dad     h
        dad     h
        ora     l
        mov     l,a
        ret
