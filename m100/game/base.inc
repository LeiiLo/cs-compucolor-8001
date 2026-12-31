; What the Dark Place and the hall before the Core have. Each routine moves Me by a frame, as in enemies.inc.
; Shutters, and the lift. They only move while a script holds him, so where one stands still there are tiles of rock behind it, which stop
; him and all that flies. The scripts' act 10 is 11 when it goes up and 13 down, for as long as they wait; then 0 or 20 ends it, or 1, which leaves
; it open. Its place is its middle.
ENDSSHUT .eq    20
LEFTOPEN .eq    -24*32           ; where the small ones are when he comes after they were opened
OPENROW .eq     15               ; above it there is the rock into which they go
ActShutter:
ActLift:
        lda     MyAct
        cpi     1
        jz      ShutterSeen
        jc      ShutterShuts
        cpi     ENDSSHUT
        jz      ShutterEnds
        mvi     c,TILEOPEN
        lda     MyTimer
        ora     a
        cz      BehindIt
        lxi     h,MyTimer
        inr     m
        lda     MyCount          ; a quarter of a pixel in each tick, 16 of them in 5 frames
        adi     16
        lxi     d,8
        lxi     h,0
ShutterTicks:
        dad     d
        sui     5
        cpi     5
        jnc     ShutterTicks
        sta     MyCount
        lda     MyAct
        cpi     13
        cnz     Negate
        xchg
        lhld    MyY
        dad     d
        shld    MyY
        lda     MyKind
        cpi     KIND184
        jnz     ShutterSeen
        lda     MyTimer          ; the large one shakes the ground
        ani     3
        cz      ShakeHouse
ShutterSeen:
        xra     a
        jmp     ShowPicture
ShutterEnds:
        lda     MyKind
        cpi     KIND184
        jz      ShutterShuts
        mvi     c,TILEOPEN
        call    BehindIt
        lhld    MyY
        lxi     d,LEFTOPEN
        dad     d
        shld    MyY
        mvi     a,1
        sta     MyAct
        jmp     ShutterSeen
ShutterShuts:
        mvi     a,1
        sta     MyAct
        lhld    MyY              ; on whole tiles
        lxi     d,128
        dad     d
        mvi     l,0
        mov     a,h
        ani     $fe
        mov     h,a
        shld    MyY
        mvi     c,TILESHUT
        call    BehindIt
        jmp     ShutterSeen
BetweenTiles:
        mov     a,m
        ori     1
        mov     m,a
        ret
; Make the tiles behind Me C: one of the lift's, two below each other, or two of those.
BehindIt:
        lda     MyX+1
        rar                      ; no carry comes here
        ani     $7f
        mov     b,a
        mov     e,c
        lxi     h,MyY+1
        mov     a,m
        rar
        ani     $7f
        mov     c,a
        cpi     OPENROW
        rc
        call    OneBehind
        cpi     KIND186
        rz
        lxi     h,MyY+1          ; the middle of two
        call    BetweenTiles
        inr     c
        call    OneBehind
        cpi     KIND185
        rz
        lxi     h,MyX+1
        call    BetweenTiles
        inr     b
        call    OneBehind
        dcr     c
OneBehind:
        push    b
        push    d
        mov     a,e
        call    SetTile
        pop     d
        pop     b
        lda     MyKind
        ret

; A robot waits, blinks, or goes up in smoke.
ActRobot:
        lda     MyAct
        cpi     10
        jz      RobotGoes
        jc      ShowPicture      ; act 0 is picture 0
        lda     FrameCount
        rar
        rar
        ani     1
        jmp     ShowPicture
RobotGoes:
        mvi     a,SND72
        call    SmokeHere
        call    SmokeHere
        jmp     RemoveMe

; The Doctor comes out of nothing (40), floats up by two tiles and hangs there, and goes again (30).
DOCTORGOES .eq  30               ; acts
DOCTORFADES .eq 20               ; frames
FLOATPULL .eq   5
FLOATLIMIT .eq  30               ; six pulls, one more than he may have
ActDoctor:
        xra     a
        call    ShowPicture
        lda     MyAct
        cpi     DOCTORGOES
        jc      DoctorFloats
        lxi     h,MyTimer
        mov     a,m
        inr     m
        ora     a
        mvi     a,DOCTORFADES
        jz      BlinksFor
        cmp     m
        rnz
        lda     MyAct
        cpi     DOCTORGOES
        jz      RemoveMe
        xra     a
        sta     MyAct
        lda     MyY+1
        sui     5
        sta     MyCount          ; about where he hangs
DoctorFloats:
        lda     MyCount
        lxi     h,MyY+1
        cmp     m
        lxi     h,MyYM
        mvi     a,FLOATPULL
        jnc     FloatsWith
        mvi     a,-FLOATPULL&$ff
FloatsWith:
        add     m
        cpi     FLOATLIMIT
        jz      Drift
        cpi     -FLOATLIMIT&$ff
        jz      Drift
        mov     m,a
        jmp     Drift

        .in     game/rope.inc

; The water of a room is a thing: nothing is to be seen where it is, but its height is that of the water. Once a tick it is pulled to where
; it rests, or to the top of the room, by 4 of the original's units, which are 1 here.
BOBS    .eq     10               ; acts, as the scripts say them: to and fro by a tile
SWELLS  .eq     20               ; by 4, and after 20 seconds
WELLSUP   .eq     22               ; up to 4 tiles below the top of the room, or until the Core blows
FLOODS  .eq     30               ; for ever
FINEFROM .eq    5*2048           ; the place of WaterFine that is the room's upper end

SWELLSFOR .eq   156              ; every second frame
ActWater:
        lda     MyAct
        ora     a
        jnz     WaterGoes
        mvi     a,BOBS
        sta     MyAct
        lhld    MyY
        dad     h
        dad     h
        lxi     d,FINEFROM
        dad     d
        shld    WaterFine
        shld    WaterRests
        mvi     a,127
        sta     MyYM
WaterGoes:
        lda     MyCount          ; as he does, 16 ticks in 5 frames
        adi     16
WaterTicks:
        sui     5
        jc      WaterDone
        push    psw
        call    WaterTick
        pop     psw
        jmp     WaterTicks
WaterDone:
        adi     5
        sta     MyCount
        lhld    WaterFine
        mvi     b,2
WaterHalf:
        mov     a,h
        ora     a
        rar
        mov     h,a
        mov     a,l
        rar
        mov     l,a
        dcr     b
        jnz     WaterHalf
        lxi     d,FINEFROM/-4
        dad     d
        shld    WaterY
        shld    MyY
        lda     MyAct
        cpi     SWELLS
        jz      SwellsAnew
        cpi     WELLSUP
        jz      HasRisen
        cpi     SWELLS+1
        rnz
        lda     FrameCount
        rar
        rc
        mvi     b,SWELLSFOR
        call    MyTime
        rc
        mvi     a,WELLSUP
        sta     MyAct
        ret
HasRisen:
        lda     WaterY+1
        cpi     4*2
        jc      SwellsAnew
        ral
        jc      SwellsAnew
        lhld    Monster
        mov     a,h
        ora     a
        rz
        lxi     d,THINGACT
        dad     d
        mov     a,m
        cpi     ITBLOWS
        rnz
SwellsAnew:
        lxi     h,SWELLS+1       ; and MyTimer, right after it
        shld    MyAct
        ret

WaterTick:
        lda     MyAct
        cpi     BOBS
        lxi     b,64*256+192     ; how fast it is at most down, and up
        jz      WaterMost
        cpi     FLOODS
        mvi     c,128
        jz      WaterMost
        mvi     b,127
WaterMost:
        lhld    WaterRests
        cpi     WELLSUP
        jc      KnowRest
        lxi     h,FINEFROM
KnowRest:
        xchg
        lhld    WaterFine
        mov     a,l              ; is it above that?
        sub     e
        mov     a,h
        sbb     d
        lda     MyYM
        jnc     WaterUp
        cmp     b
        jz      WaterMoves
        inr     a
        jmp     NotTooFast
WaterUp:
        cmp     c
        jz      WaterMoves
        dcr     a
NotTooFast:
        ora     a
        jm      UpNotTooFast
        cmp     b
        jc      WaterMoves
        mov     a,b
UpNotTooFast:
        cmp     c
        jnc     WaterMoves
        ora     a
        jp      WaterMoves
        mov     a,c
WaterMoves:
        sta     MyYM
        mov     e,a
        ral
        sbb     a
        mov     d,a
        dad     d
        shld    WaterFine
        ret

; Carry: Me is in the water.
AmIUnder:
        lhld    MyY
        jmp     IsUnder

; A wavy line across the view where the water begins, four dots up and four down, and a few dots below it where there is nothing else.
DrawWater:
        lhld    WaterY
        inr     h                ; the middle of a tile
        mov     a,l
        rlc
        rlc
        ani     3
        mov     b,a
        mov     a,h
        ora     a
        rar                      ; the tile, and which half of it
        jnc     WaterHigh
        inr     b
        inr     b
        inr     b
        inr     b
WaterHigh:
        mov     c,a
        mov     a,h
        ral                      ; it can be above the room
        mov     a,c
        jnc     WaterBelowTop
        ori     $80
WaterBelowTop:
        lxi     h,CameraY
        sub     m
        mov     c,a              ; C = its page in the view, if it is one
        inr     b
        mvi     a,$80
WaterBit:
        rlc
        dcr     b
        jnz     WaterBit
        mov     b,a              ; B = its line there
        mov     a,c
        mvi     d,4
        call    DrawWave
        mov     a,b
        rlc
        push    b
        mov     b,a
        mov     a,c
        jnc     WaveOnPage
        inr     a
WaveOnPage:
        mvi     d,0
        call    DrawWave
        pop     b
        lda     CameraX
        cma
        inr     a
        mov     e,a              ; where the dots of a page are
NextDots:
        mov     a,e
        adi     5
        ani     15
        mov     e,a
        inr     c
        mov     a,c
        ora     a
        jm      NextDots
        cpi     8
        rnc
        push    d
        push    d
        call    PageOfView
        pop     d
        mvi     d,0
        dad     d
        mvi     e,16
        mvi     d,6
NextWaterDot:
        mov     a,m
        ora     a
        jnz     WaterDotHidden
        mov     m,b
WaterDotHidden:
        mov     a,e
        call    AddToHL
        dcr     d
        jnz     NextWaterDot
        pop     d
        jmp     NextDots

; Four dots of every eight in the lines B of page A of the view, from D in the room on.
DrawWave:
        cpi     8
        rnc
        push    b
        push    d
        call    PageOfView
        pop     d
        lda     CameraX
        add     d
        ani     7
        cma
        mov     e,a
        mvi     d,$ff
        inx     d
        dad     d                ; there are 8 bytes on either side of what is seen
        lxi     d,5
        mvi     c,13
NextWave:
        mov     a,m
        ora     b
        mov     m,a
        inx     h
        mov     a,m
        ora     b
        mov     m,a
        inx     h
        mov     a,m
        ora     b
        mov     m,a
        inx     h
        mov     a,m
        ora     b
        mov     m,a
        dad     d
        dcr     c
        jnz     NextWave
        pop     b
        ret
