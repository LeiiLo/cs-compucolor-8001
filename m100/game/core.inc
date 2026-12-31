; The Core, chapter 6's rival. Its thing is its mouth, for that alone can be hurt; three more things only stop shots, and after them come the
; five small ones that fly about it. It moves them all, and DrawCore draws them. Its middle is 28 pixels to the right of its mouth and 4 above.
; Speeds here are units of a place in a frame.
ITSHUTS .eq     1                ; acts, as the scripts say them
ITDIES  .eq     2
ITGOES  .eq     3
ISSHUT  .eq     4
ISOPEN  .eq     5
ITBLOWS .eq     6
ISDYING .eq     7
ISGOING .eq     8
CORETIME .eq    125              ; frames of each act
CORELOSS .eq    50               ; of its life while it is open: a quarter of what it is there
OFTEN   .eq     4                ; each fourth time it opens it blows
COREFAST .eq    26
COREASIDE .eq   28               ; pixels
WALLS   .eq     3
SMALLS  .eq     5
FIRSTSMALL .eq  WALLS+1
WISPSFOR .eq    63               ; frames
WISPTIME .eq    25               ; quarters of a frame
QUAKESFOR .eq   31
COREPAGES .eq   7
PAGEGOES .eq    5                ; frames
; The acts of a small one. Each begins with MyTimer 0.
GATHERS .eq     1
FLICKERS  .eq     2
SHOOTS  .eq     3
LEAVES  .eq     4
STAYSSHUT .eq   16               ; frames until it opens again
FLICKERSFOR .eq   6

MOUTHFLAGS .eq  KINDSIZE*KIND1300+KINDFLAGS+KindTable
SMALLFLAGS .eq  KINDSIZE*KIND1301+KINDFLAGS+KindTable

ActCore:
        call    PeekKeys         ; all its parts take long
        lhld    Slot
        shld    Monster
        xra     a
        sta     MyPicture
        lda     MyAct
        ora     a
        jnz     CoreWoke
        sta     CoreRound        ; he may have died in the fight before
        sta     CoreShakes
        mvi     a,COREPAGES
        sta     CoreRows
        mvi     c,ARMOUR
        call    SmallCan
        mvi     c,ARMOUR
        call    MouthCan
        lxi     h,77*512-896
        shld    MyX
        lxi     h,14*512+128
        shld    MyY
        mvi     a,#SmallPlaces+10
        jmp     PlaceParts
CoreWoke:
        cpi     ITDIES
        jz      CoreDies
        cpi     ITGOES
        jz      CoreGoes
        cpi     ISDYING
        jz      CoreDying
        jnc     CoreGoing
        call    SeeRival
        call    ShowBoss
        lda     MyAct
        cpi     ITBLOWS          ; then it goes where he was
        jz      KnowsPlace
        lhld    SelfX
        lxi     d,160-COREASIDE*32
        dad     d
        shld    CoreToX
        lhld    SelfY
        lxi     d,4*32
        dad     d
        shld    CoreToY
KnowsPlace:
        call    CoreActs
        lxi     b,MyXM
        lxi     d,CoreToX
        lxi     h,MyX
        call    CoreDrifts
        lxi     b,MyYM
        lxi     d,CoreToY
        lxi     h,MyY
        call    CoreDrifts
        lda     MyAct
        cpi     ISSHUT
        mvi     c,ARMOUR
        jz      MouthDecided
        mvi     c,SHOOTABLE
MouthDecided:
        call    MouthCan
        mvi     a,#SmallPlaces   ; what stops shots goes with it
; The things after this one are where the tables say, up to low byte A.
PlaceParts:
        sta     LastPlace+1
        lhld    Slot
        lxi     d,THINGSIZE+THINGX
        dad     d
        lxi     b,WallPlaces
NextWall:
        push    h
        ldax    b
        inx     b
        lhld    MyX
        xchg
        call    PixelsFrom
        xchg
        pop     h
        mov     m,e
        inx     h
        mov     m,d
        inx     h
        push    h
        ldax    b
        inx     b
        lhld    MyY
        xchg
        call    PixelsFrom
        xchg
        pop     h
        mov     m,e
        inx     h
        mov     m,d
        lxi     d,THINGSIZE-3
        dad     d
        mov     a,c
LastPlace:
        cpi     0
        jnz     NextWall
        ret
WallPlaces:
        .db     28,-36&$ff,56,-4&$ff,32,28
SmallPlaces:                     ; before the fight
        .db     20,-68&$ff,44,-4&$ff,20,60,-20&$ff,-36&$ff,-20&$ff,28

; HL = the place DE and A pixels, which has a sign.
PixelsFrom:
        mov     l,a
        ral
        sbb     a
        mov     h,a
        dad     h
        dad     h
        dad     h
        dad     h
        dad     h
        dad     d
        ret
; From now on its mouth, or the small ones, are SHOOTABLE, have ARMOUR, or neither: C.
MouthCan:
        lxi     h,MOUTHFLAGS
        jmp     NowCan
SmallCan:
        lxi     h,SMALLFLAGS
NowCan:
        mov     a,m
        ani     -SHOOTABLE-ARMOUR-1&$ff
        ora     c
        mov     m,a
        ret

; The speed at BC grows towards the place at DE, and the place at HL goes on by it.
CoreDrifts:
        push    h
        push    b
        ldax    d
        mov     c,a
        mov     a,m
        sub     c
        inx     h
        inx     d
        ldax    d
        mov     c,a
        mov     a,m
        sbb     c
        ral                      ; carry: it is before that
        lda     FrameCount       ; two or three
        mvi     c,2
        jc      GoesAhead
        mvi     c,-3&$ff
GoesAhead:
        ani     1
        add     c
        mov     c,a
        pop     d
        ldax    d
        mvi     b,COREFAST
        call    Quicken
        stax    d
        mov     l,a
        ral
        sbb     a
        mov     h,a
        jmp     GoesOnBy

CoreActs:
        lxi     h,MyTimer
        inr     m
        lda     MyAct
        cpi     ISSHUT
        jz      CoreIsShut
        cpi     ISOPEN
        jz      CoreIsOpen
        cpi     ITBLOWS
        jz      CoreIsBlowing
        lxi     h,ISSHUT
        shld    MyAct            ; and MyTimer
        ret
CoreIsShut:
        call    TellSmall
        lda     MyTimer
        cpi     CORETIME
        rc
        lxi     h,CoreRound
        inr     m
        mov     a,m
        cpi     OFTEN
        mvi     c,ISOPEN
        jc      CoreChanges
        mvi     m,0
        mvi     c,ITBLOWS
        call    CoreChanges
        mvi     a,QUAKESFOR
        sta     Shake
        ret
CoreIsOpen:
        call    TellSmall
        lda     MyTimer
        ani     31
        cpi     1
        cz      SheAims
        lda     MyTimer
        cpi     WISPSFOR
        jnc     NoWisp
        lxi     h,NextWisp
        mov     a,m
        sui     4
        mov     m,a
        jnc     NoWisp
        adi     WISPTIME
        mov     m,a
        call    SendWisp
NoWisp:
        lda     HadLife
        lxi     h,MyLife
        sub     m
        cpi     CORELOSS+1
        mvi     c,ISSHUT
        jnc     CoreChanges
        lda     MyTimer
        cpi     CORETIME
        rc
        jmp     CoreChanges
CoreIsBlowing:
        call    TellSmall
        lda     MyTimer
        mov     b,a
        ani     15
        mvi     a,SND26
        lda     MyTimer
        cpi     94               ; these are 300, 350 and 400 ticks
        jz      CoreBall
        cpi     109
        jz      CoreBall
        cpi     CORETIME-1
        jz      CoreBall
        mvi     c,ISSHUT
        rc
; It opens, shuts or blows: act C. The house shakes and all the small ones gather about it anew.
CoreChanges:
        mov     l,c
        mvi     h,0
        shld    MyAct            ; and MyTimer
        mov     a,h
        sta     NextWisp
        lda     MyLife
        sta     HadLife
        call    ShakeHouse
        mvi     c,SHOOTABLE
        call    SmallCan
        mvi     b,FIRSTSMALL
        mvi     c,GATHERS
        call    TellFrom
        call    SmokeHere
        call    SmokeHere
        call    SmokeHere
        jmp     SmokeHere
CoreBall:
        mvi     a,KIND218
        jmp     ShootAtHim
; A wisp somewhere before it.
SendWisp:
        call    StoreMe
        call    Random
        ani     31
        sui     20
        lhld    MyX
        xchg
        call    PixelsFrom
        shld    MyX
        call    Random
        ani     127
        sui     64+4
        lhld    MyY
        xchg
        call    PixelsFrom
        shld    MyY
        lxi     d,0
        mvi     b,KIND179
        jmp     SendStored

; One small one after the other blinks, and shoots.
TellSmall:
        lxi     h,TellAt
        mvi     b,FIRSTSMALL
        lda     MyTimer
NextTold:
        cmp     m
        jz      TellOne
        inx     h
        inr     b
        mov     c,a
        mov     a,b
        cpi     FIRSTSMALL+SMALLS
        mov     a,c
        jnz     NextTold
        ret
TellAt: .db     25,34,44,53,63
TellOne:
        mvi     c,FLICKERS
; The thing that is B after this one does C from now on.
TellThis:
        mov     a,b
        add     a
        add     a
        add     a
        add     a
        mov     e,a
        mvi     d,0
        lhld    Slot
        dad     d
        mov     a,m
        cpi     KIND1301
        rnz
        lxi     d,THINGACT
        dad     d
        mov     m,c
        inx     h
        mvi     m,0
        ret
; And all that follow.
TellFrom:
        call    TellThis
        inr     b
        mov     a,b
        cpi     FIRSTSMALL+SMALLS
        jnz     TellFrom
        ret

; Beaten. The small ones leave, and nothing stops a shot any more.
CoreDies:
        lxi     h,ISDYING
        shld    MyAct
        call    ShakeHouse
        mvi     b,FIRSTSMALL
        mvi     c,LEAVES
        call    TellFrom
        mvi     c,0
        call    SmallCan
        mvi     c,0
        call    MouthCan
        lhld    Slot
        lxi     d,THINGSIZE
        dad     d
        lxi     b,WALLS*THINGSIZE
        call    ClearBytes
; It drifts to the middle of the hall in smoke.
COREDIESX .eq   63*512-896
COREDIESY .eq   11*512+128
CoreDying:
        lxi     h,MyX
        lxi     d,-COREDIESX
        call    GoesEvenly
        lxi     h,MyY
        lxi     d,-COREDIESY
        call    GoesEvenly
        lda     FrameCount
        ani     1
        sta     CoreShakes
        call    SmokeAbout
SmokeAbout:
        call    StoreMe
        call    Random
        ani     127
        sui     64-COREASIDE
        lhld    MyX
        xchg
        call    PixelsFrom
        shld    MyX
        call    Random
        ani     63
        sui     32+4
        lhld    MyY
        xchg
        call    PixelsFrom
        shld    MyY
        lxi     d,0
        mvi     b,KIND4
        jmp     SendStored
; The place at HL goes 0x80 in each tick towards the one that is -DE.
GoesEvenly:
        push    h
        mov     a,m
        inx     h
        mov     h,m
        mov     l,a
        dad     d
        mov     a,h
        ral
        lxi     h,-COREFAST
        jnc     GoesOnBy
        lxi     h,COREFAST
        jmp     GoesOnBy

; It shrinks from below, and trembles.
CoreGoes:
        lxi     h,ISGOING
        shld    MyAct
CoreGoing:
        lxi     h,CoreRows
        mov     a,m
        ora     a
        rz
        lda     FrameCount
        ani     1
        add     a
        add     a
        sui     2
        sta     CoreShakes
        lda     MyTimer
        cpi     PAGEGOES
        jc      PageStays
        dcr     m
        xra     a
PageStays:
        inr     a
        sta     MyTimer
        ret

; While it blows, 32 a tick to the left: after each of his ticks.
CoreBlows:
        call    ItsWind
        rnz
        lhld    PlayerXM
        lxi     d,-32
        dad     d
        shld    PlayerXM
        ret

; Z if it blows. Without the Core that looks at the ROM's ninth byte, which is $E3.
ItsWind:
        lhld    Monster
        lxi     d,THINGACT
        dad     d
        mov     a,m
        cpi     ITBLOWS
        ret

; A small one. MyXM and MyYM are the half tiles that it glides to, and MyCount is 1 while it is shut.
ActMini:
        xra     a
        sta     MyPicture
        mvi     a,250            ; it never dies
        sta     MyLife
        lxi     h,MyAct
        mov     a,m
        ora     a
        mvi     b,1
        jz      SmallIs
        cpi     FLICKERS
        jz      SmallBlinks
        jc      SmallGathers
        cpi     SHOOTS
        jz      SmallShoots
; It leaves to the right.
        lxi     h,MyTimer
        mov     a,m
        mvi     m,1
        ora     a
        jnz     SmallHastens
        sta     MyXM
SmallHastens:
        lxi     b,127*256+5
        call    HastenRight
        lxi     h,MyX
        call    DriftAlong
        lda     MyX+1
        cpi     80+2*2
        rc
        jmp     RemoveMe
SmallBlinks:
        inx     h                ; MyTimer
        inr     m
        mov     a,m
        rar
        ani     1
        xri     1
        mov     b,a
        mov     a,m
        cpi     FLICKERSFOR
        jc      SmallIs
        lxi     h,SHOOTS
        shld    MyAct
        jmp     SmallIs
SmallGathers:
        lda     MyTimer
        ora     a
        jnz     SmallGlides
        lhld    Monster          ; to somewhere about it
        inx     h
        inx     h
        inx     h
        mov     c,m
        inx     h
        inx     h
        mov     b,m
        push    b
        call    Random
        mov     b,a
        rlc
        rlc
        ani     3
        mov     c,a
        mov     a,b
        ani     15
        add     c
        sui     12
        pop     b
        add     c
        sta     MyXM
        push    b
        call    Random
        pop     b
        ani     15
        sui     7
        add     b
        sta     MyYM
        jmp     SmallGlides
SmallShoots:
        lda     MyTimer
        cpi     1
        jz      SmallBolt
        jnc     SmallGlides
        lxi     h,MyY
        mov     a,m
        ral
        inx     h
        mov     a,m
        aci     0
        sta     MyYM
        call    Random           ; back a little
        ani     3
        adi     3
        lxi     h,MyX+1
        add     m
        sta     MyXM
SmallBolt:
        call    AimAtHim
        mvi     a,KIND178
        call    SendThing
        mvi     a,SND39
SmallGlides:
        lda     MyShock          ; what hits it pushes it back
        ora     a
        jz      SmallKnows
        lda     FrameCount
        ani     3
        jz      SmallKnows
        lxi     h,MyXM
        inr     m
SmallKnows:
        lda     MyXM
        lxi     h,MyX
        call    GlidesTo
        lda     MyYM
        lxi     h,MyY
        call    GlidesTo
        lxi     h,MyTimer
        mov     a,m
        cpi     STAYSSHUT
        mvi     b,0
        jnc     SmallIs
        inr     m
        inr     b
SmallIs:
        mov     a,b
        sta     MyCount
        ret
; The place at HL goes 3 sixteenths of the way to where half tile A begins.
GlidesTo:
        push    h
        mov     e,m
        inx     h
        mov     d,m
        mov     h,a
        mvi     l,0
        call    Subtract
        mov     d,h
        mov     e,l
        dad     h
        dad     d
        mov     a,h
        ral
        sbb     a
        dad     h
        ral
        dad     h
        ral
        dad     h
        ral
        dad     h
        ral
        mov     l,h
        mov     h,a
        jmp     GoesOnBy

        .in     game/smoke.inc

; What goes to the left, faster and faster.
ActWisp:
        lxi     b,51*256+$fb
        call    HastenRight
        jmp     ActSpark

; Three times as large as a bolt, and no wall stops it.
BALLLASTS .eq   63
ActCoreBall:
        xra     a
        call    ShowPicture
        call    Drift
        mvi     b,BALLLASTS
        call    MyTime
        rc
        jmp     RemoveMe

; All of it is drawn before the other things. Its body is laid over what is there; behind the small ones nothing shows.
DrawCore:
        lhld    Monster
        mov     a,h
        ora     a
        rz
        lda     CoreRows
        ora     a
        rz
        call    PlaceIn
        push    h
        lda     CoreShakes       ; dots
        add     a
        call    PixelsFrom
        lxi     d,COREASIDE*32
        dad     d
        shld    CoreX
        mvi     a,80
        call    PlacePart
        pop     h
        lxi     d,-4*32
        dad     d
        mvi     a,28-4
        call    PartDown
        lda     PartTop
        push    psw
        lda     CoreRows
        mov     b,a
        lxi     h,COREBODY
        mvi     a,80
        call    DrawPart
        call    PeekKeys
        pop     psw
        adi     3
        sta     PartTop
        lda     CoreRows
        cpi     COREPAGES
        rc
        lhld    Monster          ; are there lights in its mouth?
        lxi     d,THINGACT
        dad     d
        mov     a,m
        cpi     ISOPEN
        jz      AreLit
        cpi     ITBLOWS
        jnz     AreDark
AreLit:
        lxi     d,THINGSHOCK-THINGACT
        dad     d
        mov     a,m
        rar
        jnc     DrawSmalls
AreDark:
        lhld    CoreX
        lxi     d,-20*64
        dad     d
        mvi     a,24
        call    PlacePart
        lxi     h,CORESHUT
        mvi     b,2
        mvi     a,24
        call    DrawPart
DrawSmalls:
        lhld    Monster
        lxi     d,FIRSTSMALL*THINGSIZE
        dad     d
        mvi     b,SMALLS
NextSmall:
        push    b
        push    h
        mov     a,m
        cpi     KIND1301
        jnz     SmallDrawn
        lxi     d,THINGSHOCK
        dad     d
        mov     a,m
        rar
        jc      SmallDrawn
        inx     h
        mov     a,m
        pop     h
        push    h
        push    psw
        call    PlaceIn
        push    h
        xchg
        mvi     a,24
        call    PlacePart
        pop     h
        lda     PartCount
        ora     a
        jz      SmallUnseen
        mvi     a,8-4
        call    PartDown
        pop     psw
        push    psw
        lxi     h,SMALLOPEN
        ora     a
        jz      SmallOpened
        lxi     h,SMALLSHUT
SmallOpened:
        mvi     b,2
        mvi     a,2*24
        call    DrawPart
SmallUnseen:
        pop     psw
SmallDrawn:
        call    PeekKeys
        pop     h
        lxi     d,THINGSIZE
        dad     d
        pop     b
        dcr     b
        jnz     NextSmall
        lhld    Monster
        lxi     d,THINGACT
        dad     d
        mov     a,m
        cpi     ITBLOWS
        rnz
; What the wind carries: a streak of 6 dots in each page.
STREAKLONG .eq  6
        mvi     c,7
NextStreak:
        lda     FrameCount
        mov     b,a
        add     a
        add     a
        add     a
        add     b
        cma
        mov     e,a
        mov     a,c              ; 45 further in each page than in the one above
        add     a
        add     a
        add     c
        mov     d,a
        add     a
        add     a
        add     a
        add     d
        add     e
        ani     127
        cpi     96-STREAKLONG
        jnc     StreakUnseen
        mov     e,a
        mvi     d,0
        push    b
        mov     a,b              ; its line changes each time it comes again
        rrc
        rrc
        rrc
        rrc
        add     c
        add     c
        add     c
        ani     7
        inr     a
        mov     b,a
        mvi     a,$80
StreakLine:
        rlc
        dcr     b
        jnz     StreakLine
        mov     b,a
        mov     a,c
        push    d
        call    PageOfView
        pop     d
        dad     d
        mvi     c,STREAKLONG
StreakOn:
        mov     a,m
        ora     b
        mov     m,a
        inx     h
        dcr     c
        jnz     StreakOn
        pop     b
StreakUnseen:
        dcr     c
        jp      NextStreak
        ret

        .in     game/part.inc

        .in     game/bigpart.inc
