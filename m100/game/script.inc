; The original's scripts, as tools/export.py packs them: letters, and commands
; under 32 with their arguments after them. ScriptTick goes on with the running one
; each frame until it has to wait.

; ScriptState: what it waits for. 0 for nothing.
TYPING  .eq     1
KEYWAIT .eq     2
TIMEWAIT .eq    3
ASKING  .eq     4

ASKDELAY .eq    5                ; frames before a question takes an answer
FADETIME .eq    6
FASTTYPE .eq    3                ; letters a frame while a key is held

; Begin event A of this stage. Those under HEADCOUNT are the same in all stages.
StartEvent:
        call    JumpEvent
        sta     ScriptState
        sta     Frozen
        inr     a
        sta     ScriptOn
; Take a message off the panel, if there is one.
CloseMessage:
        lxi     h,Message
        mov     a,m
        ora     a
        rz
        mvi     m,0
        mvi     a,7
        sta     TalkInk
        jmp     PanelStatus

; Go on with event A instead. Gives A = 0.
JumpEvent:
        lhld    StageEvents
        sui     HEADCOUNT
        jnc     FindEvent
        adi     HEADCOUNT
        lxi     h,HeadEvents
FindEvent:
        mov     e,a
        mvi     d,0
        dad     d
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        xchg
        shld    TextAt
        xra     a
        sta     WaitingCount     ; he can die in the middle of a word
        ret

ScriptTick:
        lxi     h,Blink
        inr     m
        lda     ScriptState
        ora     a
        jz      RunScript
        dcr     a
        jz      TypeLetters
        dcr     a
        jz      AwaitKey
        lxi     h,ScriptCount
        dcr     a
        jz      AwaitTime

; Yes or no: left and right change the answer, the key to jump gives it.
        mov     a,m
        ora     a
        jz      TakeAnswer
        dcr     m
        ret
TakeAnswer:
        lda     Pressed
        ani     LEFT+RIGHT
        jz      SameAnswer
        ani     RIGHT
        sta     Answer
        mvi     a,SND1
        call    ShowAnswer
SameAnswer:
        lda     Pressed
        ani     JUMP
        rz
        call    KeyTaken
        lda     CursorLine       ; the answers go away again
        mov     c,a
        call    GoToLine
        mvi     b,WIDE
        call    ClearCells
        call    NextArgument
        mov     b,a
        lda     Answer
        ora     a
        mov     a,b
        cnz     JumpEvent
        jmp     GoOn

AwaitTime:
        dcr     m
        rnz
        jmp     GoOn

; A fresh press goes on. Until then a mark blinks where the text ended.
AwaitKey:
        lda     Pressed
        ani     JUMP+FIRE
        jnz     KeyCame
        lda     Blink
        ani     8
        mvi     a,95             ; _
        jnz     ShowMark
        mvi     a,32
ShowMark:
        lxi     h,CursorLeft
        inr     m
        dcr     m
        rz
        lhld    CursorAt
        jmp     SetCell
KeyCame:
        call    KeyTaken
        mvi     a,32
        call    ShowMark
        call    FreshLine
        jmp     GoOn

; The key that goes on here does nothing else.
KeyTaken:
        xra     a
        sta     Pressed
        ret

TypeLetters:
        mvi     b,1
        lda     NoControl
        ora     a
        jz      TypeNext
        lda     Keys
        ani     JUMP+FIRE
        jz      TypeNext
        mvi     b,FASTTYPE
TypeNext:
        lhld    WordAt
        mov     a,m
        cpi     33
        jc      WordTyped
        inx     h
        shld    WordAt
        call    PrintLetter
        mvi     a,SND2
        jmp     Typed
WordTyped:
        cpi     32
        jnz     TextEnds
        push    b
        call    PrintSpace
        call    StartWord
        pop     b
Typed:
        dcr     b
        jnz     TypeNext
        ret
TextEnds:
        call    UnreadCode

GoOn:
        xra     a
        sta     ScriptState
; Do what comes next, until something waits.
RunScript:
        call    NextCode
        cpi     32
        jnc     StartText
        call    DoCommand
        lda     ScriptOn
        ora     a
        rz
        lda     ScriptState
        ora     a
        jz      RunScript
        ret
StartText:
        call    UnreadCode
        mvi     a,TYPING
        sta     ScriptState
StartWord:
        call    ReadWord
        call    FitWord
        lxi     h,Word
        shld    WordAt
        ret

; NextCode gives code A again.
UnreadCode:
        lxi     h,WaitingCount
        mov     e,m
        inr     m
        mvi     d,0
        lxi     h,Waiting
        dad     d
        mov     m,a
        ret

; A = the next argument of a command. Keeps BC and DE.
NextArgument:
        lhld    TextAt
        mov     a,m
        inx     h
        shld    TextAt
        ret

; Go to the start of a line, unless there already.
FreshLine:
        lda     CursorLeft
        cpi     WIDE
        rz
        jmp     NewLine

ShowAnswer:
        lda     CursorLine
        mov     c,a
        lda     Answer
        ora     a
        lxi     h,YesText
        jz      PanelText
        lxi     h,NoText
        jmp     PanelText
        .do     CHAPTER=1        ; those of chapter 2 are in tools/corridor.py
YesText .az     " [Yes]  No "
NoText  .az     "  Yes  [No]"
        .fi

DoCommand:
        lxi     h,Commands
        jmp     DoEntry
DoRare:
        lxi     h,RareCommands
DoEntry:
        mov     e,a
        mvi     d,0
        dad     d
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        xchg
        pchl
; In the order of COMMANDS in tools/export.py.
Commands:
        .dw     OnEND,OnCLR,OnNOD,CloseMessage,OnKEY,OnPRI,OnFAO,OnFAI
        .dw     DoNothing,FreshLine,OnHMC,OnSMC,OnWAI,OnFLJ,OnFLON,OnFLOFF
        .do     CHAPTER=4        ; four are not used, see WITHOUT in tools/grasstown.py
        .dw     OnEVE,OnYNJ,OnTRA,OnCNP,OnANP,OnDNP,0,0
        .dw     OnSOU,0,OnMYD,OnMYB,0,OnDO,OnSAY
        .el
        .do     UNDEAD
        .dw     OnEVE,OnYNJ,0,OnCNP,OnANP,OnDNP
        .el
        .dw     OnEVE,OnYNJ,OnTRA,OnCNP,OnANP,OnDNP
        .fi
        .do     THRONE
        .dw     OnCMP,0
        .el
        .do     HASBLADE
        .do     MASKED+PIGNONS
        .dw     0,OnMOV
        .el
        .do     NEST+RUIN+LAKE-PIGNONS
        .dw     OnCMP,0
        .el
        .do     CORE
        .dw     OnCMP,OnMOV
        .el
        .dw     0,0
        .fi
        .fi
        .fi
        .el
        .do     CHAPTER=5
        .dw     0
        .el
        .dw     OnCMP
        .fi
        .dw     OnMOV
        .fi
        .fi
        .do     UNDEAD+FALLING+HELL
        .dw     OnSOU,OnQUA,OnMYD,OnMYB,OnFON,OnDO,OnSAY
        .el
        .do     CLIFF+THRONE
        .dw     OnSOU,0,OnMYD,OnMYB,OnFON,OnDO,OnSAY
        .el
        .do     OUTER
        .dw     OnSOU,0,OnMYD,OnMYB,0,OnDO,OnSAY
        .el
        .dw     OnSOU,OnQUA,OnMYD,OnMYB,OnFON,OnDO,OnSAY
        .fi
        .fi
        .fi
        .fi
; In the order of DO there.
RareCommands:
        .do     CHAPTER=4
        .dw     OnMLON,OnLION,OnAMON,OnBSL,SaveGame,OnINI,OnLDP
        .dw     OnESC,OnCHAPTER,OnDNA,OnAEPLUS,OnNXT
        .el
        .do     CHAPTER=5
        .dw     OnMLON,OnLION,OnAMON,OnFOM,SaveGame,OnINI,OnLDP
        .dw     OnESC,OnCHAPTER,OnMM0,OnAEPLUS,OnNCJ,OnMNP
        .el
        .do     CHAPTER=8
        .dw     OnMLON,OnLION,OnAMON,OnFOM,SaveGame,OnINI,OnLDP
        .dw     OnESC,OnCHAPTER,OnMM0,OnDNA,OnAEPLUS
        .el
        .do     CHAPTER>5
        .do     VILLAGE
        .dw     OnMLON,OnLION,SaveGame,OnINI,OnLDP
        .dw     OnESC,OnCHAPTER,OnAEPLUS,OnMNP,OnNXT,OnTAM
        .el
        .do     RUIN
        .dw     OnMLON,OnLION,OnAMON,SaveGame,OnINI,OnLDP
        .dw     OnESC,OnCHAPTER,OnAEPLUS,OnNXT
        .el
        .do     CLIFF
        .dw     OnLION,SaveGame,OnINI,OnLDP,OnESC,OnCHAPTER,OnAEPLUS,OnTAM
        .el
        .do     THRONE
        .do     DEPTHS
        .dw     OnMLON,OnLION,OnAMON,OnFOM,OnINI,OnLDP,OnESC,OnCHAPTER,OnDNA,OnNXT,OnZAM
        .el
        .do     BALLOS           ; and part E, which asks for a few of them
        .dw     OnMLON,OnLION,OnFOM,OnINI,OnLDP,OnESC,OnCHAPTER,OnNXT,OnWAS
        .el
        .do     ORB
        .dw     OnMLON,OnLION,OnFOM,OnINI,OnLDP,OnESC,OnCHAPTER,OnNXT
        .el
        .do     HELL
        .dw     OnMLON,OnLION,OnFOM,OnINI,OnLDP,OnESC,OnCHAPTER,OnNXT,OnZAM
        .el
        .do     UNDEAD           ; the others are never asked for
        .dw     0,OnLION,0,0,OnINI,OnLDP,OnESC,OnCHAPTER,0,OnMNP,OnNXT
        .el
        .dw     OnMLON,OnLION,OnFOM,SaveGame,OnINI,OnLDP,OnESC,OnCHAPTER,OnAEPLUS
        .do     FALLING          ; it ends its chapter
        .el
        .dw     OnNXT
        .fi
        .dw     OnWAS
        .fi
        .fi
        .fi
        .fi
        .fi
        .el
        .do     FIELDS
        .dw     OnMLON,OnLION,SaveGame,OnINI,OnLDP,OnESC,OnCHAPTER,OnAEPLUS
        .do     PIGNONS          ; it ends its chapter
        .el
        .do     MANYTHINGS       ; and so does this
        .dw     OnZAM
        .el
        .dw     OnNXT
        .fi
        .fi
        .el
        .dw     OnMLON,OnLION,OnFOM,SaveGame,OnINI,OnLDP
        .dw     OnESC,OnCHAPTER,OnMM0,OnAEPLUS
        .do     CORE
        .dw     OnMNP,OnNXT
        .el
        .do     RIVER
        .dw     OnNCJ,OnWAS
        .el
        .do     CHAPTER<11       ; that one ends its chapter
        .dw     OnNXT
        .fi
        .dw     OnTAM
        .fi
        .fi
        .fi
        .fi
        .fi
        .fi
        .fi
        .el
        .dw     OnMLON,OnLION,OnAMON,OnFOM,OnBSL,SaveGame,OnINI,OnLDP
        .dw     OnESC,OnCHAPTER
        .do     CHAPTER>1
        .dw     OnMM0,OnDNA,OnAEPLUS
        .fi
        .do     CHAPTER>2
        .dw     OnNCJ,OnMNP,OnNXT
        .fi
        .fi
        .fi
        .fi
        .fi
        .do     ASKSTAPE
        .do     CHAPTER=2
        .el
        .dw     OnPUT            ; see tape.inc
        .fi
        .dw     OnTAPE+TAPEPLACE-TapeFile
        .fi

OnEND:
        xra     a
        sta     ScriptOn
        sta     NoControl
        sta     Frozen
        sta     Inspecting
        jmp     CloseMessage
; A new page, and who says what is on it.
OnSAY:
        lxi     h,WHOLINE*WIDE+Panel
        mvi     b,WIDE
        call    ClearCells
        call    NextArgument
        mov     e,a
        mvi     d,0
        lxi     h,WhoNames
        dad     d
        call    SpeakerColor
        mvi     c,WHOLINE
        call    PanelText
OnCLR:
        call    PanelClear
        mvi     c,TEXTLINE
        call    GoToLine
        mvi     a,1
        sta     Message
DoNothing:
        ret
OnNOD:
        mvi     a,KEYWAIT
        sta     ScriptState
        ret
OnKEY:
        xra     a
        jmp     TakeControl
OnPRI:
        mvi     a,1
TakeControl:
        sta     Frozen
        mvi     a,1
        sta     NoControl
        ret
OnFAO:
        mvi     a,1
        sta     Faded
        mvi     a,FADETIME
        jmp     WaitFrames
OnFAI:
        xra     a
        sta     Faded
        .do     CHAPTER>1        ; until it is light he can move, but starts nothing
        mvi     a,FADETIME
        jmp     WaitFrames
        .el
        ret
        .fi
OnHMC:
        mvi     a,1
        sta     Hidden
        ret
OnSMC:
        xra     a
        sta     Hidden
        ret
        .do     RIVER+THRONE
; Until he stands.
        .do     UNDEAD+DEPTHS
        .el
OnWAS:
        lda     Touching
        ani     FLOOR
        rnz
        lhld    TextAt
        dcx     h
        dcx     h
        shld    TextAt
        mvi     a,1
        jmp     WaitFrames
        .fi
        .fi
OnWAI:
        call    NextArgument
WaitFrames:
        sta     ScriptCount
        mvi     a,TIMEWAIT
        sta     ScriptState
        ret
OnFLJ:
        call    NextArgument
        call    TestFlag
        push    psw
        call    NextArgument
        mov     b,a
        pop     psw
        mov     a,b
        rz
        jmp     JumpEvent
OnFLON:
        call    NextArgument
SetFlag:
        call    FindFlag
        ora     m
        mov     m,a
        ret
OnFLOFF:
        call    NextArgument
ClearFlag:
        call    FindFlag
        cma
        ana     m
        mov     m,a
        ret
OnEVE:
        call    NextArgument
        jmp     JumpEvent
OnYNJ:
        xra     a
        sta     Answer
        mvi     a,ASKDELAY
        sta     ScriptCount
        mvi     a,ASKING
        sta     ScriptState
        mvi     a,SND5
        call    FreshLine
        jmp     ShowAnswer
; Stage, event there, column, row.
        .do     UNDEAD
        .el
OnTRA:
        call    NextArgument
        push    psw
        call    NextArgument
        push    psw
        call    NextArgument
        mov     b,a
        call    NextArgument
        mov     c,a
        pop     h
        pop     psw
        push    h
        call    EnterStage
        pop     psw
        jmp     StartEvent
        .fi
        .do     DEPTHS
; Column of the whole hall, row, tile. What closes is never far from him, but what opens may be on the other piece, and stays open.
OnCMP:
        call    NextArgument
        mov     b,a
        call    NextArgument
        mov     c,a
        call    NextArgument
        mov     e,a
        mvi     d,0
        lxi     h,TileAttributes
        dad     d
        push    psw
        mov     a,m
        rrc
        jnc     StaysOpen
        pop     psw
        jmp     SetsInHall
StaysOpen:
        pop     psw
        jmp     OpensInHall
        .fi
        .do     HASBLADE         ; nobody there says where to go, nor changes the map
        .do     MASKED+PIGNONS           ; but behind one of the hideout's doors is the other
OnMOV:
        call    NextArgument
        mov     b,a
        call    NextArgument
        mov     c,a
        jmp     PutPlayer
        .fi
        .do     WITHHER+RUIN+LAKE-PIGNONS+THRONE ; but for the button in the nest's first piece, the Core's room, the Sisters' and the jail
        .do     DEPTHS
        .el
; Column, row, tile.
OnCMP:
        call    NextArgument
        mov     b,a
        call    NextArgument
        mov     c,a
        call    NextArgument
        jmp     SetTile
        .fi
        .do     CORE
OnMOV:
        call    NextArgument
        mov     b,a
        call    NextArgument
        mov     c,a
        jmp     PutPlayer
        .fi
        .fi
        .el
        .do     CHAPTER>5
; Those of the Sand Zone count columns from its left end, as all its pieces have the same events. MapFrom2 is what brings half tiles
; from the left of this piece to where things have theirs, so half of it is how far that is.
NextPlace:
        call    NextArgument
        mov     b,a
        lda     MapFrom2
        ora     a
        rar
        add     b
        ani     $7f
        mov     b,a
        call    NextArgument
        mov     c,a
        ret
; Column, row, tile.
OnCMP:
        call    NextPlace
        call    NextArgument
        jmp     SetTile
OnMOV:
        call    NextPlace
        jmp     PutPlayer
        .fi
        .fi
        .do     CHAPTER>5
        .el
        .do     EAST
        .el
; Column, row, tile.
OnCMP:
        call    NextArgument
        mov     b,a
        call    NextArgument
        mov     c,a
        call    NextArgument
        jmp     SetTile
        .fi
        .fi
        .do     CHAPTER=4+OUTER
        .el
        .do     CHAPTER>5
        .el
OnMOV:
        call    NextArgument
        mov     b,a
        call    NextArgument
        mov     c,a
        jmp     PutPlayer
        .fi
OnQUA:
        call    NextArgument
        sta     Shake
        ret
        .fi
        .do     UNDEAD+FALLING+HELL
OnQUA:
        call    NextArgument
        sta     Shake
        ret
        .fi
; 0 is left and 2 is right.
OnMYD:
        call    NextArgument
MayTurn:
        xri     2
        sta     Facing
        lxi     h,0
        shld    PlayerXM
        xra     a
        sta     Inspecting
        ret
; The same, and he hops back.
OnMYB:
        .do     EAST
        call    NextArgument
        ora     a
        jp      HopsFrom
        ani     $7f              ; away from somebody, who has just turned to him
        sta     WantedThing
        lxi     h,FacesMe
        call    EachWanted
        lda     NewLook
HopsFrom:
        call    MayTurn
        .el
        call    OnMYD
        .fi
        lxi     h,-$200
        shld    PlayerYM
        lda     Facing
        ora     a
        jz      HopBack
        lxi     h,$200
HopBack:
        shld    PlayerXM
        ret
OnDO:
        call    NextArgument
        jmp     DoRare
        .do     CHAPTER=1
OnMLON:
        lxi     h,MaxLife
        mov     a,m
        adi     3
        mov     m,a
        lda     Life
        adi     3
        jmp     SetLife
; The Polar Star.
OnAMON:
        lxi     h,1
        shld    GunLevel         ; and GunEnergy
        ret
        .el
        .do     MANYTHINGS+HELL
; All weapons are as they were at first.
OnZAM:
        lxi     h,GunLevel
        call    FirstLevel
        lxi     h,ShellLevel
        call    FirstLevel
        lxi     h,FireLevel
        call    FirstLevel
        lxi     h,BladeLevel
        call    FirstLevel
        jmp     StatusChanged
FirstLevel:
        mov     a,m
        ora     a
        rz
        mvi     m,1
        inx     h
        mvi     m,0              ; its energy
        ret
        .fi
        .do     UNDEAD
        .el
; So much more life.
OnMLON:
        call    NextArgument
        mov     b,a
        lxi     h,MaxLife
        add     m
        mov     m,a
        lda     Life
        add     b
        jmp     SetLife
        .fi
        .do     CHAPTER=2
; The Missile Launcher, and so many missiles.
OnAMON:
        lxi     h,1
        shld    ShellLevel       ; and ShellEnergy
        call    NextArgument
        sta     MostShells
        .el
        .do     EAST
        .do     CHAPTER<6+RUIN+DEPTHS
; The Missile Launcher, or room for more missiles if he has it.
OnAMON:
        call    NextArgument
        mov     b,a
        .do     CHAPTER=5
; Or, with no missiles, the Fireball. It is the last after the gun in his hand, and the next after the launcher.
        lxi     h,FireLevel
        ora     a
        lda     Armed
        jz      NextOrLast
        lda     MostShells
        ora     a
        jnz     HasLauncher
        lda     Armed
        xri     2                ; the launcher is the last after the Fireball, and the next after the gun
NextOrLast:
        ora     a
        jz      LauncherGoesHere
        lxi     h,ShellLevel
        .el
        lxi     h,MostShells
        mov     a,m
        ora     a
        jnz     HasLauncher
        lxi     h,ShellLevel
        lda     Armed
        ora     a
        jz      LauncherGoesHere
        lxi     h,FireLevel      ; it is the last after the Fireball in his hand
        .fi
LauncherGoesHere:
        mvi     m,1
        inx     h
        mvi     m,0              ; its energy
HasLauncher:
        lxi     h,MostShells
        call    AddMissiles
        lxi     h,Shells
AddMissiles:
        mov     a,m
        add     b
        mov     m,a
        jmp     StatusChanged
        .fi
        .el
; The Fireball. Then his missiles are not counted anew.
OnAMON:
        lxi     h,FireLevel
        lda     Armed
        ora     a
        jz      BallsGoHere
        lxi     h,ShellLevel     ; it is the next after the launcher in his hand
BallsGoHere:
        mvi     m,1
        inx     h
        mvi     m,0              ; its energy
        call    NextArgument
        jmp     StatusChanged
        .fi
        .fi
        .do     CHAPTER=8
; King's Blade. Its place in the row is after the Fireball, see missile.inc.
OnAMON:
        lxi     h,1
        shld    BladeLevel       ; and BladeEnergy
        jmp     NextArgument
        .fi
        .do     UNDEAD+DEPTHS
        .el
; As many as he can carry.
OnAEPLUS:
        .do     CHAPTER>5
        lxi     h,Rounds
        mov     a,m
        ora     a
        jz      NoRounds
        mvi     m,FULLROUNDS
NoRounds:
        .fi
        lda     MostShells
        sta     Shells
        jmp     StatusChanged
        .fi
        .do     CHAPTER=4+OUTER
        .el
; He stops.
OnMM0:
        lxi     h,0
        shld    PlayerXM
        ret
        .fi
        .do     VANISH
; All of this kind go away for good.
OnDNA:
        call    NextArgument
        mov     c,a
AllGo:
        lxi     h,Things
        shld    Slot
        mvi     b,MOSTTHINGS
AnyMore:
        lhld    Slot
        mov     a,m
        cmp     c
        jnz     NotOfThese
        push    b
        call    LoadMe
        call    RemoveMe
        call    StoreMe
        pop     b
NotOfThese:
        call    NextSlot
        dcr     b
        jnz     AnyMore
        ret
        .fi
        .fi
        .do     EAST
FacesMe:
        >WHICHWAY
        xri     FACESRIGHT
        rrc
        rrc
        rrc
        sta     NewLook
        ret
        .fi
        .do     WEST+RIVER
; Is there one of this kind? Then another event.
OnNCJ:
        call    NextArgument
        mov     c,a
        call    NextArgument
        sta     NewLook
        lxi     h,Things
        lxi     d,THINGSIZE
        mvi     b,MOSTTHINGS
IsOneThere:
        mov     a,m
        cmp     c
        lda     NewLook
        jz      JumpEvent
        dad     d
        dcr     b
        jnz     IsOneThere
        ret
        .fi
        .do     WEST+CORE+VILLAGE+UNDEAD
; The things with an event go to a column and a row.
OnMNP:
        call    NextArgument
        sta     WantedThing
        call    NextArgument
        add     a                ; in half tiles
        sta     NewLook
        call    NextArgument
        add     a
        sta     NewRow
        lxi     h,PlaceMe
        jmp     EachWanted
PlaceMe:
        lxi     h,0
        lda     NewLook
        mov     h,a
        shld    MyX
        lda     NewRow
        mov     h,a
        shld    MyY
        ret
        .fi
OnLION:
        lda     MaxLife
SetLife:
        sta     Life
StatusChanged:
        lda     Message
        ora     a
        rnz
        jmp     PanelNumbers

; What happens to the things with an event. The second argument says how.
OnCNP:
        lxi     b,ChangeMe
        jmp     TwoArguments
OnANP:
        lxi     b,DirectMe
TwoArguments:
        call    NextArgument
        sta     WantedThing
        call    NextArgument
        sta     NewLook
        jmp     TellWanted
OnDNP:
        lxi     b,RemoveMe
        jmp     OneArgument
        .do     CHAPTER=4+OUTER-CLIFF-THRONE
        .el
; The view follows a thing, or him again.
OnFON:
        lxi     b,WatchMe
        .fi
OneArgument:
        call    NextArgument
        sta     WantedThing
TellWanted:
        mov     h,b
        mov     l,c
        jmp     EachWanted
        .do     CHAPTER=4+OUTER-THRONE
        .el
        .do     UNDEAD
        .el
OnFOM:
        lxi     h,0
        shld    Watched
        ret
        .fi
        .fi

; Its argument counts those that the exporter found, in order.
OnSOU:
        call    NextArgument
        lxi     h,ScriptSounds
        mov     e,a
        mvi     d,0
        dad     d
        mov     a,m
        ret
ScriptSounds:
        .do     CHAPTER=1
        .db     SND11,SND16,SND20,SND22,SND26,SND45
        .el
        .do     CHAPTER=2
        .db     SND11,SND20,SND22,SND23,SND43
        .el
        .do     CHAPTER=3
        .db     SND11,SND20,SND22,SND23,SND72
        .el
        .do     CHAPTER=4
        .db     SND11,SND20,SND22,SND43
        .el
        .do     CHAPTER=5
        .db     SND11,SND20,SND22,SND23,SND43,SND44,SND72
        .el
        .do     CHAPTER=6
        .db     SND4,SND11,SND20,SND22,SND70,SND105
        .el
        .do     GIANT
        .db     SND11,SND20,SND22,SND23,SND29,SND72
        .el
        .do     NEST
        .db     SND11,SND20,SND43,SND44,SND71
        .el
        .do     CORE+VILLAGE+CLIFF
        .db     SND11,SND20,SND22
        .el
        .do     RUIN
        .db     SND11,SND12,SND20,SND22
        .el
        .do     FIELDS
        .do     THRONE
        .do     UNDEAD
        .db     SND20
        .el
        .do     KINGS
        .db     SND12,SND20
        .el
        .do     FALLING
        .db     SND20,SND35,SND101
        .el
        .do     DESCENT
        .db     SND20,SND22,SND43
        .el
        .do     DEPTHS
        .db     SND12,SND20,SND22
        .el
        .do     BALLOS-FILM
        .db     SND11,SND20
        .el
        .do     ORB+FILM
        .db     SND20
        .el
        .db     SND11,SND12,SND20
        .fi
        .fi
        .fi
        .fi
        .fi
        .fi
        .fi
        .el
        .db     SND11,SND20,SND22,SND70
        .fi
        .el
        .do     MAZE
        .db     SND11,SND20,SND22,SND43,SND44
        .el
        .db     SND11,SND20,SND22,SND105
        .fi
        .fi
        .fi
        .fi
        .fi
        .fi
        .fi
        .fi
        .fi
        .fi
        .fi
        .fi
        .do     CHAPTER>5
        .el
OnBSL:                           ; the panel shows his life by itself
        ret
        .fi
OnINI:
        call    OnEND
        jmp     NewGame
OnLDP:
        call    OnEND
        jmp     LoadGame
        .do     RIVER            ; it is in tape.inc, where there is room
        .el
OnESC:
        call    OnEND
        jmp     ShowTitle
        .fi
; What the next chapter goes on from.
OnCHAPTER:
        lxi     d,ChapterDone
        mvi     b,0
        jmp     WriteRecord
        .do     CHAPTER=5
        .el
        .do     CHAPTER>2
        .do     CHAPTER=8+NEST+RIVER+CLIFF+PIGNONS+MANYTHINGS+FALLING ; they end a chapter
        .el
; The next tape. BASIC finds the line that loads and starts it among the keys that wait. This comes
; after a page that he has read, two calls below GameLoop.
KEYSWAITING .eq $ffaa            ; how many, then two bytes for each
OnNXT:
        pop     h
        pop     h
        jmp     Exit
        .do     FIELDS-CAVERN-THRONE
        .el
        .fi
        .do     CHAPTER=3
        .fi
        .do     CHAPTER=4
        .fi
        .do     CHAPTER=6
        .fi
        .do     CHAPTER=7
        .fi
        .do     CHAPTER=9
        .fi
        .do     GIANT
        .fi
        .do     CORE
        .fi
        .do     VILLAGE
        .fi
        .do     RUIN
        .fi
        .do     CHAPTER=20
        .fi
        .do     CHAPTER=22
        .fi
        .do     CHAPTER=23
        .fi
        .do     CHAPTER=24
        .fi
        .do     DESCENT
        .fi
        .do     DEPTHS
        .fi
        .do     BALLOS-FILM
        .fi
        .do     ORB
        .fi
        .db     13
        .do     FIELDS-CAVERN-THRONE    ; see ActTrigger
        .el
        .fi
        .fi
        .fi
        .fi
