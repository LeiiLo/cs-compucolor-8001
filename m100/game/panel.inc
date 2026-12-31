; The panel beside the view: a line, and 8 lines of 23 letters in the ROM's font.
; Panel holds the letters. Bit 7 marks those not yet drawn.
WIDE    .eq     23
HIGH    .eq     8
FONT    .eq     $7711            ; five columns for each letter, from the space on
LASTTICK .eq    15               ; nothing more is drawn from this tick of a frame on
        .do     CHAPTER>1
        .do     FILM
ATLEAST .eq     24               ; the names go by so fast
        .el
ATLEAST .eq     8                ; but so many letters always
        .fi
        .fi
PLACELINE .eq   0
WHOLINE .eq     1                ; who is talking
LIFELINE .eq    2
GUNLINE .eq     3                ; and the next
        .do     CHAPTER=1
AIRLINE .eq     5
        .el
SHELLLINE .eq   5
AIRLINE .eq     6                ; as BOSSLINE: Igor is not in water
        .fi
TEXTLINE .eq    2                ; messages and the pause list begin here

EmptyPanel:
        lxi     h,Panel
        lxi     b,32*256+PanelEnd-Panel
EmptyCell:
        mov     m,b
        inx     h
        dcr     c
        jnz     EmptyCell
        mvi     m,$ff            ; UpdatePanel's search ends here
        ret

; Draw the line on an empty LCD, and all letters when there is time.
RedrawPanel:
        lxi     h,Panel
RedrawCell:
        mov     a,m
        cpi     32
        jz      BlankCell
        ori     $80
        mov     m,a
BlankCell:
        inx     h
        mov     a,l
        cpi     #PanelEnd
        jnz     RedrawCell
        mvi     a,1
        sta     PanelChanged
        lxi     h,BARAT          ; the line: the left half of each cell
        lxi     d,159
        mvi     c,16
BarRow: mvi     m,$0f
        inx     h
        mvi     m,PLOTTED
        dad     d
        dcr     c
        jnz     BarRow
        ret

; Draw changed letters while the frame has time left, but at least one, or ATLEAST.
UpdatePanel:
        lda     PanelChanged
        ora     a
        rz
        .do     CAVERN+THRONE+SWIFTRIVER-FILM      ; while pictures are left out, only every second time
        lda     Behind
        ora     a
        jz      PanelNow
        lda     FrameCount
        rrc
        .do     ORB              ; then the things have no turn
        rnc
        .el
        rc
        .fi
PanelNow:
        .fi
        .do     CHAPTER>1
        mvi     c,ATLEAST-1
        .fi
        lxi     h,Panel
FindChanged:
        mvi     a,$7f
NextCell:
        cmp     m
        inx     h
        jnc     NextCell
        mov     a,l
        cpi     #PanelEnd+1
        jz      PanelDone
        dcx     h
        mov     a,m
        ani     $7f
        mov     m,a
        push    h
        .do     CHAPTER>1
        push    b
        call    DrawCell
        pop     b
        pop     h
        inx     h
        dcr     c
        jp      FindChanged
        .el
        call    DrawCell
        pop     h
        inx     h
        .fi
        lda     Ticks
        cpi     LASTTICK
        jc      FindChanged
        ret
PanelDone:
        xra     a
        sta     PanelChanged
        ret

; Draw letter A at the place on the screen of the cell at HL.
DrawCell:
        push    psw
        mov     a,l
        sui     #Panel
        mvi     b,$ff
FindLine:
        inr     b
        sui     WIDE
        jnc     FindLine
        adi     WIDE
        add     a
        mov     c,a              ; twice the column
        lda     Message          ; its colour: what is said is in the speaker's, what is listed
        ora     a                ; (the pause, the title) is white, and the rest goes by the line
        lda     TalkInk
        jnz     Words
        lda     Paused
        lxi     h,AtTitle
        ora     m
        jz      ItsOwn
        mvi     a,7
Words:  mov     h,a
        mov     a,b
        cpi     TEXTLINE
        mov     a,h
        jnc     HaveInk
ItsOwn: mov     e,b
        mvi     d,0
        lxi     h,LineColors
        dad     d
        mov     a,m
HaveInk:
        sta     CurColor
        mov     a,b
        add     a
        mov     e,a
        mvi     d,0
        lxi     h,PanelRows
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        mov     l,c
        mvi     h,0
        dad     d
        pop     psw
        mov     m,a
        inx     h
        lda     CurColor
        mov     m,a
        ret
; Rows 4, 6, ... 18 of the screen, from column 53.
PanelRows:
        .dw     SCREEN+746,SCREEN+1066,SCREEN+1386,SCREEN+1706,SCREEN+2026,SCREEN+2346,SCREEN+2666,SCREEN+2986

; Clear all lines but the place.
PanelClear:
        lxi     h,TEXTLINE*WIDE+Panel
        mvi     b,HIGH-TEXTLINE*WIDE
; Clear B cells from HL on.
ClearCells:
        mvi     a,32
        call    SetCell
        inx     h
        dcr     b
        jnz     ClearCells
        ret

; Put letter A in the cell at HL, to be drawn if another was there. Bit 7 of A does
; not matter. Keeps BC, DE and HL.
SetCell:
        xra     m
        ani     $7f
        rz
        xra     m
        ori     $80
        mov     m,a
        sta     PanelChanged
        ret

; Go to the next line. At the bottom, the lines from TEXTLINE on move up.
NewLine:
        lda     CursorLine
        inr     a
        mov     c,a
        cpi     HIGH
        jc      GoToLine
        lxi     h,TEXTLINE*WIDE+Panel
        lxi     d,TEXTLINE+1*WIDE+Panel
        mvi     b,HIGH-TEXTLINE-1*WIDE
ScrollCell:
        ldax    d
        call    SetCell
        inx     d
        inx     h
        dcr     b
        jnz     ScrollCell
        mvi     b,WIDE
        call    ClearCells
        mvi     c,HIGH-1

; Go to the start of line C.
GoToLine:
        mov     a,c
        sta     CursorLine
        lxi     h,Panel
        lxi     d,WIDE
        inr     c
FindCursor:
        dcr     c
        jz      CursorFound
        dad     d
        jmp     FindCursor
CursorFound:
        shld    CursorAt
        mov     a,e
        sta     CursorLeft
        ret

; Print the coded text at HL from line C on, up to its first command, which comes
; back in A. A word that does not fit goes to the next line.
PanelText:
        push    h
        call    GoToLine
        pop     h
; The same, where the last text ended. A script that is being read keeps its place.
PrintText:
        .do     CHAPTER=1
        xchg
        lhld    TextAt
        push    h
        lhld    Waiting
        push    h
        lhld    Waiting+2
        push    h
        lhld    Waiting+4        ; with WaitingCount
        push    h
        xchg
        shld    TextAt
        xra     a
        sta     WaitingCount
        call    PrintWords
        pop     h
        shld    Waiting+4
        pop     h
        shld    Waiting+2
        pop     h
        shld    Waiting
        pop     h
        shld    TextAt
        ret
        .el
        xchg
        lhld    TextAt
        push    h
        xchg
        shld    TextAt
        lxi     h,Waiting
        mvi     b,WAITWORDS
KeepWaiting:
        mov     e,m
        inx     h
        mov     d,m
        inx     h
        push    d
        dcr     b
        jnz     KeepWaiting
        xra     a
        sta     WaitingCount
        call    PrintWords
        .do     FILM
        lhld    TextAt
        shld    TextEnded
        .fi
        lxi     h,WAITWORDS*2+Waiting
        mvi     b,WAITWORDS
GiveWaiting:
        pop     d
        dcx     h
        mov     m,d
        dcx     h
        mov     m,e
        dcr     b
        jnz     GiveWaiting
        pop     h
        shld    TextAt
        ret
        .fi
PrintWords:
        call    ReadWord
        call    FitWord
        lxi     h,Word
PrintWord:
        mov     a,m
        cpi     33
        jc      WordPrinted
        push    h
        call    PrintLetter
        pop     h
        inx     h
        jmp     PrintWord
WordPrinted:
        cpi     32
        rnz
        call    PrintSpace
        jmp     PrintWords

; Print a space, but not at the end of a line.
PrintSpace:
        lda     CursorLeft
        ora     a
        rz
        mvi     a,32
; Print letter A. Keeps BC and DE.
PrintLetter:
        lhld    CursorAt
        call    SetCell
        inx     h
        shld    CursorAt
        lxi     h,CursorLeft
        dcr     m
        ret

; Print A as a decimal number.
PrintNumber:
        mvi     c,0
CountTens:
        cpi     10
        jc      LastDigit
        sui     10
        inr     c
        jmp     CountTens
LastDigit:
        push    psw
        mov     a,c
        ora     a
        cnz     PrintNumber
        pop     psw
        adi     48
        jmp     PrintLetter

; Go to the next line if a word of C letters does not fit on this one.
FitWord:
        lda     CursorLeft
        cmp     c
        jc      NewLine
        ret

; Unpack the next word into Word, with the space or command that ends it.
; C = its letters.
ReadWord:
        lxi     h,Word
ReadLetter:
        push    h
        call    NextCode
        pop     h
        mov     m,a
        inx     h
        cpi     33
        jnc     ReadLetter
        mov     a,l
        sui     #Word+1
        mov     c,a
        ret

; A = the next code of the text at TextAt: a letter, or a command under 32. Codes
; from DIGRAMS on stand for two others. The second of them waits in Waiting.
NextCode:
        lxi     h,WaitingCount
        mov     a,m
        ora     a
        jz      FreshCode
        dcr     m
        mov     e,m
        mvi     d,0
        lxi     h,Waiting
        dad     d
        mov     a,m
        jmp     UnpackCode
FreshCode:
        lhld    TextAt
        mov     a,m
        inx     h
        shld    TextAt
UnpackCode:
        cpi     DIGRAMS
        rc
        sui     DIGRAMS
        mov     l,a
        mvi     h,0
        dad     h
        lxi     d,DigramTable
        dad     d
        mov     b,m
        inx     h
        mov     c,m
        lxi     h,WaitingCount
        mov     e,m
        inr     m
        mvi     d,0
        lxi     h,Waiting
        dad     d
        mov     m,c
        mov     a,b
        jmp     UnpackCode

; Show the place, his life, and the rest of what matters in play.
PanelStatus:
        .do     FILM             ; not while the names go by
        mvi     a,1
        sta     Message
        lda     RollOn
        ora     a
        rnz
        sta     Message
        .fi
        .do     HELL
        lxi     h,0
        shld    ClockShown
        .fi
        mvi     a,$ff
        sta     BossShown
        lxi     h,Panel
        mvi     b,PanelEnd-Panel
        call    ClearCells
        lhld    StageName
        mvi     c,PLACELINE
        call    PanelText
        lxi     h,LifeText
        mvi     c,LIFELINE
        call    PanelText
        .do     FILM
        .el
        lda     GunLevel
        ora     a
        jz      PanelNumbers
        lxi     h,GunText
        .do     CHAPTER>1
        lda     Armed
        ora     a
        .do     CHAPTER>5
        jnz     NotTheGun
        lda     Rounds
        ora     a
        .do     OUTER
        jnz     NamesMachine
        call    HasSpur
        jz      NameGun          ; HL = GunText
        lxi     h,SpurText
        jmp     NameGun
NamesMachine:
        .el
        jz      NameGun
        .fi
        lxi     h,RoundsText
        mvi     c,SHELLLINE
        call    PanelText
        lxi     h,MachineText
        jmp     NameGun
NotTheGun:
        .el
        jz      NameGun
        .fi
        .do     CHAPTER>2
        .do     HASPIECES
        cpi     3
        jnz     NotTheFourth
        call    HasNemesis
        lxi     h,BladeText
        jz      NameGun
        lxi     h,NemesisText
        jmp     NameGun
NotTheFourth:
        .el
        .do     HASBLADE
        lxi     h,BladeText
        cpi     3
        jz      NameGun
        .fi
        .fi
        lxi     h,FireText
        .do     MAZE
        call    HasSnake
        jz      IsFireball
        lxi     h,SnakeText
IsFireball:
        lda     Armed
        .fi
        dcr     a
        jnz     NameGun
        .fi
        lxi     h,ShellsText
        mvi     c,SHELLLINE
        call    PanelText
        lxi     h,LauncherText
NameGun:
        .fi
        mvi     c,GUNLINE
        call    PanelText
        lxi     h,EnergyText
        mvi     c,GUNLINE+1
        call    PanelText
        .fi

; Show his life, and the level and energy of the gun, after their names.
PanelNumbers:
        lxi     h,LIFELINE*WIDE+Panel+5
        shld    CursorAt
        .do     HELL-FILM        ; what is no other letter is not drawn anew: see PadCells
        .el
        mvi     b,WIDE-5
        call    ClearCells
        .fi
        lda     Life
        lxi     h,MaxLife
        call    PrintShare
        mvi     a,32
        call    PrintLetter
        .do     CHAPTER>4        ; as many bytes and cycles as before, so that the keys in playthrough.txt still fit
        lhld    Life             ; and MaxLife
        .do     CHAPTER>5
FewerStars:                      ; one for every two, or four
        .fi
        mov     a,h
        cpi     13               ; more do not fit on the line
        mov     a,l
        jc      StarForEach
        .do     CHAPTER>5
        inr     a
        rar                      ; there is no carry
        mov     l,a
        mov     a,h
        ora     a
        rar
        mov     h,a
        jmp     FewerStars
        .el
        nop
        inr     a                ; one for every two
        rar                      ; there is no carry
        .fi
StarForEach:
        cpi     13               ; nor do more than 12 of these. He has 26 life at most
        aci     0
        mov     c,a
        .el
        lda     Life
        .do     CHAPTER>1
        mov     c,a
        lda     MaxLife
        cpi     13               ; more do not fit on the line
        mov     a,c
        jc      StarForEach
        inr     a                ; one for every two
        ora     a
        rar
        .do     CHAPTER=4
        cpi     13               ; nor do more of these
        jc      StarForEach
        mvi     a,12
        .fi
StarForEach:
        .fi
        mov     c,a
        inr     c
        .fi
LifeStar:
        dcr     c
        jz      ShowGun
        mvi     a,42             ; *
        call    PrintLetter
        jmp     LifeStar
ShowGun:
        .do     HELL-FILM
        mvi     c,#LIFELINE+1*WIDE+Panel
        call    PadCells
        .fi
        .do     FILM
        ret
        .el
        lda     GunLevel
        ora     a
        rz
        lxi     h,GUNLINE*WIDE+Panel+18
        .do     CHAPTER>1
        mov     b,a
        lda     Armed
        ora     a
        mov     a,b
        jz      LevelPlace
        dcx     h                ; the launcher's name is shorter
        dcx     h
LevelPlace:
        .fi
        .do     CHAPTER>5
        mov     b,a
        call    HisMachine
        mov     a,b
        jz      ShorterName
        inx     h
ShorterName:
        .fi
        .do     OUTER
        mov     b,a
        call    HasSpur
        mov     a,b
        jz      NoSpurHere
        lxi     h,GUNLINE*WIDE+Panel+12
NoSpurHere:
        .fi
        .do     HASBLADE
        mov     b,a
        lda     Armed
        .do     MAZE
        cpi     2
        jnz     NoSnakeHere
        call    HasSnake
        mvi     a,2
        jz      NoSnakeHere
        inr     a                ; its name is as short as the Blade's
NoSnakeHere:
        .fi
        cpi     3
        mov     a,b
        jnz     NotShortest
        dcx     h
        .do     HASPIECES
        lda     Armed
        cpi     3
        jnz     TwoShorter
        call    HasNemesis
        mov     a,b
        jnz     NotShortest
TwoShorter:
        mov     a,b
        .fi
        dcx     h
        dcx     h
NotShortest:
        .fi
        shld    CursorAt
        call    PrintNumber
        .do     CHAPTER>5
        call    HisMachine
        cnz     ShowRounds
        .fi
        .do     CHAPTER>1
        lda     Armed
        .do     CHAPTER>2
        dcr     a
        cz      ShowShells
        .el
        ora     a
        cnz     ShowShells
        .fi
        .fi
        lxi     h,GUNLINE+1*WIDE+Panel+7
        shld    CursorAt
        .do     HELL-FILM
        .el
        .do     OUTER
        mvi     b,7
        .el
        mvi     b,5
        .fi
        call    ClearCells
        .fi
        lda     GunLevel
        call    EnergyNeed
        lxi     h,EnergyHeld
        mov     m,a
        lda     GunEnergy
        .fi
        .do     HELL-FILM
        call    PrintShare
        mvi     c,#GUNLINE+1*WIDE+Panel+14
; Blanks from where the last letter ended up to the cell whose place ends in C. Wiped first and written then, a line was drawn anew letter
; for letter whenever he shot, and the lines below it waited.
PadCells:
        lhld    CursorAt
PadMore:
        mov     a,l
        cmp     c
        rnc
        mvi     a,32
        call    SetCell
        inx     h
        jmp     PadMore
        .fi

; Print A, a slash and the number at HL.
PrintShare:
        push    h
        call    PrintNumber
        mvi     a,47             ; /
        call    PrintLetter
        pop     h
        mov     a,m
        jmp     PrintNumber

        .do     FILM
        .el
        .do     CHAPTER>1
ShowShells:
        .do     CHAPTER>5
        lda     Shells
        lxi     h,MostShells
ShowStock:
        .do     HELL-FILM
        xchg
        lxi     h,SHELLLINE*WIDE+Panel+9
        shld    CursorAt
        xchg
        call    PrintShare
        mvi     c,#SHELLLINE*WIDE+Panel+16
        jmp     PadCells
        .el
        push    h
        push    psw
        lxi     h,SHELLLINE*WIDE+Panel+9
        shld    CursorAt
        mvi     b,7
        call    ClearCells
        pop     psw
        pop     h
        jmp     PrintShare
        .fi
        .el
        lxi     h,SHELLLINE*WIDE+Panel+9
        shld    CursorAt
        mvi     b,5
        call    ClearCells
        lda     Shells
        lxi     h,MostShells
        jmp     PrintShare
        .fi
        .fi
        .fi

        .do     AIRLESS
        .el
; Show a tenth of the air that is left, while he is in water.
ShowAir:
        lda     Wet
        .do     CHAPTER>1        ; it is $ff until he has made a step
        cpi     INWATER
        mvi     b,$ff
        jnz     AirCounted
        .el
        ora     a
        mvi     b,$ff
        jz      AirCounted
        .fi
        lhld    Air
        mvi     b,0
        lxi     d,-160
CountAir:
        dad     d
        jnc     CountedAir
        mov     a,b
        adi     16
        mov     b,a
        jmp     CountAir
CountedAir:
        mov     a,l
        adi     160
CountTenAir:
        sui     10
        jc      AirCounted
        inr     b
        jmp     CountTenAir
AirCounted:
        lxi     h,AirShown
        mov     a,b
        cmp     m
        rz
        mov     m,a
        push    psw
        lxi     h,AIRLINE*WIDE+Panel
        mvi     b,8
        call    ClearCells
        pop     psw
        cpi     $ff
        rz
        push    psw
        lxi     h,AirText
        mvi     c,AIRLINE
        call    PanelText
        pop     psw
        jmp     PrintNumber

        .fi
        .do     HELL
; What the 290 Counter counts, in minutes and seconds. ClockShown = the count from which on that is not what stands there.
CLOCKLINE .eq   7
ShowClock:
        lhld    ClockShown
        xchg
        lhld    Clock
        mov     a,l
        sub     e
        mov     a,h
        sbb     d
        rc
        mvi     a,FLAGITEM22
        call    TestFlag
        rz
        lhld    Clock
        lxi     d,-600
        lxi     b,$ffff
CountMinute:
        inr     b
        dad     d
        jc      CountMinute
        lxi     d,600
        dad     d
        lxi     d,-10
CountSecond:
        inr     c
        dad     d
        jc      CountSecond
        xra     a
        sub     l                ; the tenths until the next
        mov     e,a
        mvi     d,0
        lhld    Clock
        dad     d
        shld    ClockShown
        push    b
        lxi     h,TimeText
        mvi     c,CLOCKLINE
        call    PanelText
        pop     b
        push    b
        mov     a,b
        call    PrintNumber
        mvi     a,58             ; :
        call    PrintLetter
        pop     b
        mov     a,c
        push    psw
        cpi     10
        mvi     a,48
        cc      PrintLetter
        pop     psw
        jmp     PrintNumber
TimeText .az    "Time "
        .fi
; While the game stands still the panel lists what he carries. What it showed, and what is
; being said, is kept in Frame, which each picture fills anew.
StartPause:
        mvi     a,1
        sta     Paused
        lxi     h,Panel
        lxi     d,Frame
        mvi     b,PanelKept-Panel
        call    CopyBytes
        .do     CHAPTER>1
        lxi     h,Word
        mvi     b,WIDE+1
        call    CopyBytes
        .fi
        .do     CHAPTER<3
        call    PanelClear
        lxi     h,PausedText
        mvi     c,TEXTLINE
        call    PanelText
        mvi     c,0
NextItem:
        push    b
        mov     a,c
        .do     CHAPTER=1
        adi     FLAGITEM1
        .el
        adi     FLAGITEM2        ; there is room for three: not Arthur's Key, but the ID Card
        cpi     FLAGITEM2+2
        jnz     KnowsItem
        mvi     a,FLAGITEM7
KnowsItem:
        .fi
        call    TestFlag
        pop     b
        jz      ItemDone
        push    b
        call    NewLine
        call    PrintSpace
        pop     b
        push    b
        mov     l,c
        mvi     h,0
        dad     h
        lxi     d,ItemNames
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        xchg
        call    PrintText
        pop     b
        mov     a,c
        .do     CHAPTER=1
        dcr     a
        .el
        ora     a
        .fi
        push    b
        lxi     h,MapKeyText
        cz      PrintText
        pop     b
ItemDone:
        inr     c
        mov     a,c
        cpi     3
        jnz     NextItem
        .el
        lxi     h,Panel
        mvi     b,HIGH*WIDE
        call    ClearCells
        .do     HASBLADE
        call    MayDrink         ; then the list takes the title's line, and leaves one for a third choice
        mvi     c,0
        jz      ListHasTitle
        call    GoToLine
        jmp     ListItems
ListHasTitle:
        .fi
        lxi     h,PausedText
        mvi     c,0
        call    PanelText
        call    NewLine
ListItems:
        lxi     h,ItemList       ; for each a flag and its name with a comma, then 0
NextItem:
        mov     a,m
        inx     h
        ora     a
        jz      ItemsListed
        push    h
        call    TestFlag
        pop     h
        push    h
        jz      NotCarried
        lda     CursorLeft
        cpi     WIDE
        cnz     PrintSpace
        pop     h
        push    h
        call    PrintText
NotCarried:
        pop     h
PastItem:
        mov     a,m
        inx     h
        ora     a
        jnz     PastItem
        jmp     NextItem
ItemsListed:
        .do     MAZE
        lda     CursorLeft       ; he may have nothing
        cpi     WIDE
        jz      NothingListed
        .fi
        lhld    CursorAt
        dcx     h
        mvi     a,46             ; no comma after the last, but a full stop
        call    SetCell
        .do     MAZE
NothingListed:
        .fi
        .fi
        lxi     h,GoOnText
        mvi     c,HIGH-2
        call    PanelText
        lxi     h,QuitText
        mvi     c,HIGH-1
        call    PanelText
        .do     HASBLADE
        call    MayDrink
        lxi     h,HIGH-1*256+HIGH-2
        jz      StartChoice
        lxi     h,DrinkText
        mvi     c,HIGH-3
        call    PanelText
        lxi     h,HIGH-1*256+HIGH-3
        mvi     a,HIGH-2
        jmp     StartChoiceAt
; NZ if he has the Life Pot and nobody is speaking.
MayDrink:
        lda     ScriptOn
        dcr     a
        rz
        mvi     a,FLAGITEM15
        jmp     TestFlag
Drinks:
        call    EndPause
        mvi     a,EVENTDRINK
        jmp     StartEvent
        .el
        lxi     h,HIGH-1*256+HIGH-2
        .fi

; Let him choose between the lines L to H, and mark the first.
StartChoice:
        .do     HASBLADE
        mov     a,l
StartChoiceAt:                   ; and A is the one marked at first
        shld    FirstChoice
        .el
        shld    FirstChoice      ; and LastChoice
        mov     a,l
        .fi
        sta     Chosen
        mvi     a,62             ; >
; Put A before the chosen line.
MarkChoice:
        push    psw
        lda     Chosen
        mov     c,a
        call    GoToLine
        pop     psw
        jmp     SetCell
; Up and Down move the mark, and go round.
MoveChoice:
        lda     Pressed
        ani     UP+DOWN
        rz
        push    psw
        mvi     a,32
        call    MarkChoice
        pop     psw
        lhld    FirstChoice
        ani     UP
        lda     Chosen
        jnz     ChooseAbove
        inr     a
        cmp     h
        jz      ChoiceMoved
        jc      ChoiceMoved
        mov     a,l
        jmp     ChoiceMoved
ChooseAbove:
        dcr     a
        cmp     l
        jnc     ChoiceMoved
        mov     a,h
ChoiceMoved:
        sta     Chosen
        mvi     a,62
        jmp     MarkChoice

EndPause:
        xra     a
        sta     Paused
        lxi     h,Panel
        lxi     d,Frame
        mvi     b,PanelEnd-Panel
PutBack:
        ldax    d
        call    SetCell
        inx     d
        inx     h
        dcr     b
        jnz     PutBack
        lxi     h,PanelChanged+1-Panel+Frame
        lxi     d,PanelChanged+1
        mvi     b,PanelKept-PanelChanged-1
        .do     CHAPTER>1
        call    CopyBytes
        lxi     d,Word
        mvi     b,WIDE+1
        .fi
        jmp     CopyBytes

        .do     CHAPTER=1        ; those of chapter 2 are in tools/corridor.py
LifeText .az    "Life "
        .do     DRY
        .el
AirText .az     "Air "
        .fi
GunText .az     "Polar Star, level "
EnergyText .az  "Energy "
PausedText .az  "Paused"
GoOnText .az    "  Go on"
QuitText .az    "  Quit without saving"
MapKeyText .az  ": press W"
        .fi

; NZ if flag A is set.
TestFlag:
        call    FindFlag
        ana     m
        ret
        .do     MANYTHINGS
; The same for whether the thing with number A stayed behind at a seam. Their bits come after those of what is taken.
StayedFlag:
        call    FindFlag
        lxi     b,THINGSPLACED+7/8
        dad     b
        ret
        .fi
; HL = the byte with flag A, A = its bit there.
FindFlag:
        mov     c,a
        ani     7
        mov     b,a
        mov     a,c
        rrc
        rrc
        rrc
        ani     $1f
        .do     CHAPTER=5+NEST+RUIN+FIELDS-UNDEAD-ORB-FILM ; there are so many things that their numbers follow those of the flags at once
        cpi     FIRSTTAKEN/8
        jc      IsAFlag
        adi     FIRSTTAKEN/-8+Taken-Flags
IsAFlag:
        .fi
        mov     e,a
        mvi     d,0
        lxi     h,Flags
        dad     d
        mvi     a,1
        inr     b
FlagBit:
        dcr     b
        rz
        add     a
        jmp     FlagBit
