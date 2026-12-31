; Cave Story for the TRS-80 Model 100. cave1.asm, cave2.asm, cave3a.asm and so on include this, each with its
; own CHAPTER. What only one of them needs stands between .do CHAPTER=n and .fi
LOAD    .eq     $9000            ; the 8001 with 25 lines: its screen ends at $8fff
TOP     .eq     $fff0
BLOCKS  .eq     $fb00            ; four pages, see map.inc
        .do     CHAPTER=5        ; what asks for the next tape is somewhere else when it runs, see MovesTape
TAPEPLACE .eq   BLOCKS+$3a9
        .el
TAPEPLACE .eq   0
TapeFile .eq    0
        .fi
        .do     CHAPTER>3        ; chapter 3's program has three parts: the second and the third have the east of Grasstown,
EAST    .eq     1
        .el
EAST    .eq     0
        .fi
        .do     CHAPTER>8        ; the Labyrinth, which is chapter 5: 9 to 11, and what comes after it
MAZE    .eq     1
        .el
MAZE    .eq     0
        .fi
        .do     CHAPTER=9        ; the Camp and the clinic, and the blocks on the way there
CLINIC  .eq     1
        .el
CLINIC  .eq     0
        .fi
        .do     CHAPTER=10       ; Monster X
GIANT   .eq     1
        .el
GIANT   .eq     0
        .fi
        .do     CHAPTER=11       ; the monsters' nest, with Curly at his side
NEST    .eq     1
        .el
NEST    .eq     0
        .fi
        .do     CHAPTER=12       ; the Core, and Curly at his side there, too
CORE    .eq     1
        .el
CORE    .eq     0
        .fi
        .do     CHAPTER=13       ; the Waterway, and Ironhead
RIVER   .eq     1
        .el
RIVER   .eq     0
        .fi
; A comparison that is true counts as -1: with +VILLAGE behind it CHAPTER>2 is false for 14, and CHAPTER=1 true.
        .do     CHAPTER=14       ; Mimiga Village without anybody, its cave and its graveyard
VILLAGE .eq     1
        .el
VILLAGE .eq     0
        .fi
        .do     CHAPTER=15       ; the ruined Egg Corridor, and the Sisters
RUIN    .eq     1
        .el
RUIN    .eq     0
        .fi
        .do     CHAPTER=16       ; the Outer Wall, in pieces one above the other
CLIFF   .eq     1
        .el
CLIFF   .eq     0
        .fi
        .do     CHAPTER>16       ; the Plantation, chapter 8, in pieces above and beside one another
FIELDS  .eq     1
        .el
FIELDS  .eq     0
        .fi
HASPIECES .eq   CLIFF+FIELDS
        .do     CHAPTER>13       ; chapter 7: 14 to 16
OUTER   .eq     1
        .el
OUTER   .eq     0
        .fi
WITHHER .eq     NEST+CORE
        .do     CHAPTER=19       ; the fields are empty, and Ma Pignon is in the Storage
PIGNONS .eq     1
        .el
PIGNONS .eq     0
        .fi
        .do     CHAPTER=18       ; Momorin has taken the Booster, and the way to the lake is shut
MASKED  .eq     1
        .el
MASKED  .eq     0
        .fi
        .do     CHAPTER>21       ; the Balcony and the throne: chapter 10
THRONE  .eq     1
        .el
THRONE  .eq     0
        .fi
        .do     CHAPTER=23       ; its part B, the King's Table
KINGS   .eq     1
        .el
KINGS   .eq     0
        .fi
        .do     CHAPTER=24       ; its part C, Black Space
UNDEAD  .eq     1
        .el
UNDEAD  .eq     0
        .fi
        .do     CHAPTER=25       ; its part D, the falling island and the end
FALLING .eq     1
        .el
FALLING .eq     0
        .fi
        .do     CHAPTER>25       ; the Sanctuary: chapter 11, 26 to 30
HELL    .eq     1
        .el
HELL    .eq     0
        .fi
        .do     CHAPTER=26       ; its part A, the first two floors, with Curly on his back
DESCENT .eq     1
        .el
DESCENT .eq     0
        .fi
        .do     CHAPTER=27       ; its part B, the third floor and the Heavy Press
DEPTHS  .eq     1
        .el
DEPTHS  .eq     0
        .fi
        .do     CHAPTER=30       ; its part E: the walls close in, and the names go by
FILM    .eq     1
        .el
FILM    .eq     0
        .fi
        .do     CHAPTER=28+FILM  ; its part C: the passage, the Statue Chamber, the corridor, and Ballos as a man. The end leaves out what it does
BALLOS  .eq     1
        .el
BALLOS  .eq     0
        .fi
        .do     CHAPTER=29       ; its part D: Ballos as a ball, with a ring of eyes, and over the spikes
ORB     .eq     1
        .el
ORB     .eq     0
        .fi
SWIFTRIVER .eq  RIVER            ; the faster ways of this one
SWIFTDEPTHS .eq DEPTHS
; Programs in which so much goes on at once that each cycle counts: Ironhead, the Undead Core, and the last chapter up to Ballos. (The ball has its own ways.)
        .do     UNDEAD+DESCENT+SWIFTDEPTHS
BRISK   .eq     1
        .el
        .do     SWIFTRIVER
BRISK   .eq     1
        .el
        .do     CHAPTER=28
BRISK   .eq     1
        .el
BRISK   .eq     0
        .fi
        .fi
        .fi
HALL    .eq     DESCENT+DEPTHS   ; a room of 160 columns, in pieces that count theirs from their own first: see seam.inc
        .do     CHAPTER>19+THRONE ; the rocket and the Last Cave. True is -1
CAVERN  .eq     1
        .el
CAVERN  .eq     0
        .fi
HIGHROOM .eq    CAVERN+HALL   ; a shaft of so many rows that some tables have no room beside them
        .do     CHAPTER=20       ; its part A, with the rocket
SHAFTED .eq     1
        .el
SHAFTED .eq     0
        .fi
        .do     CHAPTER=21       ; its part B has so many things that what stays behind at a seam is no flag by number, see StayedFlag
MANYTHINGS .eq  1
        .el
MANYTHINGS .eq  0
        .fi
HASBOOST .eq    GIANT+WITHHER+RIVER+OUTER-MASKED
        .do     MAZE
TWICELIFE .eq   1-NEST-OUTER+DEPTHS+BALLOS+ORB ; somebody has twice as much life as a byte can hold
        .el
TWICELIFE .eq   CHAPTER&1-1
        .fi
        .do     CHAPTER>5        ; the Sand Zone
SANDY   .eq     1-MAZE
        .el
SANDY   .eq     0
        .fi
        .do     CHAPTER>1        ; are there rooms in parts? See seam.inc
DIVIDED .eq     1-MAZE+NEST+RIVER+RUIN+HASPIECES-UNDEAD-ORB-FILM ; Black Space is one room, and so is where Ballos is a ball
        .el
DIVIDED .eq     0
        .fi
        .do     CHAPTER&3=2      ; 2 and 6, but not 10
FEWHIDDEN .eq   1-MAZE
        .el
FEWHIDDEN .eq   0
        .fi
; Does Balrog charge, as in the Shack and before the rock?
        .do     CHAPTER=1
HASFIGHT .eq    1
        .el
HASFIGHT .eq    GIANT
        .fi
        .do     CHAPTER<3
HASSPEED .eq    1
        .el
HASSPEED .eq    GIANT
        .fi
        .do     CHAPTER>7        ; from chapter 4's last part on
HASBLADE .eq    1
        .el
HASBLADE .eq    0
        .fi
        .do     CHAPTER=17+PIGNONS ; its parts A and C
LAKE    .eq     1
        .el
LAKE    .eq     0
        .fi
        .do     CHAPTER=9+CORE+VILLAGE+LAKE+DESCENT-PIGNONS ; these begin with a list of flags of their own, see KeepFlags
KEEPSFLAGS .eq  1
        .el
        .do     CHAPTER=6
KEEPSFLAGS .eq  1
        .el
KEEPSFLAGS .eq  0
        .fi
        .fi
        .do     CHAPTER=4        ; no water there, nor in the Sand Zone, which is chapter 4: 6 to 8
DRY     .eq     1
        .el
        .do     CHAPTER>5        ; nor to speak of in the Labyrinth's second part: see DRAINED in tools/labyrinth.py
DRY     .eq     1-MAZE+GIANT+RUIN+CLIFF+MASKED+THRONE
        .el
DRY     .eq     0
        .fi
        .fi
AIRLESS .eq     DRY+RIVER+OUTER-RUIN-CLIFF-MASKED-THRONE  ; nobody runs out of air: from the Waterway on he has the Air Tank
        .do     CHAPTER=4        ; Balrog is in it
BALROG  .eq     1
        .el
        .do     CHAPTER=1
BALROG  .eq     1
        .el
        .do     CHAPTER>6
BALROG  .eq     1-MAZE+GIANT
        .el
BALROG  .eq     0
        .fi
        .fi
        .fi
        .do     CHAPTER>5        ; what else is only in the east of Grasstown: fans, Mannans, frogs
WINDY   .eq     0
        .el
WINDY   .eq     EAST
        .fi
        .do     CHAPTER>5        ; and in both halves: what flies there
FLIERS  .eq     0
        .el
        .do     CHAPTER>2
FLIERS  .eq     1
        .el
FLIERS  .eq     0
        .fi
        .fi
        .do     CHAPTER=5        ; the first and the third its west
WEST    .eq     1
        .el
        .do     CHAPTER=3
WEST    .eq     1
        .el
WEST    .eq     0
        .fi
        .fi
        .do     CHAPTER=6        ; what is heard only once for each time that the tape is read: see Entry
ONCEONLY .eq    1
        .el
ONCEONLY .eq    0
        .fi
        .do     CHAPTER>6        ; parts of one room that have only some of its rows: see LoadStage
DEEP    .eq     1-MAZE+NEST+RIVER
        .el
DEEP    .eq     0
        .fi
        .do     CHAPTER>4        ; nobody there aims at him, but in the Sand Zone's lower half
AIMED   .eq     CHAPTER/7
        .el
AIMED   .eq     1
        .fi
        .do     CHAPTER>4        ; all of a kind go at once: not in chapter 3's part C, nor in the Sand Zone before the storehouse
        .do     UNDEAD
VANISH  .eq     0
        .el
VANISH  .eq     CHAPTER/8-MAZE
        .fi
        .el
VANISH  .eq     1
        .fi
        .do     CHAPTER=7        ; the dog in the sand that runs away, and the fan in the Deserted House
SHYDOG  .eq     1
        .el
SHYDOG  .eq     0
        .fi
        .do     CHAPTER>6        ; Skullheads and Skeletons aim at him, Armadillos walk to and fro and see missiles burst
LOWER   .eq     1
WALKERS .eq     1
        .el
LOWER   .eq     0
        .do     CHAPTER<3
WALKERS .eq     1
        .el
WALKERS .eq     0
        .fi
        .fi
        .or     LOAD
PORTA   .eq     $b9
PORTB   .eq     $ba
KEYIN   .eq     $e8
LCDSTAT .eq     $fe
LCDDATA .eq     $ff
HOOK    .eq     $f5ff            ; the ROM calls this on every RST 7.5 tick
FRAMETICKS .eq  16               ; RST 7.5 ticks to a frame
        .do     CHAPTER>1
        .do     EAST
TOOLATE .eq     8                ; a frame that begins so many late leaves its picture out
        .do     RIVER            ; not more of them one after the other: see Paint. Fewer make it slower, more show less
MOSTLEFTOUT .eq 2
        .el
MOSTLEFTOUT .eq 4
        .fi
        .el
TOOLATE .eq     5
        .fi
        .fi
OURMASK .eq     3                ; only RST 7.5 comes through. The ROM has another
        .do     CHAPTER>2
OFFSP   .eq     $fabe            ; where the ROM keeps SP while the machine is off, having pushed 10 bytes
ROMSPACE .eq    32               ; before the first slot. The ROM needs less at the power switch
        .fi

; Bits of Keys and Pressed.
JUMP    .eq     $01
PAUSE   .eq     $02
FIRE    .eq     $04
MAP     .eq     $08
LEFT    .eq     $10
RIGHT   .eq     $20
UP      .eq     $40
DOWN    .eq     $80

; Two stretches that come a dozen times. From part B on they are there once: that is shorter, and takes 28 cycles more.
        .ma     WHICHWAY         ; NZ if Me faces right
        .do     EAST
        call    FacesHow
        .el
        lda     MyBits
        ani     FACESRIGHT
        .fi
        .em
        .ma     FALLSTO          ; C is the gravity. NZ if Me then touches the floor
        .do     EAST
        call    FallTo
        .el
        call    FallMe
        ani     FLOOR
        .fi
        .em

; The picture of tile n is at LOAD + 8n. There is no tile 0.
        .do     CHAPTER=5
        jmp     MovesTape        ; and from then on Entry
        .el
        jmp     Entry
        .fi
        .do     CHAPTER=1
        .db     0,0,0
        .el
        jmp     ComesOn          ; at 34051: the tape before has loaded this one
        .fi
        .db     0,0
        .do     CHAPTER=1
        .in     build/tiles.inc
        .in     build/area.inc
        .fi
        .do     CHAPTER=2
        .in     build/2/tiles.inc
        .in     build/2/area.inc
        .fi
        .do     CHAPTER=3
        .in     build/3/tiles.inc
        .in     build/3/area.inc
        .fi
        .do     CHAPTER=4
        .in     build/4/tiles.inc
        .in     build/4/area.inc
        .fi
        .do     CHAPTER=5
        .in     build/5/tiles.inc
        .in     build/5/area.inc
        .fi
        .do     CHAPTER=6
        .in     build/6/tiles.inc
        .in     build/6/area.inc
        .fi
        .do     CHAPTER=7
        .in     build/7/tiles.inc
        .in     build/7/area.inc
        .fi
        .do     CHAPTER=8
        .in     build/8/tiles.inc
        .in     build/8/area.inc
        .fi
        .do     CHAPTER=9
        .in     build/9/tiles.inc
        .in     build/9/area.inc
        .fi
        .do     GIANT
        .in     build/10/tiles.inc
        .in     build/10/area.inc
        .fi
        .do     NEST
        .in     build/11/tiles.inc
        .in     build/11/area.inc
        .fi
        .do     CORE
        .in     build/12/tiles.inc
        .in     build/12/area.inc
        .fi
        .do     RIVER
        .in     build/13/tiles.inc
        .in     build/13/area.inc
        .fi
        .do     VILLAGE
        .in     build/14/tiles.inc
        .in     build/14/area.inc
        .fi
        .do     RUIN
        .in     build/15/tiles.inc
        .in     build/15/area.inc
        .fi
        .do     CLIFF
        .in     build/16/tiles.inc
        .in     build/16/area.inc
        .fi
        .do     CHAPTER=17
        .in     build/17/tiles.inc
        .in     build/17/area.inc
        .fi
        .do     CHAPTER=18
        .in     build/18/tiles.inc
        .in     build/18/area.inc
        .fi
        .do     PIGNONS
        .in     build/19/tiles.inc
        .in     build/19/area.inc
        .fi
        .do     CHAPTER=20
        .in     build/20/tiles.inc
        .in     build/20/area.inc
        .fi
        .do     CHAPTER=21
        .in     build/21/tiles.inc
        .in     build/21/area.inc
        .fi
        .do     CHAPTER=22
        .in     build/22/tiles.inc
        .in     build/22/area.inc
        .fi
        .do     CHAPTER=23
        .in     build/23/tiles.inc
        .in     build/23/area.inc
        .fi
        .do     CHAPTER=24
        .in     build/24/tiles.inc
        .in     build/24/area.inc
        .fi
        .do     CHAPTER=25
        .in     build/25/tiles.inc
        .in     build/25/area.inc
        .fi
        .do     DESCENT
        .in     build/26/tiles.inc
        .in     build/26/area.inc
        .fi
        .do     DEPTHS
        .in     build/27/tiles.inc
        .in     build/27/area.inc
        .fi
        .do     BALLOS-FILM
        .in     build/28/tiles.inc
        .in     build/28/area.inc
        .fi
        .do     FILM
        .in     build/30/tiles.inc
        .in     build/30/area.inc
        .fi
        .do     ORB
        .in     build/29/tiles.inc
        .in     build/29/area.inc
        .fi
        .do     LAKE             ; a Gunfish's spit and a Droll's blade, or a sprinkler's drop and that
FIRSTTHROWN .eq KIND237
THROWNKINDS .eq 2-PIGNONS        ; in part C only the spit: after it come the Stumpies
        .el
        .do     CAVERN           ; what has dripped from the ceiling
FIRSTTHROWN .eq KIND244
THROWNKINDS .eq 1
        .el
        .do     THRONE           ; a guard's shots, or the Doctor's
        .do     KINGS
FIRSTTHROWN .eq KIND264
THROWNKINDS .eq 7
        .el
        .do     FALLING+FILM     ; the nearer clouds
FIRSTTHROWN .eq KIND295
        .el
        .do     BALLOS+ORB-FILM  ; bones
FIRSTTHROWN .eq KIND331
        .el
        .do     HELL             ; dead Butes
FIRSTTHROWN .eq KIND316
        .el
FIRSTTHROWN .eq KIND11
        .fi
        .fi
        .fi
THROWNKINDS .eq 1
        .fi
        .el
        .do     FIELDS
FIRSTTHROWN .eq KIND272
THROWNKINDS .eq 2
        .fi
        .fi
        .fi
        .fi
        .do     CHAPTER>5
FLAGSKIP5 .eq   0                ; not kept, but the assembler looks at each condition
        .fi

Entry:
        di
        lxi     sp,LOAD
        .do     ONCEONLY
        lxi     h,Kept
        lxi     b,MapCells+TALKCELLS-Kept
        call    ClearBytes
        lxi     h,BLOCKS
        lxi     b,$400
        call    ClearBytes
; What is heard only once lies in the file behind the picture of the title. It goes where the LCD's shadow and the cells
; of the largest rooms are later, and is over when he first comes to one of those. Until then all of the view is always sent.
        lxi     h,TalkIs         ; 2 in the file, 1 in its places, 0 over
        dcr     m
        jz      StillThere
        jp      ToItsPlaces
        call    TalkIsOver       ; E is 0
        jmp     TalkIsPut
StillThere:
        inr     m
        jmp     TalkIsPut
ToItsPlaces:
        lxi     h,TalkFile
        lxi     d,LCDShadow
        lxi     b,TalkRest-TalkFile
        call    MoveBytes
        lxi     d,MapCells+TALKCELLS
        lxi     b,TalkEnd-TalkRest
        call    MoveBytes
TalkIsPut:
        .el
        lxi     h,ClearFrom      ; working RAM holds junk after CLOADM, and
        .do     CHAPTER=1
        lxi     b,Kept+$200-ClearFrom ; turned pictures of the build before this one
        .el
        .do     CHAPTER=5
        lxi     b,TAPEPLACE-ClearFrom
        .el
        lxi     b,BLOCKS+$400-ClearFrom
        .fi
        .fi
        call    ClearBytes
        .fi
        call    EmptyPanel
        call    TakeOver
        mvi     a,$ff
        sta     WantedEvent
        .do     DRY
        .el
        sta     Wet              ; not yet known
        .fi
        .do     CHAPTER>1
        mvi     a,FRAMETICKS/2
        sta     ScannedAt        ; long ago
        .fi
ShowsTitle:
        call    ShowTitle

GameLoop:
        call    WaitFrame
        call    ScanKeys
        lda     AtTitle
        ora     a
        jz      Playing
        call    TitleTick
        jmp     StandStill
Playing:
        lxi     h,StandStill     ; where to go on from a pause and from the map
        push    h
        lda     MapRow
        ora     a
        jnz     ShowMap
        lda     Pressed
        ani     PAUSE+FIRE
        mov     b,a
        lda     Paused
        ora     a
        jnz     InPause
        mov     a,b
        ani     PAUSE
        jnz     StartPause
        pop     h
        jmp     Resumes
; He goes on with the keys that pause and fire, and with what he chooses.
InPause:
        mov     a,b
        ora     a
        jnz     EndPause
        call    MoveChoice
        lda     Pressed
        ani     JUMP
        rz
        lda     Chosen
        .do     HASBLADE
        cpi     HIGH-3
        jz      Drinks
        .fi
        cpi     HIGH-1
        jnz     EndPause
        pop     h

; Wait until no key is held, which BASIC would take for itself. Put the ROM's hook back.
Exit:
        call    GiveBack
        jmp     0                ; back to the CRT operating system, as CPU RESET would

Resumes:
        .do     DIVIDED
        call    SpawnRest
        .fi
        lda     ScriptOn
        ora     a
        jnz     InEvent
        lxi     h,WantedEvent
        mov     a,m
        mvi     m,$ff
        cpi     $ff
        jz      NoEvent
        call    StartEvent
InEvent:
        call    ScriptTick
        lda     AtTitle          ; he has given up
        ora     a
        jnz     GameLoop
        lda     NoControl
        ora     a
        jz      NoEvent
        xra     a                ; the keys are the script's
        sta     Keys
        sta     Pressed
        sta     LastKeys         ; and he stands
        sta     JumpLeft
NoEvent:
        lda     ScriptOn
        ora     a
        jnz     Move
        lda     Pressed
        ani     MAP
        cnz     StartMap
        lda     MapRow
        ora     a
        jnz     StandStill
Move:
        lda     Frozen
        ora     a
        jnz     Paint
        call    UpdatePlayer
        .do     DIVIDED
        call    CrossSeam
        .fi
        .do     FILM             ; he does nothing there
        .el
        .do     CHAPTER>1
        call    ChangeWeapon
        .fi
        call    Shoot
        call    PeekSafe
        .fi
        .do     NEST+RIVER+CAVERN+THRONE
        call    PeekKeys         ; there is much to update
        .fi
        .do     FILM
        call    RollCredits
        .fi
        .do     FALLING+HALL
        call    IslandFalls
        .fi
        call    UpdateThings
        .do     CHAPTER>2
        call    PeekKeys
        .fi
        .do     FILM
        .el
        call    UpdateShots
        .fi
        call    UpdateCamera
        .do     ORB
        lda     FrameCount       ; there is something new to be seen in every second frame
        rrc
        jc      StandStill
        .fi
Paint:
        .do     CHAPTER=1
        lda     Behind
        cpi     5
        jnc     StandStill
        .fi
        .do     CHAPTER>1
        call    PeekKeys
        lda     Behind           ; there is so much to do that one is not shown at times, but all goes on
        .do     BRISK
        lxi     h,LeftOut
        .fi
        cpi     TOOLATE
        .do     ORB              ; but Ballos is shown after each turn, and rather goes on a little slower
        .el
        .do     BRISK            ; nor many one after the other: then all goes a little slower
        jc      IsInTime
        inr     m
        mov     a,m
        cpi     MOSTLEFTOUT+1
        jc      StandStill
IsInTime:
        mvi     m,0
        .el
        jnc     StandStill
        .fi
        .fi
        .fi
        .do     AIRLESS
        .el
        lda     Message
        ora     a
        cz      ShowAir
        .fi
        .do     HELL
        lda     Message
        ora     a
        cz      ShowClock
        .fi
        lda     Faded
        ora     a
        jnz     PaintDark
        call    PaintMap
        call    PaintColors
        call    PeekKeys         ; often, for the timer's sake
        .do     CHAPTER>1
        call    PeekKeys
        .fi
        call    DrawThings
        .do     CHAPTER>2
        call    PeekKeys
        .fi
        .do     FILM
        .el
        call    DrawShots
        .fi
        call    DrawPlayer
        jmp     Painted
PaintDark:
        lxi     h,Frame
        lxi     b,HIGH*STRIDE
        mvi     e,0
        call    FillBytes
Painted:
        call    PeekKeys
        call    SendChanged
        .do     CHAPTER>1
        call    PeekKeys
        .fi
StandStill:
        call    UpdatePanel
        jmp     GameLoop

WaitFrame:
        call    PeekInWait
        lda     Ticks
        cpi     FRAMETICKS
        jc      WaitFrame
        sui     FRAMETICKS       ; if this one took longer, the next make up for it
        .do     CHAPTER=1
        cpi     FRAMETICKS*3/4
        .el
        .do     DEEP+KINGS+UNDEAD+ORB ; the Doctor's sixteen balls take three when they come
        cpi     FRAMETICKS*4     ; all the crows in one picture take four frames. What loads the next part or a room begins anew itself
        .el
        .do     EAST
        .do     CORE
        cpi     FRAMETICKS*3     ; one picture of it with all that flies about can take that long
        .el
        cpi     FRAMETICKS*2     ; a crowd is too much for one frame to make up
        .fi
        .el
        cpi     FRAMETICKS*3/2
        .fi
        .fi
        .fi
        jc      KeepTicks
        xra     a                ; but not for loading a room
KeepTicks:
        sta     Ticks
        sta     Behind
        ret

; Put Quote on the tile at column B, row C of stage A, standing still.
EnterStage:
        .do     ONCEONLY
        ora     a                ; that is Arthur's House
        cnz     LeavesTheHouse
        .fi
        push    b
        call    LoadStage
        pop     b
        call    PutPlayer
        call    SpawnThings
        call    PanelStatus
; Go straight to where he is.
        jmp     JumpCamera

        .do     ONCEONLY
; All rooms but the first two that he sees need the places where the meeting is. See Entry.
LeavesTheHouse:
        cpi     STAGEMIMI
        rz
        push    b
        push    psw
        mvi     e,$ff
        call    TalkIsOver
        pop     psw
        pop     b
        ret
; No more of it. The view is E everywhere.
TalkIsOver:
        lxi     h,TalkGone
        mov     a,m
        ora     a
        rnz
        dcr     m
        xra     a
        sta     TalkIs
        lxi     h,LCDShadow
        lxi     b,768
        call    FillBytes
        jmp     SendAgain
; Move BC bytes from HL to DE.
MoveBytes:
        mov     a,m
        stax    d
        inx     h
        inx     d
        dcx     b
        mov     a,b
        ora     c
        jnz     MoveBytes
        ret
        .fi

; Put him on the tile at column B, row C, standing still.
PutPlayer:
        mov     a,b
        sta     TileX
        mov     a,c
        sta     TileY
        lxi     h,0
        shld    OffsetX
        shld    OffsetY
        shld    PlayerXM
        shld    PlayerYM
        jmp     PlaceSelf

; A new game. Only the flag that skips the opening message stays from the one before.
NewGame:
        .do     CHAPTER=1
        lda     Flags+3
        ani     $80              ; FLAGSKIP5, see the check below
        push    psw
        lxi     h,Flags
        lxi     b,FLAGCOUNT+7/8
        call    ClearBytes
        pop     psw
        sta     Flags+3
        mvi     a,3
        sta     Life
        sta     MaxLife
        xra     a
        sta     GunLevel
        call    StartAfresh
        mvi     a,STAGESTART
        lxi     b,10*256+8
        call    EnterStage
        mvi     a,EVENTNEWGAME
        jmp     StartEvent
        .do     FLAGSKIP5=31
        .el
        .er     F,"NewGame keeps the wrong flag"
        .fi
        .el
; It goes on from the record of the chapter before, if that is there and whole. He comes
; out of the teleporter, so at first he is not to be seen, nor anything else.
        lxi     h,Life
        lxi     b,SAVESIZE-LIFEAT
        call    ClearBytes
        call    StartAfresh
        .do     CHAPTER>6        ; or he goes on where he stood
        .el
        .do     CHAPTER&3>1      ; 2, 3, 6
        lxi     h,Hidden
        inr     m
        .fi
        .fi
        lxi     h,Faded
        inr     m
        .do     CHAPTER=2
        mvi     a,STAGEEGGS
        lxi     b,5*256+6
        call    EnterStage
        .fi
        .do     THRONE-KINGS-UNDEAD-FALLING-HELL ; who had the Booster v2.0 in the first part of chapter 9 has been in the second
        lxi     h,Before
        lxi     d,BEFORESIZE+1*256+BEFOREMARK
        call    CheckSize
        jc      SecondRecord
        lda     Before+2+Flags-Saved+FIRSTBOOST
        ani     1
        jz      HasRecord
SecondRecord:
        lxi     h,Before2
        lxi     d,BEFORESIZE+1*256+BEFOREMARK2
        call    CheckSize
        jnc     HasRecord
        lxi     h,NoRecord
        mvi     a,EVENTALONE
        jmp     GoesOn
FIRSTBOOST .eq  FLAGITEM23/8
HasRecord:
        lxi     d,2+LIFEAT
        dad     d
        mvi     a,EVENTNEWGAME
        .el
        lxi     h,Before
        .do     CHAPTER>2
        lxi     d,BEFORESIZE+1*256+BEFOREMARK
        .el
        mvi     d,BEFORESIZE+1
        .fi
        call    CheckSize
        lxi     h,Before+2+LIFEAT
        mvi     a,EVENTNEWGAME
        jnc     GoesOn
        lxi     h,NoRecord
        mvi     a,EVENTALONE
        .fi
GoesOn:
        push    psw
        lxi     d,Life
        .do     CHAPTER=3
        mvi     b,BEFOREFLAGS+Flags-Life
        call    CopyBytes
        lxi     d,ShellLevel
        mvi     b,FireLevel-ShellLevel
        .el
        .do     KEEPSFLAGS       ; Life to GunEnergy, his flags by a new list, and his weapons
        mvi     b,Flags-Life
        call    CopyBytes
        call    KeepFlags
        lxi     d,ShellLevel
        mvi     b,BEFORESIZE-BEFOREFLAGS-Flags+Saved
        .el
        mvi     b,BEFORESIZE-LIFEAT
        .fi
        .fi
        call    CopyBytes
        .do     CHAPTER=3
        lda     Armed
        ora     a
        jz      GunInHand
        lhld    ShellLevel       ; the gun is not the next after the launcher any more, but the one after that
        shld    FireLevel
        lxi     h,0
        shld    ShellLevel
GunInHand:
        .fi
        mvi     a,FLAG431        ; of this game there is no save yet
        call    ClearFlag
        .do     CHAPTER=2
        call    PanelStatus
        .fi
        .do     CHAPTER=2        ; he is in his room already, but the panel has nothing of the record yet
        call    PanelStatus
        .fi
        .do     CHAPTER=3
        mvi     a,STAGEPENS1     ; now, since who is there depends on his flags
        lxi     b,5*256+8
        call    EnterStage
        .fi
        .do     CHAPTER=4
        mvi     a,STAGEWEED      ; beyond the line where part A asked him
        lxi     b,9*256+15
        call    EnterStage
        .fi
        .do     CHAPTER=5
        mvi     a,STAGEWEED7     ; out of the Gum room's door
        lxi     b,49*256+6
        call    EnterStage
        .fi
        .do     CHAPTER=6
        mvi     a,STAGEMIMI      ; he is not there: the others talk
        lxi     b,24*256+7       ; its first 22 rows are left out
        call    EnterStage
        .fi
        .do     CHAPTER=7
        mvi     a,STAGESAND2     ; in the hole that the Sunstones left
        lxi     b,15*256+12
        call    EnterStage
        .fi
        .do     CHAPTER=8
        mvi     a,STAGEJENKA2    ; at her door, inside
        lxi     b,12*256+10
        call    EnterStage
        .fi
        .do     CHAPTER=9
        mvi     a,STAGEMAZEI     ; at the bottom of the shaft
        lxi     b,17*256+64
        call    EnterStage
        .fi
        .do     GIANT
        mvi     a,STAGEMAZEW     ; behind the line where part A asked him: columns count from 100
        lxi     b,6*256+16
        call    EnterStage
        .fi
        .do     NEST
        mvi     a,STAGEMAZEM     ; behind the rock
        lxi     b,2*256+5
        call    EnterStage
        .fi
        .do     CORE
        mvi     a,STAGEDRAIN     ; behind the door
        lxi     b,3*256+8
        call    EnterStage
        .fi
        .do     RIVER
        mvi     a,STAGERIVER4    ; under the grating: columns count from 110
        lxi     b,45*256+1
        call    EnterStage
        .fi
        .do     VILLAGE
        mvi     a,STAGEPOOL      ; in the Reservoir, where the river has thrown him out
        lxi     b,16*256+12
        call    EnterStage
        .fi
        .do     RUIN
        mvi     a,STAGEEGGS2     ; at the teleporter
        lxi     b,7*256+6
        call    EnterStage
        .fi
        .do     CLIFF
        mvi     a,STAGEEGGX2     ; inside the door of Egg No. 00
        lxi     b,4*256+10
        call    EnterStage
        .fi
        .do     CHAPTER=17
        mvi     a,STAGECENT4     ; inside the door that leads back to Itoh. Its first row is 52
        lxi     b,118*256+31
        call    EnterStage
        .fi
        .do     CHAPTER=18
        mvi     a,STAGEMOMO      ; inside the hideout's door
        lxi     b,9*256+4
        call    EnterStage
        .fi
        .do     PIGNONS
        mvi     a,STAGEMOMO      ; in the hideout's bed
        lxi     b,12*256+12
        call    EnterStage
        .fi
        .do     CHAPTER=20
        mvi     a,STAGECENT      ; beside the rocket. Its first row is 6
        lxi     b,72*256+71
        call    EnterStage
        .fi
        .do     CHAPTER=21
        mvi     a,STAGEPRISO26   ; inside the cave's lower door. Its first row is 28
        lxi     b,7*256+24
        call    EnterStage
        .fi
        .do     CHAPTER=23
        mvi     a,STAGERING2     ; at the door from the Throne Room
        lxi     b,3*256+12
        call    EnterStage
        .fi
        .do     CHAPTER=24
        mvi     a,STAGERING3     ; out of the hole in the floor
        lxi     b,3*256+13
        call    EnterStage
        .fi
        .do     FALLING
        mvi     a,STAGEBLCNY2    ; he is not to be seen: it is about the two at the helicopter. Its first row is 54
        lxi     b,56*256+19
        call    EnterStage
        .fi
        .do     DESCENT
        mvi     a,FLAG1531       ; Curly lies on the way: that has to be known before the room is filled
        call    SetFlag
        mvi     a,STAGEHELL1     ; he falls out of the hole in the Prefab
        lxi     b,17*256+1
        call    EnterStage
        .fi
        .do     DEPTHS
        mvi     a,STAGEHELL33    ; he comes down at its right end: that is in the third piece
        lxi     b,154-88*256+2
        call    EnterStage
        .fi
        .do     FILM
        mvi     a,STAGEBALLO2    ; where he has beaten Ballos. Its first row is 8
        lxi     b,10*256+42
        call    EnterStage
        .fi
        .do     BALLOS-FILM
        mvi     a,STAGEHELL42    ; he falls behind the Heavy Press
        lxi     b,10*256+2
        call    EnterStage
        .fi
        .do     ORB
        mvi     a,STAGEBALLO1    ; in the middle of his room
        lxi     b,18*256+19
        call    EnterStage
        .fi
        .do     CHAPTER=22
        mvi     a,STAGEBLCNY1    ; at the Last Cave's upper door. Its first row is 54
        lxi     b,7*256+20
        call    EnterStage
        .fi
        pop     psw
        jmp     StartEvent
        .fi

        .do     KEEPSFLAGS
; The flags of the part before are at HL, by another list. KeptFlags says which of them each of our first ones is. HL ends after them.
KeepFlags:
        push    h
        lxi     d,-Flags
        dad     d
        shld    InRecord+1
        lxi     h,KeptFlags
        mvi     c,1              ; there is no flag 0
KeepNext:
        mov     a,m
        inx     h
        push    h
        push    b
        call    FindFlag
InRecord:
        lxi     d,0
        dad     d
        ana     m
        pop     b
        push    b
        mov     a,c
        cnz     SetFlag
        pop     b
        pop     h
        inr     c
        mov     a,c
        cpi     KEPTCOUNT+1
        jnz     KeepNext
        pop     h
        lxi     d,BEFOREFLAGS
        dad     d
        ret
        .fi

; What went on before counts no more.
StartAfresh:
        mvi     a,$ff
        sta     WantedEvent
        .do     AIRLESS
        .el
        lxi     h,FULLAIR
        shld    Air
        .fi
        xra     a
        sta     AtTitle
        sta     Hidden
        sta     Faded
        sta     SafeTime
        ret

; Copy B bytes from HL to DE.
CopyBytes:
        mov     a,m
        stax    d
        inx     h
        inx     d
        dcr     b
        jnz     CopyBytes
        ret

; Clear BC bytes from HL.
ClearBytes:
        mvi     e,0
; Put E in BC bytes from HL.
FillBytes:
        mov     m,e
        inx     h
        dcx     b
        mov     a,b
        ora     c
        jnz     FillBytes
        ret

        .in     game/keys8001.inc
        .in     game/screen8001.inc
        .in     game/color8001.inc
        .in     game/view8001.inc
        .in     game/map.inc
        .in     game/player.inc
        .in     game/thing.inc
        .in     game/enemies.inc
        .in     game/balrog.inc
        .do     FILM             ; without his weapons
        .el
        .in     game/weapon.inc
        .do     CHAPTER>1
        .in     game/missile.inc
        .do     CHAPTER>2
        .in     game/fire.inc
        .fi
        .fi
        .fi
        .in     game/view.inc
        .in     game/panel.inc
        .in     game/script.inc
        .in     game/save.inc
        .in     game/minimap.inc
        .do     CHAPTER>1
        .in     game/seam.inc
        .in     game/eggs.inc
        .do     CHAPTER>2
        .in     game/grass.inc
        .do     EAST
        .do     MAZE-RUIN-CLIFF
        .el
        .in     game/meadow.inc
        .fi
        .do     CHAPTER=4
        .in     game/boss.inc
        .fi
        .in     game/rooms.inc
        .do     CHAPTER=5
        .in     game/shelter.inc
        .fi
        .do     CHAPTER=4
        .in     game/balfrog.inc
        .fi
        .do     CHAPTER=6
        .in     game/misery.inc
        .in     game/omega.inc
        .in     game/machine.inc
        .in     game/sand.inc
        .in     game/curly.inc
        .fi
        .do     CHAPTER>6
        .do     FILM
        .el
        .in     game/machine.inc
        .fi
        .do     MAZE
        .in     game/maze.inc
        .do     CLINIC
        .in     game/puu.inc
        .fi
        .do     GIANT
        .in     game/monster.inc
        .in     game/boulder.inc
        .fi
        .do     NEST
        .in     game/nest.inc
        .fi
        .do     WITHHER
        .in     game/friend.inc
        .fi
        .do     CORE
        .in     game/misery.inc
        .in     game/core.inc
        .in     game/base.inc
        .fi
        .do     RIVER
        .in     game/rope.inc
        .in     game/river.inc
        .fi
        .do     VILLAGE
        .in     game/village.inc
        .fi
        .do     OUTER-FILM
        .in     game/spur.inc
        .fi
        .do     RUIN
        .in     game/ruin.inc
        .in     game/times.inc
        .in     game/sine.inc
        .in     game/sisters.inc
        .fi
        .do     CLIFF
        .in     game/cliff.inc
        .fi
        .do     HASPIECES
        .do     FILM
        .in     game/smoke.inc
        .el
        .in     game/nemesis.inc
        .fi
        .fi
        .do     CAVERN
        .in     game/ride.inc
        .in     game/lastcave.inc
        .do     SHAFTED
        .in     game/puppy.inc
        .el
        .in     game/demon.inc
        .fi
        .el
        .do     FALLING
        .in     game/fall.inc
        .in     game/blocks.inc
        .in     game/fallen.inc
        .in     game/sine.inc
        .el
        .do     HELL
        .in     game/hell.inc
        .do     DEPTHS
        .in     game/depths.inc
        .el
        .do     FILM
        .in     game/film.inc
        .el
        .do     BALLOS
        .in     game/ballos.inc
        .el
        .do     ORB
        .in     game/orb.inc
        .el
        .in     game/blocks.inc
        .fi
        .fi
        .fi
        .fi
        .el
        .do     THRONE
        .in     game/throne.inc
        .in     game/sine.inc
        .el
        .do     FIELDS
        .in     game/fields.inc
        .do     PIGNONS
        .in     game/pignon.inc
        .fi
        .fi
        .fi
        .fi
        .fi
        .fi
        .do     FILM
        .el
        .in     game/snake.inc
        .fi
        .el
        .in     game/sand.inc
        .in     game/lower.inc
        .fi
        .do     HASBLADE
        .do     FILM
        .el
        .in     game/blade.inc
        .fi
        .do     CHAPTER=8
        .in     game/toroko.inc
        .fi
        .fi
        .fi
        .fi
        .fi
        .fi
        .do     CHAPTER=2
        .in     game/igor.inc
        .fi
        .in     game/sound.inc
        .do     RUIN+CLIFF
; From HitTile, with its attribute in A. Spikes hurt less than 8 pixels to either side of their middle and less than 7 above and below.
HURTS   .eq     $08              ; as in tools/art.py
SPIKEHARM .eq   10
HitDry:
        cpi     SOLID
        jnc     HitBlock
        cpi     HURTS
        rnz
        lda     FarX+1
        cpi     $10
        rnc
        lda     FarY+1
        cpi     $0e
        rnc
        push    b
        mvi     a,SPIKEHARM
        call    HarmHim
        pop     b
        ret
        .fi
        .do     TAPEHERE         ; in 6B it lies where nobody looks at a picture
        .in     game/tape.inc
        .fi
        .do     CHAPTER=5
        .in     game/tape.inc
        .fi
        .do     CHAPTER=1
ImageEnd:
        .el
; The picture of the title is in the file, but not in the program: it lies where the things of the first
; room will be. So it is there until a game begins. After that the title does without.
TitleThere .db  1
        .do     ONCEONLY
TalkIs  .db     2                ; see Entry
        .fi
ImageEnd:
; Begun by the tape before, it goes on at once: nobody asks him whether he wants a new game. This is there once only, as the title's picture is, and
; who starts the program again from BASIC gets the title.
ComesOn:
        lxi     h,NoTitle
        shld    ShowsTitle+1
        .do     CHAPTER=5
        jmp     MovesTape
        .el
        jmp     Entry
        .fi
NoTitle:
        lxi     h,ShowTitle
        shld    ShowsTitle+1
        jmp     NewGame
        .do     CHAPTER=5
; What asks for the next tape has no room in the program. It lies in the file behind that, and goes once, when the program begins, to the end of the
; tables, the only place that is neither cleared nor used.
MovesTape:
        lxi     h,TapeFile
        lxi     d,TAPEPLACE
        mvi     b,TitlePicture-TapeFile
        call    CopyBytes
        lxi     h,Entry
        shld    LOAD+1
        jmp     Entry
TapeFile:
        .in     game/ontape.inc
        .fi
        .do     CHAPTER=2
        .in     build/2/title.inc
        .fi
        .do     CHAPTER=3
        .in     build/3/title.inc
        .fi
        .do     CHAPTER=4
        .in     build/4/title.inc
        .fi
        .do     CHAPTER=5
        .in     build/5/title.inc
        .fi
        .do     CHAPTER=6
        .in     build/6/title.inc
        .fi
        .do     CHAPTER=7
        .in     build/7/title.inc
        .fi
        .do     CHAPTER=8
        .in     build/8/title.inc
        .fi
        .do     CHAPTER=9
        .in     build/9/title.inc
        .fi
        .do     GIANT
        .in     build/10/title.inc
        .fi
        .do     NEST
        .in     build/11/title.inc
        .fi
        .do     CORE
        .in     build/12/title.inc
        .fi
        .do     RIVER
        .in     build/13/title.inc
        .fi
        .do     VILLAGE
        .in     build/14/title.inc
        .fi
        .do     RUIN
        .in     build/15/title.inc
        .fi
        .do     CLIFF
        .in     build/16/title.inc
        .fi
        .do     CHAPTER=17
        .in     build/17/title.inc
        .fi
        .do     CHAPTER=18
        .in     build/18/title.inc
        .fi
        .do     PIGNONS
        .in     build/19/title.inc
        .fi
        .do     CHAPTER=20
        .in     build/20/title.inc
        .fi
        .do     CHAPTER=21
        .in     build/21/title.inc
        .fi
        .do     CHAPTER=22
        .in     build/22/title.inc
        .fi
        .do     CHAPTER=23
        .in     build/23/title.inc
        .fi
        .do     CHAPTER=24
        .in     build/24/title.inc
        .fi
        .do     CHAPTER=25
        .in     build/25/title.inc
        .fi
        .do     DESCENT
        .in     build/26/title.inc
        .fi
        .do     DEPTHS
        .in     build/27/title.inc
        .fi
        .do     BALLOS-FILM
        .in     build/28/title.inc
        .fi
        .do     FILM
        .in     build/30/title.inc
        .fi
        .do     ORB
        .in     build/29/title.inc
        .fi
        .fi
TitleEnd:

        .tf
        .or     ImageEnd         ; working RAM, not part of the file
        .do     CHAPTER>2
        .bs     ROMSPACE
        .fi
        .do     CHAPTER=1
GAP3    .eq     0                ; each condition is looked at, also where it does not count
GAP3END .eq     0
GAP4END .eq     0
GAP5END .eq     0
        .fi
        .do     CHAPTER>1
        .do     UNDEAD           ; Things are where the panel ends there, and here is what the fight needs. It begins with nothing of it, see SpawnThings
; See undead.inc.
OfTheFight:
HerX    .bs     2                ; what the crystal follows
HerY    .bs     2
Monster .bs     2                ; the Core's slot
CoreIs  .bs     1                ; its act, and one more, once that has begun
CoreRows .bs    1                ; 0 as long as it is not there
CoreMore .bs    1                ; 64ths of life beyond MyLife
CoreHad .bs     2                ; what it had when it opened
CoreWait .bs    2                ; ticks of this act
CoreBeat .bs    1                ; and the same, begun anew with each thing that it throws
CoreDir .bs     1                ; to the right?
CoreRound .bs   1                ; how often it has opened since the last spirals
FaceWait .bs    2
SmallWait .bs   1                ; until the next small core flies through
SmallTurn .bs   1                ; where the four are on their way round, of 128 for a quarter
MidX    .bs     2                ; its middle
MidY    .bs     2
Beaten  .bs     1                ; how many of the two are
MiseryMore .bs  1
MiseryHad .bs   2
SueMore .bs     1
SueHad  .bs     2
SueHurt .bs     1                ; she has lost much, and Misery minds
SueTurn .bs     1
PartWide .bs    1                ; see part.inc and bigpart.inc
PartAt  .bs     1
PartFirst .bs   1
PartCount .bs   1
PartTop .bs     1
PartMask .bs    1
PartBy  .bs     1
SolidCount .bs  1                ; see hard.inc
Solids  .bs     28               ; MOSTSOLIDS times 2
SolidAt .bs     2
SolidYM .bs     2
SolidDown .bs   1                ; and SolidUp, right after it
SolidUp .bs     1
SolidAcross .bs 1
IsLeft  .bs     1
IsHigher .bs    1
FarAcross .bs   2
FarDown .bs     2
TouchedLast .bs 1
Targets .bs     2*MOSTTHINGS
AfterPicture
        .el
Things  .bs     MOSTTHINGS*THINGSIZE ; TitlePicture is shorter
        .fi
        .do     UNDEAD           ; what lies on the title's picture is no concern of the title: see TitleEnd
        .el
ClearFrom:
        .fi
        .do     EAST
; All that is small lies between the tables, in what the largest map leaves of its pages: see layout.inc.
; Each of these is followed by what it has room for.
        .do     CHAPTER>6
        .do     MAZE
        .do     CORE
GAP1SIZE .eq    131              ; Curly's shots
        .el
        .do     RUIN
GAP1SIZE .eq    192              ; seams, the Spur's shot, the presses and the Sisters
        .el
GAP1SIZE .eq    NEST+RIVER+HASPIECES*37+99 ; and what did not fit there any more is in others. The nest has seams
        .fi
        .fi
        .el
GAP1SIZE .eq    111              ; two more rows, so there is less room
        .fi
        .el
GAP1SIZE .eq    118
        .fi
        .do     UNDEAD           ; at the end of what the second gap is elsewhere
GAP1    .eq     BLOCKS+$100-123
        .el
GAP1    .eq     BLOCKS-MAPCELLSUSED-GAP1SIZE
        .fi
GAP2    .eq     BLOCKS+MOSTBLOCKS+MOSTROWS
GAP3SIZE .eq    64
        .do     DEPTHS
GAP3    .eq     BLOCKS-MAPCELLSUSED-GAP1SIZE-256-GAP3SIZE ; see GAP4
GAP3END .eq     GAP3+GAP3SIZE
        .el
GAP3    .eq     BLOCKS+$100+MOSTBLOCKS+MOSTROWS+WIDE+1
GAP3END .eq     $FD00
        .fi
        .do     MAZE-NEST-HASPIECES ; there are no Origins, or they are in the first gap
GAP4    .eq     BLOCKS+$200+MOSTBLOCKS
        .el
        .do     DEPTHS           ; its many blocks leave too little for these two, but its small map leaves room before the first gap
GAP4    .eq     BLOCKS-MAPCELLSUSED-GAP1SIZE-256
        .el
GAP4    .eq     BLOCKS+$200+MOSTBLOCKS+MOSTTHINGS
        .fi
        .fi
        .do     DEPTHS
GAP5    .eq     GAP4+128
GAP4END .eq     GAP5
GAP5END .eq     GAP5+128
        .el
GAP5    .eq     BLOCKS+$300+MOSTBLOCKS+12+20
GAP4END .eq     $FE00
GAP5END .eq     $FF00
        .fi
AfterThings
        .do     RIVER+VILLAGE    ; there the village's cells are where that gap would be
        .el
        .or     GAP1
        .fi
        .el
GAP3    .eq     0                ; each condition is looked at, also where it does not count
GAP3END .eq     0
GAP4END .eq     0
GAP5END .eq     0
        .fi
Shots   .bs     MOSTSHOTS*SHOTSIZE
        .do     OUTER-FILM
Beam    .eq     STARSHOTS+MISSILES+BALLS*SHOTSIZE+Shots   ; the Spur's, the last of them
        .fi
        .do     DIVIDED
SeamBy  .bs     1                ; half tiles, 256 more if that is below 0
SeamWay .bs     1                ; $ff to the right, 0 to the left
ThisOrigin .bs  1
SlotsLeft .bs   1
RestWaits .bs   1                ; SpawnRest has something to do
        .fi
AnyShots .bs    1                ; one flies or bursts
        .do     MAZE
        .el
ShotRoutine .bs 2
Armoured .bs    1                ; which of SHOOTABLE and ARMOUR the one that is hit has
        .fi
BurstHarm .bs   1
Volley  .bs     1
        .do     OUTER
Loaded  .bs     1                ; the Spur: 1 while Fire is held, 2 once he has heard that it is full
BeamLife .bs    1
BeamHarm .bs    1
        .fi
        .do     RUIN
SistersAct .bs  1                ; see sisters.inc
SistersSlot .bs 1
SistersLife .bs 2
SpinsAt .bs     2
SpinsFor .bs    1
SpinSpeed .bs   1
TwinAngle .bs   2
TwinX   .bs     1                ; half of how far the Sisters are from the middle
TwinY   .bs     1
FlamesNow .bs   1
FlamesWere .bs  1
WindCount .bs   1
Winds   .bs     WINDSIZE*MOSTWINDS
Origins .bs     MOSTTHINGS       ; see seam.inc
        .fi
        .do     CHAPTER>6
        .el
        .bs     1                ; read as a level, and not used
PuffX   .bs     2
PuffY   .bs     2
        .fi
        .do     MAZE
        .el
ChangesNow .bs  1                ; A or S went down since the last frame
ChangeHeld .bs  1
ChangeCaught .bs 1
        .fi
        .do     CHAPTER=2+RUIN
LiftX   .bs     2
LiftY   .bs     2                ; 0 without a lift
        .fi
        .do     MAZE
        .el
UpdateBits .bs  1                ; what gives a thing something to do in this frame
        .fi
        .do     CHAPTER=2+RUIN
Aboard  .bs     1                ; he stands on it
        .fi
        .do     CHAPTER=2
AimsAcross .bs  1
AimsDown .bs    1
        .fi
        .do     CHAPTER<8
        .do     CHAPTER&1=0
HalfPoint .bs   1                ; of Igor's life, or the frog's
        .fi
        .fi
        .do     CHAPTER=4
FrogPart .bs    1                ; see TURNEDFROG
        .fi
BeforeTargets
        .fi
        .do     EAST             ; the next are in other gaps
        .do     RIVER+VILLAGE+UNDEAD
        .el
        .do     BLOCKS-MAPCELLSUSED<*
        .er     F,"The first gap is too small"
        .fi
        .fi
        .el
OldMask .bs     1
OldHook .bs     3
SavedPortB .bs  1
        .do     CHAPTER=1
ClearFrom:
        .fi
Ticks   .bs     1
Behind  .bs     1                ; how many of them the last frames took too long
Keys    .bs     1
Pressed .bs     1
LastKeys .bs    1
Caught  .bs     1                ; the presses since ScanKeys
ScannedAt .bs   1                ; Ticks then
Paused  .bs     1
AtTitle .bs     1                ; 1 until its picture is there, then 2
Chosen  .bs     1                ; the line of the panel that is
FirstChoice .bs 1                ; and between which it can move
LastChoice .bs  1
MapRow  .bs     1                ; the next row of the map to draw, from 1 on. 0 without the map
MapBit  .bs     1
        .do     CHAPTER>1
MapFrom .bs     1                ; the columns that it shows, and what to add for the place of the dot
MapEnd  .bs     1
MapShift .bs    1
        .fi
        .fi
        .do     CHAPTER>2        ; in what the largest map leaves of its pages, see below
MoreRAM
        .or     WITHHER+RIVER*-$100+BLOCKS-$400
        .fi
Panel   .bs     HIGH*WIDE
PanelEnd .bs    1
PanelChanged .bs 1
        .do     AIRLESS
        .el
AirShown .bs    1                ; $ff for none
        .fi
BossShown .bs   1                ; the same
CursorAt .bs    2
CursorLeft .bs  1                ; cells left on its line
CursorLine .bs  1
TextAt  .bs     2
        .do     CHAPTER=1
Waiting .bs     DIGRAMDEPTH+1    ; five: PrintText counts on it
WaitingCount .bs 1
        .el
WAITWORDS .eq   DIGRAMDEPTH+3/2  ; both together: PrintText keeps them
Waiting .bs     WAITWORDS*2-1
WaitingCount .bs 1
        .fi
        .do     CHAPTER=1
Word    .bs     WIDE+1
        .fi
WordAt  .bs     2
PanelKept
        .do     UNDEAD
Things  .bs     MOSTTHINGS*THINGSIZE
PanelKeptEnd
        .fi
        .do     CHAPTER>2
        .do     BLOCKS-MAPCELLSUSED<*
        .er     F,"A map is on the panel"
        .fi
        .do     RIVER            ; its blocks leave next to nothing of their pages: all that would be there comes after the program
        .or     MoreRAM
        .do     SWIFTRIVER
Targets .eq     GAP1+8+38        ; nor for these, after BigRow (WIDEST)
        .el
Targets .bs     2*MOSTTHINGS
        .fi
        .el
        .do     EAST
        .or     GAP2
        .el
        .or     MoreRAM
        .fi
        .fi
        .fi

        .do     CHAPTER=2        ; behind Turned
AfterSounds .eq  *
        .or     BLOCKS+$200+MOSTBLOCKS+MOSTTHINGS+32
        .fi
Noise   .bs     2

ScriptOn .bs    1
ScriptState .bs 1
ScriptCount .bs 1
Answer  .bs     1                ; NZ for no
Blink   .bs     1
Message .bs     1                ; the panel shows one
NoControl .bs   1                ; the keys do not move him
        .do     CHAPTER=2
        .do     BLOCKS+$300<*
        .er     F,"Sounds is on what follows"
        .fi
        .or     AfterSounds
        .fi
Frozen  .bs     1                ; nor does anything else move
Faded   .bs     1
Hidden  .bs     1
Shake   .bs     1                ; frames left
        .do     PIGNONS+MANYTHINGS+THRONE
LifeToCome .bs  1               ; Ma Pignon's or the Demon's, beyond what MyLife holds
        .fi
        .do     EAST
        .do     WINDY
Blown   .bs     1                ; a fan blows him to a side
        .fi
        .do     MAZE
ShotRoutine .bs 2
Armoured .bs    1                ; which of SHOOTABLE and ARMOUR the one that is hit has
ChangesNow .bs  1                ; A or S went down since the last frame
ChangeHeld .bs  1
ChangeCaught .bs 1
EyeX    .bs     2                ; where the view looks
EyeY    .bs     2
        .el
WindCount .bs   1
Winds   .bs     10               ; MOSTWINDS times WINDSIZE
        .fi
        .do     CHAPTER=6
HasBurst .bs    1                ; a missile did, since the last turn of all that lives
        .fi
        .do     LOWER
HasBurst .bs    1
        .fi
        .do     CHAPTER=8
HalfPoint .bs   1                ; of Toroko's life
HandX   .bs     2                ; where that is what somebody has in his hand, see toroko.inc
HandY   .bs     2
HandBits .bs    1                ; which way it looks
HandThrows .bs  1                ; 1 once she has thrown it
        .fi
        .do     CHAPTER>5
GunTime .bs     1                ; until the Machine Gun shoots or loads again, see machine.inc
        .fi
        .do     CHAPTER=6
Fights  .bs     1                ; 0 unless there was a rival in the last frame
LeapsAbove .bs  1                ; so many lines higher all of Omega is drawn: where the turned columns fit again
        .fi
AimsAcross .bs  1
AimsDown .bs    1
        .fi
Chip    .bs     1
Suffix  .bs     1

CameraX .bs     2                ; pixels
CameraY .bs     1                ; tiles
RowsLeft .bs    1
Look    .bs     1                ; signed
RivalX  .bs     2                ; where Balrog is. Without him the second byte is 0
LookTime .bs    1
Mirror  .bs     1
SpriteAcross .bs 1
        .do     CHAPTER=4
WIDEST  .eq     46               ; the frog has 40, and what draws it reads up to two more
        .el
        .do     RIVER            ; and Ironhead 32
WIDEST  .eq     38
        .el
        .do     CHAPTER>4
WIDEST  .eq     30               ; the same for a Kulala, or a Sandcroc
        .el
WIDEST  .eq     28
        .fi
        .fi
        .fi
        .do     CHAPTER=1
Padded  .bs     12               ; a picture with two empty columns on each side
Turned  .bs     20               ; for each column what to keep, and what to add
BigRow  .bs     WIDEST           ; half a big picture, with empty columns on each side
        .fi
BigShape .bs    1
        .do     CHAPTER=1
WideUpper .bs   WIDESIZE         ; the turned halves of the last wide picture, see DrawSprite
WideLower .bs   WIDESIZE
        .fi
WideAt  .bs     2
Dice    .bs     1                ; a new random number for each thing that rests
        .do     CHAPTER=2
AfterBig .eq    *
        .or     BLOCKS+MOSTBLOCKS+MOSTROWS+WIDEST+WIDESIZE
        .fi
        .do     DEPTHS           ; in the third gap
        .el
BigFaces .bs    1
BigTrembles .bs 1
BigX    .bs     2
BigY    .bs     2
WalkTime .bs    1
        .fi
        .do     CHAPTER=2
        .do     BLOCKS+$100<*
        .er     F,"WalkTime is on the next table"
        .fi
        .or     AfterBig
        .fi
Inspecting .bs  1                ; he stands with his back turned
PairsLeft .bs   1

        .do     CHAPTER=1
Things  .bs     MOSTTHINGS*THINGSIZE
Shots   .bs     MOSTSHOTS*SHOTSIZE
Targets .bs     2*MOSTTHINGS     ; the THINGX+1 of all that shots may hit
        .fi
        .do     CLIFF
Targets .bs     2*MOSTTHINGS     ; see layout.inc
        .fi
        .do     FIELDS-HIGHROOM-UNDEAD
WideLower .bs   WIDESIZE
        .fi
        .do     UNDEAD
        .do     BLOCKS+$100-123<* ; GAP1
        .er     F,"The second gap is too small"
        .fi
        .fi
        .do     EAST
AfterGap2
        .do     RIVER
        .el
        .or     GAP3
        .do     DEPTHS
BigFaces .bs    1
BigTrembles .bs 1
BigX    .bs     2
BigY    .bs     2
WalkTime .bs    1
        .fi
        .fi
        .fi
        .do     CHAPTER=2        ; behind WideLower
AfterFlight .eq  *
        .or     BLOCKS+$100+MOSTBLOCKS+MOSTROWS+WIDE+1+WIDESIZE
        .fi
TargetEnd .bs   2
TargetCount .bs 1
ThisShot .bs    1                ; a copy of the shot that flies, in the order of weapon.inc
ShotWay .bs     1
ShotLevel .bs   1
ShotX   .bs     2
ShotY   .bs     2
        .bs     1
StepsLeft .bs   1
SafeTime .bs    1                ; frames in which nothing hurts him
        .do     CHAPTER=2
        .do     BLOCKS+$200<*
        .er     F,"SafeTime is on what follows"
        .fi
        .or     AfterFlight
        .fi
Seed    .bs     2
Hits    .bs     1
EnergyHeld .bs  1                ; at most, at this level
ViewLeft .bs    1
ViewTop .bs     1
Surface .bs     1
Point   .bs     2
Margins .bs     2
Slot    .bs     2                ; the one that Me is a copy of
ThingsLeft .bs  1
FrameCount .bs  1
WantedThing .bs 1
NewLook .bs     1
        .do     CHAPTER>2
NewRow  .bs     1
        .fi
        .do     CHAPTER=4
        .el
Watched .bs     2                ; the slot that the view follows, 0 for him
        .do     CLIFF
DragonX .bs     2                ; the place that it flies about
DragonY .bs     2
HomeY   .bs     2                ; the place of the Night Spirit that is at it
        .fi
        .do     FIELDS-CAVERN-THRONE
BellX   .bs     2                ; where the Orangebell is, or was last
BellY   .bs     2
BatY    .bs     2                ; the height to which the bat that is at it goes
        .fi
        .fi
        .do     MAZE             ; that is in the gap before
        .el
EyeX    .bs     2                ; where the view looks
EyeY    .bs     2
        .fi
MyRecord .bs    2                ; of my kind, in KindTable
        .do     EAST
        .do     MAZE
        .el
LastKeys .bs    1                ; and Caught, right after it
Caught  .bs     1                ; the presses since ScanKeys
ScannedAt .bs   1                ; Ticks then
Paused  .bs     1
AtTitle .bs     1                ; 1 until its picture is there, then 2
Chosen  .bs     1                ; the line of the panel that is
FirstChoice .bs 1                ; and between which it can move
LastChoice .bs  1
MapRow  .bs     1                ; the next row of the map to draw, from 1 on. 0 without the map
MapBit  .bs     1
MapFrom .bs     1                ; the columns that it shows, and what to add for the place of the dot
MapEnd  .bs     1
MapShift .bs    1
        .fi
        .do     FIELDS-HIGHROOM
WideUpper .bs   WIDESIZE
        .fi
        .do     UNDEAD
WideLower .bs   WIDESIZE
        .fi
        .do     RIVER
        .el
        .do     GAP3END<*
        .er     F,"The third gap is too small"
        .fi
        .or     GAP4
        .fi
        .fi
Me                               ; in the order of a slot
MyKind  .bs     1
MyEvent .bs     1
MyX     .bs     2
MyY     .bs     2
MyBits  .bs     1
MyFlag  .bs     1
MyPicture .bs   1                ; 0 for none
MyAct   .bs     1
MyTimer .bs     1
MyXM    .bs     1
MyYM    .bs     1
MyShock .bs     1
MyCount .bs     1
MyLife  .bs     1

MapWidth .bs    1                ; from here a copy of the StageTable record
MapHeight .bs   1
MapBlocks .bs   1
        .do     EAST
MapThings .bs   1                ; how many things
MapFrom2 .bs    1                ; what makes half tiles from the left of this part of their columns
        .fi
StageMap .bs    2
StageThings .bs 2
StageEvents .bs 2
StageName .bs   2
MapAcross .bs   1                ; blocks in a row
        .do     HASPIECES
MapLeft .bs     1                ; the first and the last block of a row that this piece has. Further right all are like the last
MapEnds .bs     1
        .fi
        .do     SHYDOG
DogIsAt .bs     2                ; the slot of the shy dog that runs
        .fi
        .do     DEEP
MapTop  .bs     1                ; the first row that this part has
        .fi

        .do     EAST
AfterGap4
        .do     RIVER
        .el
        .or     GAP5
        .fi
        .fi
; All that a save keeps, in this order. docs/SAVE-FORMAT.md describes it.
        .do     CHAPTER=5        ; behind what a wide picture is turned in: its own place has the end of the chapter
        .or     BLOCKS-MAPCELLSUSED-118-56 ; the first gap has 118 bytes
        .fi
Saved:
Stage   .bs     1
OffsetX .bs     2                ; where Quote is, in the units of player.inc
TileX   .bs     1
OffsetY .bs     2
TileY   .bs     1
Facing  .bs     1                ; 0 for right
Life    .bs     1
MaxLife .bs     1
GunLevel .bs    1                ; 0 without a gun
GunEnergy .bs   1
        .do     CHAPTER=1
Flags   .bs     FLAGCOUNT+7/8
        .el
        .do     CHAPTER=2
Flags   .bs     7
        .do     FLAGCOUNT>56
        .er     F,"There are more flags than a save holds"
        .fi
        .el
        .do     CHAPTER>5
Flags   .bs     12
        .do     FLAGCOUNT>96
        .er     F,"There are more flags than a save holds"
        .fi
        .el
Flags   .bs     13
        .do     FLAGCOUNT>104
        .er     F,"There are more flags than a save holds"
        .fi
        .fi
        .fi
ShellLevel .bs  1                ; of the Missile Launcher, 0 without it
ShellEnergy .bs 1
Shells  .bs     1                ; missiles, and how many he can carry
MostShells .bs  1
Armed   .bs     1                ; with what: 0 Polar Star, 1 Missile Launcher, 2 Fireball
        .do     CHAPTER>2
FireLevel .bs   1                ; of the Fireball, 0 without it
FireEnergy .bs  1
        .fi
        .do     CHAPTER>5
Rounds  .bs     1                ; 0, or shots of the Machine Gun and 1 if he has that instead of the Polar Star
BladeLevel .bs  1                ; for the last part
BladeEnergy .bs 1
        .fi
        .fi
        .do     HELL
Clock   .bs     2                ; tenths of a second, see ClockGoes
        .fi
SAVESIZE .eq    *-Saved
        .do     DIVIDED
        .do     FIELDS
Taken   .bs     2*THINGSPLACED+7/8 ; and which stayed behind at a seam: see there
        .el
Taken   .bs     THINGSPLACED+7/8 ; see seam.inc
        .do     CHAPTER=5
        .do     BLOCKS-MAPCELLSUSED-118<*
        .er     F,"Taken is on the first gap"
        .fi
        .or     BLOCKS+$f0       ; behind the Rules
        .fi
        .fi
        .fi
        .do     CHAPTER>1
        .do     DIVIDED
        .do     CHAPTER=5
FIRSTTAKEN .eq  13*8             ; see FindFlag
        .el
        .do     NEST+RUIN+FIELDS
        .do     CAVERN           ; 88 things have two numbers each, up to the last there is
FIRSTTAKEN .eq  10*8
        .el
        .do     DEPTHS           ; and here it is 106
FIRSTTAKEN .eq  5*8
        .el
FIRSTTAKEN .eq  12*8
        .fi
        .fi
        .el
FIRSTTAKEN .eq  Taken-Flags*8
        .fi
        .fi
        .el
        .do     UNDEAD
FIRSTTAKEN .eq  12*8
        .el
FIRSTTAKEN .eq  0
        .fi
        .fi
LIFEAT  .eq     Life-Saved
        .fi

        .do     ONCEONLY
TalkGone .bs    1                ; the scripts ask for this like for a flag, by the number GONE in the exporter: is what is heard only once over?
        .fi
        .do     CHAPTER=6
Swapped .bs     1                ; across for Me is down, see sand.inc
RollsTo .bs     2
        .fi
        .do     EAST
OldMask .bs     1
OldHook .bs     3
SavedPortB .bs  1
Ticks   .bs     1
Behind  .bs     1                ; how many of them the last frames took too long
Keys    .bs     1
Pressed .bs     1
        .do     BRISK
LeftOut .bs     1                ; so many pictures, one after the other
        .fi
        .do     MAZE-GIANT-RUIN-CLIFF-MASKED-THRONE
Wet     .bs     1
Rules:                           ; as DryRules, halved in water
GroundPush .bs  2
Friction .bs    2
JumpSpeed .bs   2
AirPush .bs     2
FallPull .bs    2
RisePull .bs    2
RunSpeed .bs    2
TopSpeed .bs    2
RULESIZE .eq    *-Rules/2
        .fi
        .do     CLIFF            ; few blocks, but the largest pieces: what is next to the panel elsewhere is in the gaps
WideLower .bs   WIDESIZE
        .fi
        .do     RIVER
        .el
        .do     GAP5END<*
        .er     F,"The fifth gap is too small"
        .fi
        .or     AfterGap4
        .fi
        .fi
        .do     HASBOOST
Fuel    .bs     1                ; of the Booster, in the original's ticks
Boosts  .bs     1                ; 1 while it pushes
        .fi
SelfX   .bs     2                ; where Quote is, in the units of thing.inc
SelfY   .bs     2
PlayerXM .bs    2                ; speeds, signed
PlayerYM .bs    2
Touching .bs    1                ; and Slopes, right after it
Slopes  .bs     1                ; bit 0-3: a floor slope $54-$57 is near
        .do     AIRLESS
        .el
Air     .bs     2
        .fi
TickPart .bs    1
WantedEvent .bs 1
        .do     CHAPTER>6
        .bs     1                ; read as a level, and not used
PuffX   .bs     2
PuffY   .bs     2
        .fi
        .do     MAZE             ; in the Labyrinth the hall has more blocks, so the other gaps are smaller
LastKeys .bs    1                ; and Caught, right after it
Caught  .bs     1                ; the presses since ScanKeys
ScannedAt .bs   1                ; Ticks then
Paused  .bs     1
AtTitle .bs     1                ; 1 until its picture is there, then 2
Chosen  .bs     1                ; the line of the panel that is
FirstChoice .bs 1                ; and between which it can move
LastChoice .bs  1
MapRow  .bs     1                ; the next row of the map to draw, from 1 on. 0 without the map
MapBit  .bs     1
MapFrom .bs     1                ; the columns that it shows, and what to add for the place of the dot
MapEnd  .bs     1
MapShift .bs    1
MapDown .bs     1                ; what to add to a row for its line there
MapLast .bs     1                ; the last row it shows, from 1 on
AroundX .bs     1                ; the tile that Around is for
AroundY .bs     1
Around  .bs     4
Kind    .bs     1
        .do     HIGHROOM         ; it has more things, and so less room here
        .el
FarX    .bs     2
FarY    .bs     2
        .fi
        .do     MAZE-WITHHER-RIVER-OUTER+CLIFF
WindCount .bs   1
Winds   .bs     WINDSIZE*MOSTWINDS
        .fi
UpdateBits .bs  1                ; what gives a thing something to do in this frame
HalfPoint .bs   1                ; of Puu Black's life, or Monster X's
        .do     CLINIC
PulledX .bs     2                ; where its bubbles are drawn to
PulledY .bs     2
        .fi
        .do     GIANT            ; see monster.inc
Monster .bs     2                ; his slot, or 0
MonsterX .bs    2
HadLife .bs     1                ; when his hatch opened
DoorsAt .bs     1
DoorsTo .bs     1
DoorsFor .bs    1
NextPort .bs    1                ; and PortTimer, right after it
PortTimer .bs   1
PartWide .bs    1
PartAt  .bs     1
PartFirst .bs   1
PartCount .bs   1
RockPage .bs    1                ; see boulder.inc
        .fi
        .do     CORE             ; see core.inc
Monster .bs     2                ; its slot, or 0
HadLife .bs     1                ; when its mouth opened
CoreRound .bs   1                ; how often it has opened since the last great wind
CoreShakes .bs  1                ; how its picture trembles
NextWisp .bs    1
CoreX   .bs     2                ; its middle, as it is drawn
CoreRows .bs    1                ; what is left of it
PartWide .bs    1
PartAt  .bs     1
PartFirst .bs   1
PartCount .bs   1
PartTop .bs     1                ; the page of the view where the next of its rows begins
PartMask .bs    1                ; which lines of that this row has, and not the next page
PartBy  .bs     1                ; the bytes of a row
        .fi
        .do     WITHHER          ; see friend.inc
HerX    .bs     2                ; who shot last
HerY    .bs     2
HerWait .bs     1                ; frames for which Curly minds that
HerBurst .bs    1                ; and for which she still shoots
HeWasAbove .bs  1                ; $ff if he was above the lowest hall in the frame before, else 0
HerLook .bs     1                ; 2 if she looks up
HerFeet .bs     1                ; what she touches
        .fi
SnakeTurn .bs   1                ; to which side the last one went first
        .fi
        .do     EAST
        .do     RIVER
        .el
        .do     DEPTHS
        .do     GAP4END<*
        .er     F,"The fourth gap is too small"
        .fi
        .do     GAP3<PanelKept
        .er     F,"The fourth gap is on the panel"
        .fi
        .el
        .do     *>$FE00
        .er     F,"The fourth gap is too small"
        .fi
        .fi
        .or     AfterGap2
        .fi
        .fi
        .do     RIVER            ; see river.inc
IronToX .bs     2                ; what he swims after
IronToY .bs     2
        .fi
        .do     CORE             ; see core.inc and base.inc
CoreToX .bs     2                ; where it goes
CoreToY .bs     2
WaterY  .bs     2                ; where the water begins, as MyY. At $7e00 there is none
WaterFine .bs   2                ; the same in 1/128 of a pixel from 5 tiles above the room
WaterRests .bs  2                ; and what it bobs about
        .fi
        .do     MAZE
        .el
AroundX .bs     1                ; the tile that Around is for
AroundY .bs     1
Around  .bs     4
Kind    .bs     1
FarX    .bs     2
FarY    .bs     2
        .fi
        .do     MAZE
        .el
        .do     DRY
        .el
Wet     .bs     1
        .fi
        .do     DRY
        .el
        .do     CHAPTER=2        ; what fits into the gaps between the tables is there, for it has no other room left
AfterRules .eq  *
        .or     BLOCKS-MAPCELLSUSED-16
        .fi
Rules:                           ; as DryRules, halved in water
GroundPush .bs  2
Friction .bs    2
JumpSpeed .bs   2
AirPush .bs     2
FallPull .bs    2
RisePull .bs    2
RunSpeed .bs    2
TopSpeed .bs    2
        .do     CHAPTER=5
        .do     BLOCKS+$f0<*
        .er     F,"The Rules are on OldMask"
        .fi
        .fi
RULESIZE .eq    *-Rules/2
        .do     CHAPTER=2
        .do     BLOCKS-MAPCELLSUSED<*
        .er     F,"Rules is on what follows"
        .fi
        .or     AfterRules
        .fi
        .fi
        .fi
        .do     CHAPTER=6
BigRow  .bs     WIDEST           ; half a big picture, with empty columns on each side
        .fi
        .do     EAST
        .do     RIVER
        .el
        .do     *>$FC00
        .er     F,"The second gap is too small"
        .fi
        .do     VILLAGE
        .or     MoreRAM
        .el
        .or     AfterThings
        .fi
        .fi
        .fi
        .do     CHAPTER>6
        .do     SWIFTRIVER            ; the program leaves no room after it
BigRow  .eq     GAP1+8
        .el
BigRow  .bs     WIDEST
        .fi
        .fi
        .do     FIELDS-UNDEAD
Targets .bs     2*MOSTTHINGS     ; see layout.inc
        .fi
        .do     HIGHROOM         ; the shaft has so many rows that there is no room for these in the gaps
WideUpper .bs   WIDESIZE
WideLower .bs   WIDESIZE
FarX    .bs     2
FarY    .bs     2
        .fi
        .do     CAVERN
; See ride.inc.
BatRow  .bs     2                ; see lastcave.inc
BatCell .bs     1
SolidCount .bs  1
Solids  .bs     22               ; MOSTSOLIDS times 2
SolidAt .bs     2                ; the slot of the one that is looked at
SolidYM .bs     2
SolidDown .bs   1                ; and SolidUp, right after it
SolidUp .bs     1
SolidAcross .bs 1
IsLeft  .bs     1                ; $FF if he is
IsHigher .bs    1
FarAcross .bs   2
FarDown .bs     2
TouchedLast .bs 1                ; what he touched in the tick before
TicksNow .bs    1                ; how many of the original's this frame has
RideYM  .bs     2                ; of the rocket, in the original's units a tick
RideWait .bs    2
RideLow .bs     1
RideFloor .bs   2                ; where it began
        .fi
        .do     THRONE
TicksNow .bs    1                ; how many of the original's this frame has
        .do     FALLING
; See fall.inc.
BlocksIn .bs    1                ; ticks since the last block, or where the count began. 0: none has come yet
RiderX  .bs     2                ; where he sits on the dragon
RiderY  .bs     2
        .fi
        .do     DESCENT
BlocksIn .bs    1                ; see hell.inc
ButeGain .bs    1                ; for all that fly by themselves in this frame
ButePicture .bs 1
ButeLooks .bs   1
ButeSides .bs   2                ; the columns that one reaches
        .fi
        .do     DEPTHS
OpenCount .bs   1                ; see depths.inc
MarkedOpen .bs  2*34
        .fi
        .do     FILM
; See film.inc.
RollOn  .bs     1                ; 1: the names go by
RollTime  .bs   1                ; since the last row
RollAt  .bs     2                ; the next row
TextEnded .bs   2                ; where the last text that was printed ended
CarrierX .bs    2                ; whom the two hold on to
CarrierY .bs    2
        .fi
        .do     BALLOS-FILM
HisTurn .bs     1                ; see ballos.inc
HisLife .bs     1
HisGoal .bs     2
        .fi
        .do     ORB
; See orb.inc. All up to PlateRing begins with 0.
WhichTall .bs   1                ; below $80 for a picture of 24 lines
WideHead .bs    WIDESIZE         ; as WideUpper
OrbShown .bs    1                ; 1: he is there, 2: he is broken open
OrbX    .bs     2                ; his middle, 32 to a pixel
OrbY    .bs     2
OrbXM   .bs     2                ; 512 to a pixel and tick
OrbYM   .bs     2
OrbLife .bs     2                ; quarters of the original's
OrbLost .bs     1                ; so much of it his parts have lost in this frame
OrbHops .bs     1
OrbOpens .bs    1                ; his eyes are to be open
OrbLid  .bs     1                ; 0: they are shut, ORBOPEN: they are open
OrbDead .bs     1                ; he has lost it all, and his event is to run
OrbShock .bs    1                ; frames that he shows a hit
OrbWay  .bs     1                ; 0: left, 1: up, 2: right, 3: down
OrbBeat .bs     2                ; ticks since he has called the last ones
OrbPage .bs     1                ; where he begins in the view
OrbLastAct .bs  1
HerKeys .bs     1                ; what has been pressed since Curly's last turn
NearCount .bs   1                ; see ListNears
Nears   .bs     MOSTNEARS+MOSTNEARS
EyesDo  .bs     1                ; see EyesTurn
EyesOpen .bs    1                ; is one of the eight open?
EyesOpenNext .bs 1
RingCount .bs   1                ; the next one's number
SpikesCome .bs  1
SpikesAt .bs    1                ; so many pairs of columns have spikes
SpikeWait .bs   1
DevilWait .bs   1
StandsOn .bs    2                ; the slot of what holds him up
EyeTurn .bs     2                ; how far the ring of eyes has turned, of 512
EyeFar  .bs     2                ; quarters of a pixel
PlateTurn .bs   2                ; the plates' ring: of 1024
PlateFar .bs    2                ; 0: there are none
PlateRing .bs   20               ; ten sines, as places from the middle: see RingOf
EyeRing .bs     20
OrbWait .bs     2                ; ticks of this act
PartWide .bs    1                ; see part.inc
PartAt  .bs     1
PartFirst .bs   1
PartCount .bs   1
SolidCount .bs  1                ; see hard.inc
Solids  .bs     28               ; MOSTSOLIDS times 2
SolidAt .bs     2
SolidYM .bs     2
SolidDown .bs   1                ; and SolidUp, right after it
SolidUp .bs     1
SolidAcross .bs 1
IsLeft  .bs     1
IsHigher .bs    1
FarAcross .bs   2
FarDown .bs     2
TouchedLast .bs 1
        .fi
        .do     HELL
ClockPart .bs   1                ; and ticks
ClockShown .bs  2                ; see ShowClock
        .fi
        .do     UNDEAD+FALLING+HELL
        .el
; See throne.inc.
HerX    .bs     2                ; where Misery is
HerY    .bs     2
HerAct  .bs     1                ; and what she does
HerTurn .bs     1                ; how often since the last block
HerNext .bs     1                ; the column where she will be seen again
HerLife .bs     2                ; what she had when she began to hover
        .fi
        .do     KINGS
WaveDown .bs    2                ; how far a wave is below the middle of its circle
CutAway .bs     1                ; so many of the three rows of the swollen Doctor are gone, from above
WhichTall .bs   1                ; below $80 for a picture of 24 lines
WideHead .bs    WIDESIZE         ; as WideUpper
        .fi
        .fi

; 8 pages of 96 columns, bit 0 at the top. Each has 8 spare columns after it,
; which are also the 8 to the left of the next one.
STRIDE  .eq     104
        .bs     8
        .do     UNDEAD
        .bs     13               ; the title's picture is unpacked to Frame, and must not reach it
ClearFrom .eq   TitleEnd
        .do     TitleEnd>*
        .er     F,"The title's picture reaches Frame"
        .fi
        .fi
        .do     BRISK            ; so that a pair of bytes is never on two pages: see CompareRun
        .do     */2*2<*
        .bs     1
        .fi
        .fi
Frame   .bs     832
        .bs     8
        .do     ONCEONLY
LCDShadow .bs   768              ; what the LCD had: here only the talk that is kept there
        .fi
RamEnd:

; Fixed places at the top of memory.
        .do     CHAPTER=1
MapCells .eq    BLOCKS-900       ; right before the tables, see LoadStage
Kept    .eq     BLOCKS-$600      ; two pages of turned pictures, see DrawSprite
        .el
MapCells .eq    BLOCKS-MAPCELLSUSED
        .fi
        .do     CHAPTER=2
Kept    .eq     BLOCKS-$400
        .fi
        .do     CHAPTER=3
Kept    .eq     BLOCKS-$600
        .fi
        .do     CHAPTER>3
        .do     WITHHER+RIVER    ; their pieces are the largest
Kept    .eq     BLOCKS-$600
        .el
Kept    .eq     BLOCKS-$500      ; one page of them
        .fi
        .fi
        .do     CHAPTER=1
RowLow  .eq     BLOCKS+224       ; after the last block's tile, as is RowHigh
RowHigh .eq     RowLow+$100
        .fi
        .do     CHAPTER=2
; What the blocks leave of their four pages. LoadStage unpacks over the first two of these.
RowLow  .eq     BLOCKS+MOSTBLOCKS
BigRow  .eq     RowLow+MOSTROWS  ; half a big picture, with empty columns on each side
; The turned halves of the last wide picture, see DrawSprite. LoadStage writes tiles over them: they
; are no address of a picture, so nothing takes that for one.
WideUpper .eq   BigRow+WIDEST
RowHigh .eq     RowLow+$100
Word    .eq     RowHigh+MOSTROWS
WideLower .eq   Word+WIDE+1
Origins .eq     RowLow+$200      ; see seam.inc
Padded  .eq     Origins+MOSTTHINGS ; a picture with two empty columns on each side. They stay empty
Turned  .eq     Padded+12        ; for each column what to keep, and what to add
Targets .eq     RowLow+$300      ; the THINGX+1 of all that shots may hit
        .do     MOSTROWS+WIDEST+WIDESIZE+MOSTBLOCKS>256
        .er     F,"There are more blocks than leave room for WideUpper"
        .fi
        .do     3*MOSTBLOCKS>$200
        .er     F,"A map unpacks over Origins"
        .fi
        .fi
        .do     CHAPTER>2
        .in     game/layout.inc
        .fi
