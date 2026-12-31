; The King's Table: the Doctor, 256 as long as he looks away, 263, and 267 when the crystal has made him swell. The crystal is 257; his waves 264, a spark of them 265,
; his balls 266, the red bats 269, blood 270. They do as in the original, whose ticks MyTimer counts. HerX, HerY = what the crystal flies after, HerAct = what he does,
; HerTurn = how often he did it, HerLife = what he had when he began to wait.
MOREFORHIM .eq  300-255          ; he has 300, and MyLife at most 255
FEWATONCE .eq   MOREFORHIM
FALLS   .eq     20               ; faster by that in each frame
RISESBY   .eq     10
QUICK   .eq     77               ; three pixels a tick
TWICE   .eq     51               ; and two of them

        .in     game/acts.inc
; Another life begins: act 1, and he is as he was at first.
BeginsWhole:
        mvi     a,MOREFORHIM
        sta     LifeToCome
        lxi     h,1
        shld    MyAct
        dcr     l
        mov     a,l
        sta     HerTurn
        sta     CutAway
        jmp     IsNoTarget
IsBeaten:
        xra     a
        sta     LifeToCome
        sta     MyXM
        jmp     IsNoTarget

; Before the fight. 0: he stands with his back to him, 1: he laughs, 2: he turns round, 3: the crystal comes out of his hand, 4: he laughs again.
ActLooksAway:
        lda     MyAct
        ora     a
        jnz     LooksOn
        mvi     a,1
        sta     MyAct
        lxi     h,0
        shld    HerX             ; nobody for the crystal to follow
        lhld    MyY
        lxi     d,-8*32
        dad     d
        shld    MyY
LooksOn:
        lda     MyAct
        dcr     a
        mvi     b,5
        jz      LooksSo
        dcr     a
        mvi     b,0
        jz      LooksSo
        inr     b
        dcr     a
        jnz     LooksSo
        mvi     a,4
        sta     MyAct
        lhld    MyX
        push    h
        lxi     d,-14*32
        dad     d
        shld    MyX
        lhld    MyY
        push    h
        lxi     d,-16*32
        dad     d
        shld    MyY
        lxi     d,0
        mvi     a,KIND257
        call    SendThing
        pop     h
        shld    MyY
        pop     h
        shld    MyX
        mvi     b,1
LooksSo:
        mov     a,b
        jmp     ShowPicture

; 0, 1: he is not there yet, 2: he appears, 3: he falls, 4: he waits, raises his arm and throws the waves, 5, 6: he gathers strength in the air, 7: he has let the balls go,
; 8: he vanishes, 10: he is gone, 11: he comes, 12: he is beaten and falls, 13: he trembles on the ground.
ActDoctor:
        lxi     h,DoctorDone
        push    h
        lxi     h,DoctorActs
        lda     MyAct
        jmp     DoesAct
DoctorActs .dw  DoctorHides,DoNothing,DoctorAppears,DoctorFalls,DoctorWaits,DoctorGathers,DoctorShakes,DoctorRests
        .dw     DoctorVanishes,DoNothing,DoctorGone,DoctorComes,DoctorBeaten,DoctorTrembles
DoctorDone:
        call    HasTheRest
        lda     MyAct
        sta     HerAct
        cpi     3
        jnc     CrystalComes
        ret

DoctorHides:
        xra     a
        sta     MyPicture
        jmp     BeginsWhole
DoctorAppears:
        xra     a
        call    BlinksSo
        mvi     c,51
        call    TicksGo
        rc
        mvi     l,3
        jmp     ActNow
DoctorFalls:
        call    CanBeShot
        mvi     c,FALLS
        call    FallMe
        ani     FLOOR
        rz
        mvi     l,4
        call    NowAct
        call    NoteLife
        xra     a
        call    ShowPicture
        jmp     LooksAtHim
DoctorWaits:
        lda     MyTimer
        cpi     49
        jnc     WaitsLess
        mvi     a,20
        call    HasLost
        jnc     WaitsLess
        mvi     a,49
        sta     MyTimer
WaitsLess:
        mvi     c,50
        call    ReachesTick
        jnc     RaisedIt
        call    LooksAtHim
        mvi     a,1
        call    ShowPicture
RaisedIt:
        mvi     c,80
        call    ReachesTick
        cc      ThrowsWaves
        mvi     c,120
        call    ReachesTick
        mvi     a,0
        cc      ShowPicture
        lda     MyTimer
        cpi     131
        jc      WaitsOn
        mvi     a,50
        call    HasLost
        jc      GoesAway
WaitsOn:
        mvi     c,161
GoesAfter:
        call    TicksGo
        rc
        jmp     BeginsToGo
GoesAway:
        xra     a
BeginsToGo:
        mvi     l,8
        call    ActNow
        call    IsNoTarget
        mvi     a,SND29
        ret
; Two go from before him, half a turn apart. YM is where on its circle each begins.
ThrowsWaves:
        mvi     a,2
        call    ShowPicture
        mvi     a,SND25
        lhld    MyX
        push    h
        lxi     d,16*32
        >WHICHWAY
        mvi     c,1
        jnz     WavesToRight
        lxi     d,-16*32
        mvi     c,-1&$ff
WavesToRight:
        dad     d
        shld    MyX
        mov     e,c
        mvi     d,0
        push    d
        mvi     a,KIND264
        call    SendThing
        pop     d
        mvi     d,$80
        mvi     a,KIND264
        call    SendThing
        pop     h
        shld    MyX
        ret

DoctorGathers:
        call    CanBeShot
        call    ActAfter
DoctorShakes:
        mvi     a,3
        call    ShowPicture
        call    Trembles
        mvi     c,51
        call    TicksGo
        rc
        mvi     l,7
        call    ActNow
        mvi     a,4
        call    ShowPicture
        mvi     a,SND101
        mvi     b,0
        mvi     c,15
SendsBall:
        push    b
        lxi     h,BallSpeeds
        dad     b
        mov     d,m
        lxi     b,4              ; the cosine
        dad     b
        mov     e,m
        mvi     a,KIND266
        call    SendThing
        pop     b
        dcr     c
        jp      SendsBall
        ret
; Two pixels a tick, by sixteenths of a turn from half a sixteenth on.
BallSpeeds .db  10,28,43,50,50,43,28,10,-10&$ff,-28&$ff,-43&$ff,-50&$ff,-50&$ff,-43&$ff,-28&$ff,-10&$ff,10,28,43,50
DoctorRests:
        mvi     c,51
        jmp     GoesAfter

DoctorVanishes:
        xra     a
        call    BlinksSo
        mvi     c,9
        call    TicksGo
        rc
        mvi     l,10
        call    ActNow
        xra     a
        sta     MyPicture        ; he goes there unseen: columns 5 to 35, rows 5 to 7
        call    Random
        ani     31
        cpi     31
        jc      IsHisColumn
        xra     a
IsHisColumn:
        adi     5
        add     a
        mov     h,a
        mvi     l,0
        shld    MyX
NotHisRow:
        call    Random
        ani     3
        jz      NotHisRow
        adi     4
        add     a
        mov     h,a
        mvi     l,0
        shld    MyY
        ret
DoctorGone:
        mvi     c,41
        call    TicksGo
        rc
        mvi     l,11
        call    ActNow
        xra     a
        sta     MyYM
        jmp     LooksAtHim
DoctorComes:
        xra     a
        call    BlinksSo
        mvi     c,8
        call    TicksGo
        rc
        xra     a
        call    ShowPicture
        call    CanBeShot
        lxi     h,HerTurn        ; every fourth time it is the balls
        mov     a,m
        inr     m
        mvi     l,3
        cpi     3
        jc      NowAct
        xra     a
        sta     HerTurn
        mvi     l,5
        jmp     NowAct

DoctorBeaten:
        call    IsBeaten
        mvi     a,3
        call    ShowPicture
        lda     FrameCount       ; faster by two and a half
        ani     1
        adi     2
        mov     c,a
        call    FallMe
        ani     FLOOR
        rz
        mvi     l,13
        jmp     NowAct
DoctorTrembles:
        call    LooksAtHim
        mvi     a,3
        call    ShowPicture
        jmp     Trembles

; A wave circles about a place that goes on faster and faster. MyCount is where on the circle it is, MyTimer four times how wide that is, in pixels: it grows by half a pixel a
; tick. To the sides it is a quarter of that. It goes in two steps, because it falls up to 30 pixels in a frame.
MOSTWAVE .eq    252
ActWave:
        call    PeekKeys
        lxi     h,MyAct
        mov     a,m
        ora     a
        jnz     WaveRuns
        inr     m
        lxi     h,MyYM
        mov     a,m
        mvi     m,0
        sta     MyCount
WaveRuns:
        xra     a
        call    ShowPicture
        lda     TicksNow         ; 21 of 512 a tick are as much
        mov     b,a
        lxi     h,MyXM
        mov     a,m
        ora     a
        jm      WaveToLeft
        add     b
        jp      WaveHasSpeed
        mvi     a,127
        jmp     WaveHasSpeed
WaveToLeft:
        sub     b
        jm      WaveHasSpeed
        mvi     a,-127&$ff
WaveHasSpeed:
        mov     m,a
        lxi     h,MyX
        call    DriftAlong
        mvi     a,2
        call    WaveCircles
        call    Touches
        mvi     a,5
        cc      HarmHim
        lda     TicksNow
        sui     2
        call    WaveCircles
        lda     MapWidth
        add     a
        mov     b,a
        lda     MyX+1            ; left of the room is as far right
        cmp     b
        jnc     RemoveMe
        lda     FrameCount
        ani     1
        rnz
        lxi     d,0
        mvi     a,KIND265
        jmp     SendThing
; On by A ticks: from where it is back to the middle, and out again.
WaveCircles:
        push    psw
        call    OnEllipse
        push    d
        lhld    MyX
        call    Subtract
        shld    MyX
        pop     d
        lhld    WaveDown
        xchg
        lhld    MyY
        call    Subtract
        shld    MyY
        pop     psw
        mov     b,a
        add     a
        lxi     h,MyTimer
        add     m
        jc      IsWidest
        cpi     MOSTWAVE
        jc      StillGrows
IsWidest:
        mvi     a,MOSTWAVE
StillGrows:
        mov     m,a
        mov     a,b              ; 6 of 256 a tick
        add     a
        add     b
        add     a
        lxi     h,MyCount
        add     m
        mov     m,a
        call    OnEllipse
        lhld    MyX
        dad     d
        shld    MyX
        lhld    WaveDown
        xchg
        lhld    MyY
        dad     d
        shld    MyY
        ret
; DE, WaveDown = how far it is from the middle.
OnEllipse:
        lda     MyCount
        call    OnCircle
        shld    WaveDown
        lda     MyCount
        adi     64
        call    OnCircle
        call    Halve
        call    Halve
        xchg
        ret
ActSparkle:
        xra     a
        call    ShowPicture
        mvi     c,9
        call    TicksGo
        rc
        jmp     RemoveMe

; A ball goes back from a wall, and by a pixel a tick from a floor or a ceiling.
ActRedBall:
        call    PeekKeys
        mvi     a,GLIDES         ; in every second frame it only goes on
        sta     MyAct
        call    Flickers
        call    MoveMe
        mov     b,a
        ani     WALL
        cnz     TurnsBack
        mov     a,b
        ani     FLOOR
        mvi     a,-HOVERTOP&$ff
        jnz     BallGoesOff
        mov     a,b
        ani     CEILING
        jz      BallAges
        mvi     a,HOVERTOP
BallGoesOff:
        sta     MyYM
BallAges:
        mvi     c,128            ; it grows older in every second frame only
        call    TicksGo
        rc
        jmp     RemoveMe
TurnsBack:
        lda     MyXM
        cma
        inr     a
        sta     MyXM
        ret

        .in     game/crystal.inc
; 0: he comes out of the crystal, 1: he appears, 2, 3: he rises, 4, 5: he stands, looks at him, and chooses what to do, 6: he crouches and 7: leaps, 8, 9: he has landed,
; 10, 11: he lets bats go, 12, 13: he crouches and 14: rushes, 15, 16: a higher leap, from which he drops on him, 17, 18: he vanishes, 19: he is gone, 20: he comes above him,
; 21: he is beaten and falls, 22: he trembles, 23, 24: nothing is left of him, from the top down, 25, 26: he is gone, and so is the crystal.
ActSwollen:
        lxi     h,SwollenDone
        push    h
        lxi     h,SwollenActs
        lda     MyAct
        jmp     DoesAct
SwollenActs .dw SwollenComes,SwollenAppears,SwollenRises,SwollenRisen,SwollenStands,SwollenChooses,SwollenCrouches,SwollenLeaps,SwollenLands,SwollenSlides
        .dw     LetsBats,BatsGo,CrouchesLower,WaitsToRush,SwollenRushes,CrouchesMore,LeapsHigh,SwollenVanishes,SwollenShrinks,SwollenGone,SwollenGrows
        .dw     SwollenBeaten,SwollenTrembles,SwollenSinks,SwollenFades,DoNothing,CrystalGoes
SwollenDone:
        call    HasTheRest
        lda     MyAct
        sta     HerAct
        cpi     5
        rc
        cpi     22
        rnc
        call    CrystalComes
        lda     MyAct
        cpi     19
        rz
        lda     FrameCount       ; one drop in four frames, which is as long as four of them are seen
        ani     3
        rnz
; A drop falls from somewhere about him.
Bleeds:
        call    StoreMe
        lxi     h,MyX
        call    SomewhereAbout
        lxi     h,MyY
        call    SomewhereAbout
        lda     MyXM
        mov     e,a
        mvi     d,0
        mvi     b,KIND270
        jmp     SendStored
; The place at HL up to 16 pixels off.
SomewhereAbout:
        push    h
        call    Random
        mov     l,a
        ral
        sbb     a
        mov     h,a
        dad     h
        dad     h
        jmp     GoesOnBy

; Six pixels nearer to him than the crystal.
SwollenComes:
        call    BeginsWhole
        lhld    HerY
        shld    MyY
        lhld    HerX
        shld    MyX
        call    LooksAtHim
        lxi     d,6*32
        >WHICHWAY
        jnz     NearerToHim
        lxi     d,-6*32
NearerToHim:
        lhld    MyX
        dad     d
        shld    MyX
SwollenAppears:
        mvi     a,2
        call    BlinksSo
        mvi     c,FALLS
        jmp     FallMe
SwollenRises:
        mvi     l,3
        call    NowAct
SwollenRisen:
        mvi     a,2
        call    ShowPicture
        mvi     c,RISESBY
        call    FallMe
        mvi     c,41
        call    TicksGo
        rc
        mvi     l,4
        jmp     ActNow

SwollenStands:
        call    CanBeShot
        call    ActAfter
        xra     a
        sta     MyXM
        call    ShowPicture
        call    NoteLife
SwollenChooses:
        mvi     c,FALLS
        call    FallMe
        push    psw
        call    LooksAtHim
        pop     psw
        ani     FLOOR
        mvi     a,3
        jz      HangsThere
        mvi     a,20
        call    HasLost
        jc      StrikesGround
        lda     MyTimer
        rrc
        rrc
        rrc
        ani     1
HangsThere:
        call    ShowPicture
        lxi     h,MyTimer
        lda     TicksNow
        add     m
        mov     m,a
        cpi     31
        jnc     DoesNext
        mvi     a,20
        call    HasLost
        rnc
        jmp     DoesNext
; Who stands near him is thrown away.
StrikesGround:
        lda     Touching
        ani     STANDING
        jz      DoesNext
        mvi     b,48
        lxi     d,127*256+127
        call    HeIsNear
        jnc     DoesNext
        mvi     a,4
        call    ShowPicture
        call    ShakeHouse
        mvi     a,5
        call    HarmHim
        lxi     h,-$400
        shld    PlayerYM
        lxi     h,$5ff
        >WHICHWAY
        jnz     ThrownAway
        lxi     h,-$5ff
ThrownAway:
        shld    PlayerXM
        call    Bleeds
        call    Bleeds
        call    Bleeds
DoesNext:
        lxi     h,HerTurn
        mov     a,m
        inr     a
        cpi     11
        jc      IsInTurn
        xra     a
IsInTurn:
        mov     m,a
        lxi     h,HisTurns
        mov     e,a
        mvi     d,0
        dad     d
        mov     a,m
        sta     MyAct
        cpi     15               ; for the higher leap he does not crouch, unless he has just begun to stand: the time goes on
        rz
        lda     MyTimer
        sui     31
        jnc     HasTicksOver
        xra     a
HasTicksOver:
        sta     MyTimer
        ret
HisTurns .db    6,15,17,12,6,6,12,17,10,15,6

SwollenCrouches:
        call    LowForAWhile
        rc
        mvi     a,-QUICK&$ff
        mvi     l,7
LeapsNow:
        sta     MyYM
        call    NowAct
        mvi     a,3
        call    ShowPicture
        mvi     a,TWICE
        jmp     GoAhead
CrouchesMore:
        call    LowForAWhile
        rc
        mvi     a,-102&$ff
        mvi     l,16
        jmp     LeapsNow
; Carry for 20 ticks, in which he looks at him.
LowForAWhile:
        mvi     a,2
        call    ShowPicture
        call    MoveMe
        call    LooksAtHim
        mvi     c,21
        jmp     TicksGo
SwollenLeaps:
        call    LooksAtHim
LeapGoesOn:
        mvi     a,3
        call    ShowPicture
        mvi     c,RISESBY
        call    FallMe
        ani     FLOOR
        rz
        mvi     l,8
        jmp     NowAct
SwollenLands:
        call    ActAfter
        call    ShakeHouse
SwollenSlides:
        mvi     a,2
        call    ShowPicture
        lxi     h,MyXM           ; 7/8 of that a tick
        mov     a,m
        call    Quarter
        mov     b,a
        call    HalfOf
        add     b
        mov     b,a
        mov     a,m
        sub     b
        mov     m,a
        mvi     c,FALLS
        call    FallMe
        mvi     c,11
        call    TicksGo
        rc
        mvi     l,4
        jmp     ActNow

LetsBats:
        call    ActAfter
BatsGo:
        mvi     a,4
        call    ShowPicture
        call    MoveMe
        lda     MyTimer
        cpi     21
        cnc     SendsBat
        mvi     c,91
        call    TicksGo
        rc
        mvi     l,4
        jmp     ActNow
; It flies 2 to 4 pixels a tick, and up or down by up to one.
SendsBat:
        call    Random
        ani     63
        cpi     52
        jc      IsBatsSpeed
        sui     32
IsBatsSpeed:
        adi     TWICE
        mov     e,a
        lxi     h,8*32
        >WHICHWAY
        jnz     BatToRight
        mov     a,e
        cma
        inr     a
        mov     e,a
        lxi     h,-8*32
BatToRight:
        push    d
        push    h
NotItsRise:
        call    Random
        ani     63
        cpi     2*HOVERTOP+1
        jnc     NotItsRise
        sui     HOVERTOP
        mov     b,a
        pop     h
        pop     d
        mov     d,b
        push    d
        push    h
        call    StoreMe
        pop     d
        lhld    MyX
        dad     d
        shld    MyX
        lhld    MyY
        lxi     d,-4*32
        dad     d
        shld    MyY
        pop     d
        mvi     b,KIND269
        call    SendStored
        mvi     a,SND39
        ret

CrouchesLower:
        call    ActAfter
        lxi     h,MyBits
        mov     a,m
        ori     UNHURT
        mov     m,a
WaitsToRush:
        mvi     a,2
        call    ShowPicture
        call    MoveMe
        mvi     c,21
        call    TicksGo
        rc
        mvi     l,14
        call    ActNow
        lxi     h,MyBits
        mov     a,m
        ani     $ff-HARMS        ; he hurts who is before him, see there
        mov     m,a
        mvi     a,QUICK
        jmp     GoAhead
SwollenRushes:
        mvi     a,5
        call    ShowPicture
        xra     a
        sta     MyYM
        call    MoveMe
        push    psw
        lhld    MyX
        xchg
        lhld    SelfX
        call    Subtract         ; is he before him?
        >WHICHWAY
        mov     a,h
        jnz     RushesRight
        cma
RushesRight:
        ral
        jc      IsBehindHim
        call    Touches
        mvi     a,10
        cc      HarmHim
IsBehindHim:
        pop     psw
        ani     WALL
        mvi     l,6
        jnz     EndsRush
        mvi     c,31
        call    TicksGo
        rc
        mvi     l,9
EndsRush:
        push    h
        call    CanBeShot
        pop     h
        jmp     NowAct

LeapsHigh:
        call    LeapGoesOn
        lda     MyAct
        cpi     16
        rnz
        mvi     b,8
        lxi     d,0*256+127
        call    HeIsNear
        rnc
        mvi     a,QUICK
        sta     MyYM
        xra     a
        sta     MyXM
        mvi     l,7
        jmp     NowAct

SwollenVanishes:
        call    ActAfter
        call    IsNoTarget
        mvi     a,SND29
SwollenShrinks:
        mvi     a,2
        call    BlinksSo
        mvi     c,15
        call    TicksGo
        rc
        mvi     l,19
        call    ActNow
        xra     a
        sta     MyPicture
        lhld    SelfX            ; two tiles above him, but in columns 4 to 36, and no higher than row 4
        mov     a,h
        cpi     8
        jnc     NotTooFarLeft
        lxi     h,8*256
NotTooFarLeft:
        cpi     72
        jc      NotTooFarRight
        lxi     h,72*256
NotTooFarRight:
        shld    MyX
        lhld    SelfY
        lxi     d,-32*32
        dad     d
        mov     a,h
        cpi     8
        jnc     NotTooHigh
        lxi     h,8*256
NotTooHigh:
        shld    MyY
        ret
SwollenGone:
        mvi     c,41
        call    TicksGo
        rc
        mvi     l,20
        call    ActNow
        xra     a
        mov     l,a
        mov     h,a
        shld    MyXM             ; and MyYM
        jmp     LooksAtHim
SwollenGrows:
        mvi     a,3
        call    BlinksSo
        mvi     c,14
        call    TicksGo
        rc
        call    CanBeShot
        mvi     a,-HOVERTOP&$ff
        sta     MyYM
        mvi     l,7
        jmp     NowAct

SwollenBeaten:
        call    IsBeaten
        mvi     a,3
        call    ShowPicture
        mvi     c,5
        call    FallMe
        ani     FLOOR
        rz
        mvi     l,22
        call    NowAct
        jmp     LooksAtHim
SwollenTrembles:
        mvi     a,6
        call    ShowPicture
        jmp     Trembles
SwollenSinks:
        mvi     l,24
        call    NowAct
        sta     MyCount
; In 352 ticks nothing is left of him, from the top down.
SwollenFades:
        call    SwollenTrembles
        mvi     a,1
        sta     Shake
        lda     FrameCount
        ani     1
        mvi     a,SND25
        call    Bleeds
        lxi     h,MyCount        ; of 32 ticks
        mov     a,m
        mvi     b,0
        cpi     2
        jc      CutsThat
        inr     b
        cpi     6
        jc      MayFlicker
        inr     b
MayFlicker:
        cpi     8
        jnc     CutsThat
        ani     3                ; it goes in turns before a part of him has gone
        cpi     2
        jc      CutsThat
        lda     FrameCount
        ani     1
        jz      CutsThat
        dcr     b
CutsThat:
        mov     a,b
        sta     CutAway
        mvi     c,32
        call    TicksGo
        rc
        lxi     h,MyCount
        inr     m
        mov     a,m
        cpi     11
        rc
        xra     a
        sta     MyPicture
        mvi     l,25
        jmp     NowAct
CrystalGoes:
        lxi     h,-2*512
        shld    HerY
        ret

; A bat flies on from every wall until it is shot or he is beaten.
ActRedBat:
        call    PeekKeys         ; there are so many
        lda     HerAct
        cpi     21
        jnc     BatIsGone
        lda     FrameCount
        rrc
        ani     1
        call    ShowPicture
        mvi     a,GLIDES         ; in every second frame it only goes on
        sta     MyAct
        lxi     h,MyY
        lxi     d,MyX+1
        call    FliesAlong
        lxi     h,MyX
        lxi     d,MyY+1
        call    FliesAlong
        lda     MyXM
        cma
        ani     $80
        jmp     FaceRight
BatIsGone:
        call    SmokeHere
        jmp     RemoveMe
; On along one way, and back again from a wall that the front edge is in, where it may have glided to: MoveMe takes three times as long, and there
; are 22 of them. HL = where its place that way is, DE = the high byte of the other. Its speed that way is as far behind MyXM.
FliesAlong:
        push    d
        push    h
        call    SpeedThatWay
        ldax    d
        mov     c,a
        call    DriftAlong
        mov     b,a              ; in half tiles
        mov     a,c
        ral
        mov     a,b
        jc      FrontEdge
        adi     2
FrontEdge:
        ora     a
        jp      IsInTheRoom
        xra     a                ; it was so fast that it is through the wall already
IsInTheRoom:
        rar
        mov     b,a              ; the tile that its front edge is in
        pop     h
        pop     d
        push    h
        ldax    d
        inr     a
        ora     a
        rar
        mov     c,a
        mov     a,l
        cpi     #MyX
        jz      IsColumnFirst
        mov     a,b
        mov     b,c
        mov     c,a
IsColumnFirst:
        call    AttrAt
        pop     h
        ani     $df
        cpi     SOLID
        rc
        cpi     $50
        rnc
        call    SpeedThatWay
        ldax    d
        cma
        inr     a
        stax    d
        jmp     DriftAlong
; DE = its speed that way.
SpeedThatWay:
        lxi     d,MyXM
        mov     a,l
        cpi     #MyX
        rz
        inx     d
        ret
; A drop falls until it meets anything.
ActBlood:
        xra     a
        call    ShowPicture
        mvi     c,RISESBY
        call    FallMe
        ora     a
        jnz     RemoveMe
        mvi     c,51
        call    TicksGo
        rc
        jmp     RemoveMe
