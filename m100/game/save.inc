; Saves lie at fixed places that nothing else uses, so that another build of the program,
; or the next chapter, finds them. docs/SAVE-FORMAT.md describes them. The two saves take
; turns: one that is cut off or damaged leaves the other.
        .do     CHAPTER<3        ; another meaning of the bytes needs another mark
SAVEMARK .eq    $c1
SLOTSIZE .eq    32
        .el
SAVEMARK .eq    $c0+CHAPTER
SLOTSIZE .eq    40
        .fi
        .do     CHAPTER=2
SaveA   .eq     BLOCKS+$460
        .el
        .do     CHAPTER&1=0
SaveA   .eq     BLOCKS+$478      ; the parts of chapters 3 and 4 take turns at two places
        .el
SaveA   .eq     BLOCKS+$400
        .fi
        .fi
SaveB   .eq     SaveA+SLOTSIZE
        .do     CHAPTER=22       ; after the saves of this one is what chapter 9 left, which he can begin from again
ChapterDone .eq BLOCKS+$400
        .el
        .do     CHAPTER=23       ; it saves nothing, and leaves alone what all before it left: these are the only 40 bytes that nobody needs
ChapterDone .eq BLOCKS+$428
        .el
        .do     CHAPTER=24       ; nor does this. Part A of chapter 9 left its record here, which part A of this one has read
ChapterDone .eq BLOCKS+$4c8
        .el
ChapterDone .eq SaveB+SLOTSIZE
        .fi
        .fi
        .fi
        .do     CHAPTER=2
; What chapter 1 left. Its record has the first 16 bytes of ours.
Before  .eq     BLOCKS+$440
BEFORESIZE .eq  16
        .fi
        .do     CHAPTER=3
; What chapter 2 left. Its record has fewer bytes of flags than ours, and no Fireball.
Before  .eq     BLOCKS+$4a0
BEFOREMARK .eq  $c1
BEFORESIZE .eq  24
BEFOREFLAGS .eq 7
        .fi
        .do     CHAPTER=4
; What part A left, a record like ours.
Before  .eq     BLOCKS+$450
BEFOREMARK .eq  $c3
BEFORESIZE .eq  32               ; SAVESIZE, see main.asm
        .fi
        .do     CHAPTER=5
; What part B left.
Before  .eq     BLOCKS+$4c8
BEFOREMARK .eq  $c4
BEFORESIZE .eq  32
        .fi
        .do     CHAPTER=6
; What part C of chapter 3 left. From here on there is another list of flags, and three bytes more.
Before  .eq     BLOCKS+$450
BEFOREMARK .eq  $c5
BEFORESIZE .eq  32
BEFOREFLAGS .eq 13
        .fi
        .do     CHAPTER=7
; What part A left, a record like ours.
Before  .eq     BLOCKS+$4c8
BEFOREMARK .eq  $c6
BEFORESIZE .eq  34               ; SAVESIZE, see main.asm
        .fi
        .do     CHAPTER=8
; What part B left.
Before  .eq     BLOCKS+$450
BEFOREMARK .eq  $c7
BEFORESIZE .eq  34
        .fi
        .do     CHAPTER=9
; What chapter 4 left. The Labyrinth has a list of flags of its own again.
Before  .eq     BLOCKS+$4c8
BEFOREMARK .eq  $c8
BEFORESIZE .eq  34
BEFOREFLAGS .eq 12
        .fi
        .do     GIANT
; What part A left.
Before  .eq     BLOCKS+$450
BEFOREMARK .eq  $c9
BEFORESIZE .eq  34
        .fi
        .do     NEST
; What part B left.
Before  .eq     BLOCKS+$4c8
BEFOREMARK .eq  $ca
BEFORESIZE .eq  34
        .fi
        .do     CORE
; What chapter 5 left. There is a list of flags of its own again.
Before  .eq     BLOCKS+$450
BEFOREMARK .eq  $cb
BEFORESIZE .eq  34
BEFOREFLAGS .eq 12
        .fi
        .do     RIVER
; What part A left.
Before  .eq     BLOCKS+$4c8
BEFOREMARK .eq  $cc
BEFORESIZE .eq  34
        .fi
        .do     VILLAGE
; What chapter 6 left. There is a list of flags of its own again.
Before  .eq     BLOCKS+$450
BEFOREMARK .eq  $cd
BEFORESIZE .eq  34
BEFOREFLAGS .eq 12
        .fi
        .do     RUIN
; What part A left.
Before  .eq     BLOCKS+$4c8
BEFOREMARK .eq  $ce
BEFORESIZE .eq  34
        .fi
        .do     CLIFF
; What part B left.
Before  .eq     BLOCKS+$450
BEFOREMARK .eq  $cf
BEFORESIZE .eq  34
        .fi
        .do     CHAPTER=17
; What chapter 7 left. There is a list of flags of its own again.
Before  .eq     BLOCKS+$4c8
BEFOREMARK .eq  $d0
BEFORESIZE .eq  34
BEFOREFLAGS .eq 12
        .fi
        .do     CHAPTER=18
; What part A left.
Before  .eq     BLOCKS+$450
BEFOREMARK .eq  $d1
BEFORESIZE .eq  34
        .fi
        .do     PIGNONS
; What part B left.
Before  .eq     BLOCKS+$4c8
BEFOREMARK .eq  $d2
BEFORESIZE .eq  34
        .fi
        .do     CHAPTER=20
; What chapter 8 left.
Before  .eq     BLOCKS+$450
BEFOREMARK .eq  $d3
BEFORESIZE .eq  34
        .fi
        .do     CHAPTER=21
; What part A left.
Before  .eq     BLOCKS+$4c8
BEFOREMARK .eq  $d4
BEFORESIZE .eq  34
        .fi
        .do     CHAPTER=23
; What part A left.
Before  .eq     BLOCKS+$400
BEFOREMARK .eq  $d6
BEFORESIZE .eq  34
        .fi
        .do     CHAPTER=24
; What part B left.
Before  .eq     BLOCKS+$428
BEFOREMARK .eq  $d7
BEFORESIZE .eq  34
        .fi
        .do     CHAPTER=25
; What part C left.
Before  .eq     BLOCKS+$4c8
BEFOREMARK .eq  $d8
BEFORESIZE .eq  34
        .fi
        .do     DESCENT
; What chapter 10 left. There is a list of flags of its own again.
Before  .eq     BLOCKS+$450
BEFOREMARK .eq  $d9
BEFORESIZE .eq  34
BEFOREFLAGS .eq 12
        .fi
        .do     DEPTHS
; What part A left.
Before  .eq     BLOCKS+$4c8
BEFOREMARK .eq  $da
BEFORESIZE .eq  36               ; with the clock
        .fi
        .do     FILM
; What part D left.
Before  .eq     BLOCKS+$450
BEFOREMARK .eq  $dd
BEFORESIZE .eq  36
        .fi
        .do     BALLOS-FILM
; What part B left.
Before  .eq     BLOCKS+$450
BEFOREMARK .eq  $db
BEFORESIZE .eq  36
        .fi
        .do     ORB
; What part C left.
Before  .eq     BLOCKS+$4c8
BEFOREMARK .eq  $dc
BEFORESIZE .eq  36
        .fi
        .do     CHAPTER=22
; What the first part of chapter 9 left, and the second.
Before  .eq     BLOCKS+$4c8
BEFOREMARK .eq  $d4
Before2 .eq     BLOCKS+$450
BEFOREMARK2 .eq $d5
BEFORESIZE .eq  34
        .fi

        .do     UNDEAD+HELL
        .el
SaveGame:
        call    FindSave
        lxi     d,SaveA
        mvi     b,0
        jc      WriteRecord
        inx     h                ; the turn after the newest, over the other
        mov     b,m
        inr     b
        mov     a,l
        cpi     #SaveA+1
        jnz     WriteRecord
        lxi     d,SaveB
        .fi
; Make a record at DE, for turn B.
WriteRecord:
        push    d
        xra     a                ; it is none until it is whole
        stax    d
        inx     d
        mov     a,b
        stax    d
        inx     d
        lxi     h,Saved
        mvi     b,SAVESIZE
        call    CopyBytes
        pop     h
        push    h
        call    SumRecord
        mov     m,b
        inx     h
        mov     m,c
        pop     h
        mvi     m,SAVEMARK
        ret

; HL = the newer save. CY if there is none.
FindSave:
        .do     KINGS+UNDEAD+HELL ; there is no place to save, and its own record is where another part has a save
        stc
        ret
        .fi
        lxi     h,SaveA
        call    CheckRecord
        jc      OnlySaveB
        lxi     h,SaveB
        call    CheckRecord
        lxi     h,SaveA
        cmc
        rnc
        lda     SaveB+1          ; both. Their turns are one apart
        mov     b,a
        lda     SaveA+1
        sub     b
        ora     a
        rp
OnlySaveB:
        lxi     h,SaveB
; CY if there is no good record at HL. Keeps HL.
CheckRecord:
        .do     CHAPTER>1
        .do     CHAPTER>2
        lxi     d,SAVESIZE+1*256+SAVEMARK
        .el
        mvi     d,SAVESIZE+1
        .fi
; The same for a record of another size, D-1, and from chapter 3 on with the mark E.
CheckSize:
        .fi
        mov     a,m
        .do     CHAPTER>2
        cmp     e
        .el
        cpi     SAVEMARK
        .fi
        stc
        rnz
        push    h
        .do     CHAPTER=1
        call    SumRecord
        .el
        call    SumBytes
        .fi
        mov     a,m
        cmp     b
        jnz     BadRecord
        inx     h
        mov     a,m
        cmp     c
BadRecord:
        pop     h
        rz
        stc
        ret

; B = the sum of the record at HL without its mark, C = the sum of all the sums on the
; way, which also sees two bytes that changed places. HL goes to where they are kept.
SumRecord:
        .do     CHAPTER=1
        lxi     b,0
        mvi     d,SAVESIZE+1
        .el
        mvi     d,SAVESIZE+1
SumBytes:
        lxi     b,0
        .fi
SumByte:
        inx     h
        mov     a,m
        add     b
        mov     b,a
        add     c
        mov     c,a
        dcr     d
        jnz     SumByte
        inx     h
        ret

; Go on from the newer save, or begin a new game if there is none.
LoadGame:
        call    FindSave
        jc      NewGame
        inx     h
        inx     h
        lxi     d,Saved
        mvi     b,SAVESIZE
        call    CopyBytes
        call    StartAfresh
        lhld    OffsetX
        push    h
        lhld    OffsetY
        push    h
        lda     TileX
        mov     b,a
        lda     TileY
        mov     c,a
        lda     Stage
        call    EnterStage
        pop     h
        shld    OffsetY
        pop     h
        shld    OffsetX
        call    PlaceSelf
        jmp     JumpCamera

; The title: a picture in the view, and what there is to choose in the panel.
CHOICELINE .eq  1                ; and the next two
KEYSLINE .eq    4
ShowTitle:
        mvi     a,1
        sta     AtTitle          ; the picture is still to come
        lxi     h,Panel
        mvi     b,PanelEnd-Panel
        call    ClearCells
        lxi     h,ChapterText
        mvi     c,PLACELINE
        call    PanelText
        lxi     h,KeysText
        mvi     c,KEYSLINE
        call    PanelText
        lxi     h,NewText
        mvi     c,CHOICELINE+1
        call    PanelText
        lxi     h,LeaveText
        mvi     c,CHOICELINE+2
        call    PanelText
        call    FindSave         ; without a save there is only the new game
        lxi     h,CHOICELINE+2*256+CHOICELINE+1
        jc      StartChoice
        lxi     h,ContinueText
        mvi     c,CHOICELINE
        call    PanelText
        lxi     h,CHOICELINE+2*256+CHOICELINE
        jmp     StartChoice

TitleTick:
        lxi     h,AtTitle
        dcr     m
        jnz     TitleShown
        .do     CHAPTER>1
        lda     TitleThere
        ora     a
        jz      TitleShown
        .fi
        lxi     h,TitlePicture
        lxi     d,Frame
        call    Unpack
        call    TitleColors
        call    SendChanged
TitleShown:
        mvi     a,2
        sta     AtTitle
        call    MoveChoice
        lda     Pressed
        ani     JUMP
        rz
        lda     Chosen
        sui     CHOICELINE
        jz      LoadGame
        dcr     a
        jz      NewGame
        pop     h                ; not back to the game
        jmp     Exit

; Those of chapter 2 are in tools/corridor.py, and packed.
        .do     CHAPTER=1
ChapterText .az "Chapter 1"
ContinueText .az "  Continue"
NewText .az     "  New game"
LeaveText .az   "  Quit"
KeysText .az    "Arrow: walk/stop M: map Z: jump C: hop X: fire P: items, pause, quit Down: talk, open, read"
        .fi
