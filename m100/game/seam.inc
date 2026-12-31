; The Egg Corridor is 300 tiles long, and a map holds 127 at most. So it is three stages
; that share some of their columns, more than the view shows. Where he comes near the
; end of one he goes on in the next, and everything alive there comes along: what is
; near does not change, and nothing of this can be seen.
;
; Things have a number in the whole corridor, so that each is there only once. Taken
; has a bit for each that is or was in a slot. Their numbers begin at FIRSTTAKEN, so that
; what tests and sets flags does it for these, too. Origins has the number of the thing in
; each slot, 0 for what was not there from the start.

        .do     DIVIDED          ; the Labyrinth has no such rooms
        .do     FIELDS
; The pieces of the Plantation are beside one another, too. Each has a home: the columns and rows where he can be while it is there. Once he is
; outside of it the first piece whose home has him comes. The homes overlap. Columns are the same on all pieces, and only rows are not.
CrossSeam:
        lda     ScriptOn         ; an event counts on its things and places
        ora     a
        rnz
        lda     Stage
        .do     MASKED+PIGNONS+CAVERN+THRONE           ; in part A they are the first
        sui     STAGESEAMS
        .fi
        cpi     SEAMPARTS
        rnc
        mov     e,a
        lxi     h,MapFrom2
        .do     HALL             ; there the pieces are beside one another, and it is the columns that each counts from its own first
        lda     TileX
        sub     m
        mov     b,a
        lda     TileY
        mov     c,a
        .el
        lda     TileY
        sub     m
        mov     c,a              ; his row in the whole room
        lda     TileX
        mov     b,a
        .fi
        mov     a,e
        add     a
        add     a
        mov     e,a
        mvi     d,0
        lxi     h,Seams
        dad     d
        call    IsAtHome
        rc
        lxi     h,Seams
NextPiece:
        call    IsAtHome
        mov     a,d
        jc      HasThisHome
        inr     d
        cpi     SEAMPARTS-1
        jnz     NextPiece
        ret
HasThisHome:
        mov     d,a
        lda     MapFrom2
        push    psw
        mov     a,d
        .do     MASKED+PIGNONS+CAVERN+THRONE    
        adi     STAGESEAMS
        .fi
        call    LoadStage
        pop     psw
        mov     b,a
        lda     MapFrom2
        sub     b
        mov     b,a              ; so many rows further down all is on this piece
        add     a
        sta     SeamBy
        .do     HALL
        sbb     a                ; 66 columns twice are more than half of 256, so what falls out of A is the sign
        sta     SeamWay
        lxi     h,TileX
        mov     a,m
        add     b
        mov     m,a
        lxi     h,SelfX+1
        call    OverSeam
        .el
        lxi     h,CameraY
        mov     a,m
        add     b
        mov     m,a
        lxi     h,TileY
        mov     a,m
        add     b
        mov     m,a
        lxi     h,SelfY+1
        call    OverSeam
        .fi
        .do     CAVERN+THRONE
        .el
        lxi     h,BellY+1
        call    OverSeam
        .fi
        .do     DEPTHS
        call    OpensAgain
        .fi
        call    PeekKeys
        lxi     h,ShotOver
        call    EachShot
        mvi     a,MOSTTHINGS
        lxi     h,Things
NextOver:
        sta     ThingsLeft
        shld    Slot
        mov     a,m
        inx     h
        ora     m
        jz      IsOver
        .do     HALL
        inx     h
        inx     h
        call    OverSeam
        jnc     IsOver
        .el
        lxi     d,THINGY+1-THINGEVENT
        dad     d
        call    OverSeam
        jc      StaysBehind
        dcx     h
        dcx     h
        mov     a,m
        call    OffAcross
        jnc     IsOver
        .fi
; Its place may be on this piece, and he could see it come there. So it waits until he is on one that does not have it.
StaysBehind:
        call    OriginOf
        mov     a,m
        mvi     m,0
        ora     a
        jz      NotAgain
        .do     MANYTHINGS
        call    StayedFlag
        ora     m
        mov     m,a
        .el
        adi     THINGSPLACED
        call    SetFlag
        .fi
NotAgain:
        xra     a
        lhld    Slot
        mov     m,a
        inx     h
        mov     m,a
        lxi     d,THINGBITS-THINGEVENT
        dad     d
        mov     m,a
        inx     h
        inx     h
        mov     m,a              ; the picture
IsOver:
        lhld    Slot
        lxi     d,THINGSIZE
        dad     d
        lda     ThingsLeft
        dcr     a
        jnz     NextOver
        inr     a
        sta     RestWaits        ; 1: in the next frame
        ret
; Carry if column B, row C of the room is in the home whose record is at HL. HL ends at the next record. D and E are kept.
IsAtHome:
        mov     a,b
        sub     m
        inx     h
        cmp     m
        inx     h
        jnc     NotAtHome
        mov     a,c
        sub     m
        inx     h
        cmp     m
        inx     h
        ret
NotAtHome:
        inx     h
        inx     h
        ret
; Carry if the place of the thing whose record is at HL is not on this piece. HL is kept.
OffPiece:
        .do     HALL
        push    b
        lda     MapFrom2
        add     m
        mov     c,a
        lda     MapWidth
        dcr     a
        cmp     c
        pop     b
        ret
        .el
        lda     MapFrom2
        add     m
        add     a
        mov     c,a
        lda     MapHeight
        add     a
        dcr     a
        cmp     c
        rc
        inx     h
        mov     a,m
        dcx     h
        add     a
; Carry if column A, in half tiles, is not on it.
OffAcross:
        rrc
        rrc
        ani     $3f
        mov     c,a
        lda     MapLeft
        cma
        inr     a
        add     c
        mov     c,a
        lda     MapAcross
        dcr     a
        cmp     c
        ret
        .fi
        .el
; HL = the record of this part in Seams, or carry in a stage that is whole: the number of
; its first thing, the first column he can be on, the first he cannot, and how many
; columns are to the left of it in the part to the left, and of the next in this one.
FindSeams:
        lda     Stage
        sui     STAGESEAMS
        cpi     SEAMPARTS
        cmc
        rc
        mov     e,a
        add     a
        add     a
        add     e
        mov     e,a
        mvi     d,0
        lxi     h,Seams
        dad     d
        ret

        .do     CLIFF
WALLENDS .eq  98
WALLBOTTOM .eq  46
FallsOff:
        mvi     a,EVENTFALLS
        jmp     StartEvent
        .fi

CrossSeam:
        lda     ScriptOn         ; an event counts on its things and places
        ora     a
        rnz
        call    FindSeams
        rc
        .do     CLIFF            ; its pieces are one above the other
        lda     TileX            ; at its ends and below it he falls, and that is all that anybody hears of him
        dcr     a
        cpi     WALLENDS-1
        jnc     FallsOff
        lda     TileY
        cpi     WALLBOTTOM       ; only the lowest piece has that one, and the others none that he could stay in
        jnc     FallsOff
        .el
        lda     TileX
        .fi
        inx     h
        cmp     m
        jc      CrossLeft
        inx     h
        cmp     m
        rc
CrossRight:
        inx     h
        inx     h
        xra     a
        sub     m
        lxi     d,$ff01
        jmp     Crosses
CrossLeft:
        inx     h
        inx     h
        mov     a,m
        lxi     d,$00ff
Crosses:
        add     a
        sta     SeamBy
        mov     a,d
        sta     SeamWay
        .do     CHAPTER<6
        lda     Stage
        add     e
        .el
        .do     NEST+RIVER+RUIN+CLIFF       ; they have no star blocks
        .el
        xra     a
        call    SharedStars
        .fi
        lda     SeamWay          ; $ff is to the right, 0 to the left
        cma
        ori     1
        lxi     h,Stage
        add     m
        .fi
        call    LoadStage
        call    FirstOrigin
        .do     CLIFF
        lxi     h,SelfY+1
        call    OverSeam
        lda     SeamBy
        ora     a
        rar
        mov     b,a
        lda     SeamWay
        ani     $80
        ora     b
        lxi     h,CameraY
        mov     b,a
        add     m
        mov     m,a
        lxi     h,TileY
        mov     a,m
        add     b
        mov     m,a
        .el
        lxi     h,SelfX+1
        call    OverSeam
        lda     SeamBy
        mov     b,a
        lxi     h,TileX
        mov     a,m
        add     a
        add     b
        ora     a
        rar
        mov     m,a
        .fi
        .do     CHAPTER>5
        .do     NEST+RIVER+RUIN+CLIFF
        .el
        mvi     a,1
        call    SharedStars
        .fi
        call    PeekKeys
        .fi
        .do     DEEP
        xra     a                ; that is no time that is to be made up for
        sta     Ticks
        .fi
        lxi     h,ShotOver
        call    EachShot
        mvi     a,MOSTTHINGS
        lxi     h,Things
NextOver:
        sta     ThingsLeft
        shld    Slot
        mov     a,m
        inx     h
        ora     m
        jz      IsOver
        inx     h
        inx     h
        .do     CLIFF
        inx     h
        inx     h
        .fi
        call    OverSeam
        jnc     IsOver
        .do     CHAPTER=2
        xchg
        lhld    Slot
        mov     a,m
        cpi     KIND7
        xchg
        jz      BasilStays
        .fi
        .do     NEST
        lhld    Slot
        mov     a,m
        cpi     KIND180
        jz      IsOver           ; she sees that by herself, and comes to him
        .fi
        .do     SHYDOG
; The shy dog, once it runs, is at the end of this part then, on the side where it was: from there he cannot see it. Only the zone's pieces
; with the floor that it runs on have it.
        xchg
        lhld    Slot
        mov     a,m
        cpi     KIND126
        jnz     StaysBehind
        lxi     b,THINGACT
        dad     b
        mov     a,m
        ora     a
        jz      StaysBehind
        lda     Stage
        sui     STAGESAND2
        cpi     3
        jnc     StaysBehind
        lda     SeamWay
        ora     a
        mvi     a,4
        jnz     DogIsHere
        lda     MapWidth
        add     a
        sui     5
DogIsHere:
        stax    d
        jmp     IsOver
StaysBehind:
        .fi
; It stays behind. If its place is on this part it will not be there again before he comes
; through a door, since he could see it come.
        call    OriginOf
        mov     c,m
        lda     ThisOrigin
        cma
        inr     a
        add     c
        .do     EAST
        lxi     h,MapThings
        .el
        lhld    StageThings
        .fi
        cmp     m
        .do     RUIN
        jc      NotAgain
        lhld    Slot
        lxi     d,THINGACT
        dad     d
        mov     a,m
        cpi     HASFALLEN
        jz      NotAgain
        mov     a,c
        .el
        mov     a,c
        jc      NotAgain
        .fi
        ora     a
        cnz     ClearFlag
NotAgain:
        call    OriginOf
        xra     a
        mov     m,a
        lhld    Slot
        mov     m,a
        inx     h
        mov     m,a
        lxi     d,THINGBITS-THINGEVENT
        dad     d
        mov     m,a
        inx     h
        inx     h
        mov     m,a              ; the picture
IsOver:
        lhld    Slot
        lxi     d,THINGSIZE
        dad     d
        lda     ThingsLeft
        dcr     a
        jnz     NextOver
        inr     a
        sta     RestWaits        ; 1: in the next frame
        ret
        .fi
        .do     CHAPTER=2
; There is always one, wherever he is. He cannot see that it comes in from the end.
BasilStays:
        lda     SeamWay
        ora     a
        mvi     m,2
        jnz     IsOver
        lda     MapWidth
        add     a
        sui     4
        mov     m,a
        jmp     IsOver
        .fi
        .do     SANDY+CLINIC+GIANT
; The star blocks that he shot stay away in the next part, too, as far as that has the same columns: 12 to each side of him.
; A = 0 to keep which there are, before the next part is loaded, and 1 to take away those that were gone. See layout.inc for where.
SharedStars:
        mov     b,a
        lda     TileX
        sui     12
        ani     $fe
        ora     b
        mov     b,a              ; bit 0 says which of the two this is
        lxi     h,STARSKEPT
NextShared:
        .do     DEEP             ; the 16 rows around him
        lda     TileY
        ani     $fe
        adi     6
        mov     c,a
        .el
        mvi     c,14
        .fi
NextSharedDown:
        push    h
        .do     DEEP
        lxi     h,MapTop
        mov     a,c
        cmp     m
        cnc     FindTile
        .el
        call    FindTile
        .fi
        jc      NotShared
        mvi     d,0
        mvi     h,/BLOCKS
NextOfFour:
        mov     a,m
        sui     TILESTAR
        cpi     1                ; carry for a star
        mov     a,d
        ral
        mov     d,a
        inr     h
        mov     a,h
        cpi     BLOCKS/256+4
        jnz     NextOfFour
        pop     h
        mov     a,b
        rar
        mov     a,d
        jc      WereThere
        cma
        mov     m,a
        jmp     SharedDone
NotShared:
        pop     h
        mvi     m,0              ; nothing is to go there
        jmp     SharedDone
WereThere:
        ana     m
        cnz     TakeStars
SharedDone:
        inx     h
        dcr     c
        dcr     c
        .do     DEEP
        mov     a,l              ; eight for each column
        sui     #STARSKEPT
        ani     7
        jnz     NextSharedDown
        .el
        jp      NextSharedDown
        .fi
        inr     b
        inr     b
        mov     a,l
        cpi     #STARSKEPT+STARSAROUND
        jnz     NextShared
        ret
; Of the block with column B, its right one, and row C, its upper one, those stars whose bits are in A: bit 0 is the last.
TakeStars:
        inr     c
        call    TakePair
        dcr     c
TakePair:
        call    TakeStar
        dcr     b
        call    TakeStar
        inr     b
        ret
TakeStar:
        rar
        rnc
        push    psw
        push    b
        push    h
        mvi     a,TILEEMPTY
        call    SetTile
        call    PeekKeys         ; there can be a lot of them
        pop     h
        pop     b
        pop     psw
        ret
        .fi

; The new ones, all of them out of sight, come in the next frame: this one is long enough.
SpawnRest:
        .do     NEST             ; when he comes to the lowest hall or from there the things of the other half come, still out of sight
        lda     TileY
        cpi     LOWESTHALL
        sbb     a
        lxi     h,HeWasAbove
        cmp     m
        mov     m,a
        jz      SameHalf
        mvi     a,1
        sta     RestWaits
SameHalf:
        .fi
        lxi     h,RestWaits
        xra     a
        ora     m
        rz
        dcr     m
        rnz
        call    FirstOrigin      ; it goes through the list again
        jmp     SpawnMore

; The place whose high byte is at HL in this part. Carry if it is not on it.
OverSeam:
        lda     SeamBy
        add     m
        mov     m,a
        .do     DEEP+HASPIECES-HALL ; no part is wider than 71, so what is not on it is always beyond its end. A dog may have run off its beginning
        .el
        sbb     a                ; to the right all must go below 0, to the left none beyond 255
        lxi     d,SeamWay
        xchg
        xra     m
        xchg
        stc
        rnz
        .fi
        .do     HASPIECES-HALL
        lda     MapHeight
        .el
        lda     MapWidth
        .fi
        add     a
        dcr     a
        cmp     m
        ret
ShotOver:
        lxi     d,HASPIECES+HASPIECES-HALL-HALL+4 ; its place across, or down
        dad     d
        call    OverSeam
        rnc
        lxi     d,-4-HASPIECES-HASPIECES+HALL+HALL
        dad     d
        lxi     b,SHOTSIZE
        jmp     ClearBytes

; ThisOrigin = the number of the first thing of this stage.
FirstOrigin:
        .do     FIELDS
        mvi     a,FIRSTTAKEN
        .el
        call    FindSeams
        mvi     a,FIRSTTAKEN
        jc      KnowFirst
        add     m
KnowFirst:
        .fi
        sta     ThisOrigin
        ret

; HL = where the number of the thing in Slot is.
OriginOf:
        lhld    Slot
        lxi     d,-Things
        dad     d
        dad     h
        dad     h
        dad     h
        dad     h
        mov     l,h
        mvi     h,0
        lxi     d,Origins
        dad     d
        ret

        .fi
        .do     CHAPTER=3
        .el
; Slot = the first that is free, or carry.
FreeSlot:
        lxi     h,Things
        mvi     b,MOSTTHINGS
        .fi
; Slot = the first that is free among B slots from HL, or carry. B ends as how many are left.
TrySlots:
        lxi     d,THINGSIZE
        inr     b
TrySlot:
        dcr     b
        stc
        rz
        mov     a,m
        inx     h
        ora     m
        dcx     h
        jz      SlotIsFree
        dad     d
        jmp     TrySlot
SlotIsFree:
        shld    Slot
        ret
