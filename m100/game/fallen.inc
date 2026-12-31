; The falling island goes on here: who is on it. Its beginning is fall.inc.
; Carry if the thing whose THINGX+1 HL points to goes on however far it is from him: the blocks and
; their smoke, which would fill all places, and the lines, which follow him.
GoesOnFar:
        push    h
        dcx     h
        dcx     h
        dcx     h
        mov     a,m
        pop     h
        cpi     KIND4
        stc
        rz
        cpi     KIND46
        stc
        rz
        cpi     KIND254          ; and all kinds after it: the helicopter, blocks, clouds and what lets them go
        cmc
        ret

; MyTimer goes on by the ticks of this frame. No carry if that made C of them, which are taken away.
TicksGo:
        lxi     h,MyTimer
        lda     TicksNow
        add     m
        mov     m,a
        sub     c
        rc
        mov     m,a
        ret

; Sue. 0: she stands, 3: she walks, 10: she lies there, 11: she waves, 30: she runs, 40: she leaps, 41: she is in the air.
SUEWALKS .eq    26               ; a pixel a tick
SUERUNS .eq     51
SUELEAPS .eq    -51&$ff
SUEFALLS .eq    10
ActSue:
        lda     MyAct
        ora     a
        jz      SueStands
        cpi     10
        mvi     b,SUEWALKS
        jc      SueGoes
        mvi     b,3
        jz      SueKeeps
        cpi     11
        jz      SueWaves
        cpi     40
        mvi     b,SUERUNS
        jc      SueGoes
        jnz     SueFlies
        inr     a
        sta     MyAct
        mvi     a,SUELEAPS
        sta     MyYM
SueFlies:
        mvi     a,1
        call    ShowPicture
        lda     MapHeight        ; there is nothing below
        add     a
        mov     b,a
        lda     MyY+1
        cmp     b
        jnc     RemoveMe
        jmp     SueDrops
SueWaves:
        lda     FrameCount
        ani     4
        mvi     b,0
        jz      SueKeeps
        mvi     b,4
SueKeeps:
        mov     a,b
SueStands:
        call    ShowPicture
        xra     a
        sta     MyXM
SueDrops:
        mvi     c,SUEFALLS
        jmp     FallMe
SueGoes:
        lda     MyBits
        ani     FACESRIGHT
        mov     a,b
        jnz     SueGoesRight
        call    Negate8
SueGoesRight:
        sta     MyXM
        lda     FrameCount
        rrc
        ani     1
        call    ShowPicture
        jmp     SueDrops
Negate8:
        cma
        inr     a
        ret

; Momorin. 3: her mouth is open.
ActMomorin:
        lda     MyAct
        cpi     3
        mvi     a,2
        jz      ShowPicture
        xra     a
        jmp     ShowPicture

; Itoh. 40: a little leap, 50: he goes to the right for 32 ticks. After both his arms are up; 10: they are not.
ActItoh:
        mvi     c,SUEFALLS
        lda     MyAct
        cpi     40
        mvi     b,0
        jc      ItohStands
        jz      ItohLeaps
        inr     b
        cpi     50
        jnz     ItohStands
        mvi     c,33
        call    TicksGo
        mvi     a,SUEWALKS
        jc      ItohGoes
        mvi     a,42
        sta     MyAct
        xra     a
ItohGoes:
        sta     MyXM
        lda     FrameCount
        rrc
        ani     1
        jmp     ItohShows
ItohLeaps:
        inr     a
        sta     MyAct
        mvi     a,-26&$ff
        sta     MyYM
ItohStands:
        xra     a
        sta     MyXM
        mov     a,b
ItohShows:
        call    ShowPicture
        jmp     SueDrops

; The helicopter is part of the map. The one on the ground has flown away once this is a thing at all; the other, high above, is there while a scene shows it.
; It is 8 tiles by 4, from 4 to the left of and 3 above its place.
ActHelicopter:
        lda     Stage            ; in each piece anew: 0 is not one of them
        lxi     h,MyAct
        cmp     m
        rz
        cpi     STAGEBLCNY26
        jnz     WipesIt
        lda     ScriptOn
        ora     a
        rnz
        lda     Stage
WipesIt:
        mov     m,a
        lda     MyX+1
        rrc
        ani     $7f
        sui     4
        mov     b,a
        lda     MyY+1
        rrc
        ani     $7f
        sui     3
        mov     c,a
        mvi     d,4
WipesRow:
        push    b
        push    d
        call    PeekKeys         ; a row takes 20 ms
        pop     d
        pop     b
        mvi     e,8
        push    b
WipesTile:
        push    b
        push    d
        mvi     a,TILEEMPTY
        call    SetTile
        pop     d
        pop     b
        inr     b
        dcr     e
        jnz     WipesTile
        pop     b
        inr     c
        dcr     d
        jnz     WipesRow
        jmp     PeekKeys

; He as somebody else sees him. 10: he comes, with a bang. 60: he falls out of the sky. With a speed he is on the dragon's back.
SINKSBY .eq     30
ActPlayer:
        lda     MyXM
        ora     a
        jnz     PlayerRides
        lxi     h,MyAct
        mov     a,m
        cpi     60
        jz      PlayerSinks
        cpi     10
        jnz     PlayerShows
        mvi     m,1
        mvi     a,SND71
        call    SmokeHere
        call    SmokeHere
PlayerShows:
        xra     a
        jmp     ShowPicture
PlayerSinks:
        lhld    MyY
        lxi     d,SINKSBY
        dad     d
        shld    MyY
        lxi     h,MyX
        lda     FrameCount
        ani     1
        jz      PlayerShows
        mov     a,m
        xri     64
        mov     m,a
        jmp     PlayerShows
PlayerRides:
        lhld    RiderX
        shld    MyX
        lhld    RiderY
        shld    MyY
        jmp     PlayerShows

; The dragon. 30: he comes to sit on it, 10: it hovers, about a place one tile above.
HOVERFAST .eq   40
ActDragon:
        lxi     h,MyBits         ; he flies to the right only
        mov     a,m
        ori     FACESRIGHT
        mov     m,a
        lhld    MyX
        lxi     d,8*32
        dad     d
        shld    RiderX
        lhld    MyY
        lxi     d,-8*32
        dad     d
        shld    RiderY
        lxi     h,MyAct
        mov     a,m
        cpi     30
        jnz     DragonHovers
        mvi     m,31
        lxi     d,1
        mvi     a,KIND150
        jmp     SendThing
DragonHovers:
        cpi     10
        jc      DragonRests
        cpi     30
        jnc     DragonRests
        lda     MyAct
        cpi     11
        jz      DragonGoesOn
        inr     m
        lda     MyY+1
        sui     2
        sta     MyCount
DragonGoesOn:
        lxi     b,HOVERFAST*256+1
        call    SwingBack
        call    Drift
        lda     FrameCount
        rrc
        ani     1
        inr     a
        jmp     ShowPicture
DragonRests:
        xra     a
        jmp     ShowPicture

; Clouds. This one lets them go: upwards, or if it faces right to the left, one in five frames. Each is far or near, that is small and slow or not.
CLOUDEVERY .eq  5
ActClouds:
        lxi     h,MyTimer
        dcr     m
        rp
        mvi     m,CLOUDEVERY-1
        call    StoreMe
        lxi     h,MyX
        lda     MyBits
        ani     FACESRIGHT
        push    psw
        jz      AnyColumn
        lxi     h,26*512
        shld    MyX
        lxi     h,9*512
        shld    MyY
        lxi     h,MyY
AnyColumn:
        push    h
        call    Random
        pop     h
        ani     15               ; up to 8 tiles either way
        add     a
        sui     15
        inx     h
        add     m
        mov     m,a
        call    Random
        mov     c,a
        ani     3
        mov     e,a
        mvi     d,0
        lxi     h,CloudSpeeds
        dad     d
        mov     e,m
        cpi     2
        mvi     b,KIND295
        jnc     CloudIsBig
        mvi     b,KIND1295
CloudIsBig:
        pop     psw
        jnz     SendStored       ; E is across
        mov     d,e
        mvi     e,0
        jmp     SendStored
CloudSpeeds .db -26&$ff,-51&$ff,-51&$ff,-102&$ff
ActCloud:
        lda     MyY+1
        ora     a
        jm      RemoveMe
        lda     MyX+1
        cpi     12*2
        jc      RemoveMe
        jmp     Drift
