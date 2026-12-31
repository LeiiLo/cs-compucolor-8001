; Igor and Sue, by the original's numbers for what they do. Its times are ticks, 3.2 to a frame.

IGORWAITS .eq   12               ; frames. Its clock still has the punch or the landing before in it
IGORWALKS .eq   16
STEPSBACK .eq   5
DRAWSBACK .eq   3
PUNCHES .eq     4
STAYSDOWN .eq    3
GLOWSFROM .eq  16
SHOOTS  .eq     31
SHOTENDS .eq    41
IGORSPEED .eq   26
LEAPSPEED .eq   38
LEAPRISES .eq   -54&$ff          ; 15 pixels up, so that he gets onto the ledge
IGORSHOT .eq    75
IGORFALLS .eq   CRITTERFALL
HALFOFHIM .eq   75
PUNCHHARM .eq   5
LEAPHARM .eq    2
STEPSAWAY .eq   11               ; two acts of ours
STROLLS .eq     12

; Before the fight he only does what the script says: stand, walk on, punch.
ActStands:
        lda     MyAct
        ani     $ff-FOLLOWS
        dcr     a
        jnz     IsTold
        sta     MyTimer
IsTold:
        dcr     a
        mvi     a,STROLLS
        cz      Begins
        lxi     h,MyTimer        ; he punches faster than in the fight
        inr     m
        jmp     IgorGoes
ActIgor:
        call    SeeRival
        call    ShowBoss
IgorGoes:
        lxi     h,MyTimer
        inr     m
        mov     c,m
        call    IgorActs
        call    ShowPicture      ; that he leaves in A
        mvi     c,IGORFALLS
        call    FallMe
        ani     CEILING
        rz
        sta     MyYM             ; it is 0 only when he stands
        ret
IgorActs:
        lda     MyAct
        add     a                ; which loses FOLLOWS
        ani     $1f
        mov     e,a
        mvi     d,0
        lxi     h,IgorTable
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        xchg
        pchl
IgorTable:
        .dw     IgorStands,IgorWaited,IgorSetsOut,IgorWalking,IgorDraws,IgorDrawn,IgorPunches
        .dw     IgorLeaps,IgorLands,IgorAims,IgorAims,IgorSteps,IgorStrolls

; Begin act A, and go on with it when he is far away.
Begins:
        ori     FOLLOWS
        mov     l,a
        mvi     h,0
        shld    MyAct            ; and MyTimer
        ret

IgorStands:
        xra     a
        sta     MyXM
        inr     a
        call    Begins
IgorAsHeIs:
        xra     a
        ret
IgorWaited:
        mov     a,c
        cpi     IGORWAITS
        jc      IgorAsHeIs
; From his third walk on he goes back for a few steps instead and shoots, if he has lost half of his life.
IgorSetsOut:
        call    FaceHim
        lxi     h,MyCount
        inr     m
        mov     a,m
        cpi     3
        jc      GoesForHim
        lda     MyLife
        cpi     HALFOFHIM+1
        jnc     GoesForHim
        call    TurnRound
        mvi     a,STEPSAWAY
        jmp     GoesNow
GoesForHim:
        mvi     a,3
GoesNow:
        call    Begins
        cpi     3+FOLLOWS
        jz      LooksForHim
        jmp     IgorStrolls
IgorSteps:
        mov     a,c
        cpi     STEPSBACK
        jc      IgorStrolls
        call    FaceHim
        xra     a
        sta     MyXM
        mvi     a,10
        call    Begins
        mvi     a,7
        ret
IgorWalking:
        mov     a,c
        cpi     IGORWALKS
        jnc     IgorTakesOff
LooksForHim:
        lxi     b,24*256+200
        call    IsBefore
        mvi     a,4
        cc      Begins
IgorStrolls:
        mvi     a,IGORSPEED
        call    GoAhead
        lda     MyTimer          ; as he is between any two steps
        rar
        jc      IgorAsHeIs
        ani     1
        inr     a
        ret
IgorTakesOff:
        mvi     a,LEAPSPEED
        call    GoAhead
        mvi     a,LEAPRISES
        sta     MyYM
        mvi     a,7
        call    Begins
        mvi     a,5
        ret
IgorDraws:
        xra     a
        sta     MyXM
        mvi     a,5
        call    Begins
        mvi     a,3
        ret
IgorDrawn:
        mov     a,c
        cpi     DRAWSBACK
        mvi     a,3
        rc
        mvi     a,6
        call    Begins
        jmp     HisFist
IgorPunches:
        mov     a,c
        cpi     PUNCHES
        jnc     IgorStands
HisFist:
        lxi     b,26*256+10
        call    IsBefore
        jnc     FistOut
        lhld    MyY
        xchg
        lhld    SelfY
        lxi     b,2*256+18
        call    IsWithin
        jnc     FistOut
        lda     ScriptOn
        ora     a
        mvi     a,PUNCHHARM
        cz      HarmHim
FistOut:
        mvi     a,4
        ret
IgorLeaps:
        lda     MyYM             ; never 0 before he stands
        ora     a
        jz      IgorComesDown
        call    Touches
        mvi     a,LEAPHARM
        cc      HarmHim
        mvi     a,5
        ret
IgorComesDown:
        sta     MyXM
        mvi     a,8
        call    Begins
        mvi     a,9
        sta     Shake
        mvi     a,SND26
        call    SmokeHere
        call    SmokeHere
        mvi     a,6
        ret
IgorLands:
        mov     a,c
        cpi     STAYSDOWN
        jnc     IgorStands
        mvi     a,6
        ret
IgorAims:
        mov     a,c
        cpi     SHOTENDS+1
        jnc     HasShot
        cpi     SHOOTS
        jc      OpensMouth
        rar                      ; in every other frame
        jnc     OpensMouth
        call    Random
        ani     63
        cma
        adi     16
        mov     d,a
        mvi     a,IGORSHOT
        call    GoAhead
        mov     e,a
        xra     a
        sta     MyXM
        lhld    MyY
        lxi     b,4*32
        dad     b
        shld    MyY
        mvi     a,KIND11
        call    SendThing
        mvi     a,SND12
OpensMouth:
        lda     MyTimer
        cpi     GLOWSFROM
        jnc     MouthGlows
        xra     a
MouthGlows:
        ani     1
        adi     7
        ret
HasShot:
        xra     a                ; and sets out at once
        sta     MyCount
        jmp     IgorSetsOut

; Carry if he is less than B pixels before Me, or less than C behind.
IsBefore:
        >WHICHWAY
        jz      BeforeIsLeft
        mov     a,b
        mov     b,c
        mov     c,a
BeforeIsLeft:
        lhld    MyX
        xchg
        lhld    SelfX
        jmp     IsWithin

        .in     game/smoke.inc

; Igor falls: he trembles, shrinks in turns, and in the end lies there, small.
SHRINKS .eq     31
ISSMALL .eq     62
SITSDOWN .eq    94
LIESDOWN .eq    110
ActFallen:
        lxi     h,MyTimer
        mov     a,m
        cpi     LIESDOWN
        jnc     KeepsFalling
        inr     m
        ora     a
        jnz     KeepsFalling
        mvi     a,SND72
        call    FaceHim
KeepsFalling:
        lda     MyTimer
        sta     MyShock
        cpi     ISSMALL
        jnc     NoMoreSmoke
        rar
        cc      SmokeHere
NoMoreSmoke:
        lda     MyTimer
        mvi     b,7
        cpi     SHRINKS
        jc      ShowsThat
        cpi     ISSMALL
        jnc     HasShrunk
        rar
        jc      ShowsThat
HasShrunk:
        mvi     b,9
        cpi     SITSDOWN
        jc      ShowsThat
        inr     b
        cpi     LIESDOWN
        jc      ShowsThat
        inr     b
ShowsThat:
        mov     a,b
        call    ShowPicture
        mvi     c,IGORFALLS
        jmp     FallMe

; Sue.
SUESPEED .eq    26
SUEFLIGHT .eq    51
SUERISES .eq    -26&$ff
ISHIT   .eq     4                ; frames
ActSue:
        lxi     h,MyTimer
        inr     m
        mov     c,m
        lda     MyAct
        ani     $ff-FOLLOWS
        sui     3
        mvi     b,0
        jc      SueStays
        sui     2
        jc      SueWalks
        mvi     b,6
        jz      SueStays
        sui     2
        jc      SueIsHit
        jz      SueRecovers
        sui     2
        jc      SueIsThrown
        jz      SueFlies
        sui     2
        mvi     b,3
        jc      SueStays
        sui     2
        jnc     SueIsHeld
        lda     FrameCount
        ani     2
        rrc
        adi     4
        mov     b,a
SueStays:
        xra     a
        sta     MyXM
SueShows:
        jmp     ShowsThat
SueWalks:
        call    TakesTurns
        mvi     a,SUESPEED
        jmp     WalkAlong
SueIsThrown:
        mvi     a,-SUEFLIGHT&$ff
        call    GoAhead
        mvi     a,SUERISES
        sta     MyYM
        mvi     a,9
        jmp     SueCries
SueIsHit:
        mvi     a,7
SueCries:
        call    Begins
        mvi     a,SND50
        mvi     b,2
        jmp     SueShows
SueRecovers:
        mvi     b,2
        mov     a,c
        cpi     ISHIT
        jc      SueShows
        xra     a
        call    Begins
        jmp     SueShows
SueFlies:
        mvi     b,2
        lda     MyYM             ; not 0 before she is down
        ora     a
        jnz     SueShows
        call    TurnRound
        mvi     a,10
        call    Begins
        mvi     b,3
        jmp     SueStays
; Igor has her under his arm.
SueIsHeld:
        lxi     h,Things
        lxi     d,THINGSIZE
FindIgor:
        mov     a,m
        cpi     KIND83
        jz      HeldByHim
        dad     d
        jmp     FindIgor
HeldByHim:
        inx     h
        inx     h
        mov     e,m
        inx     h
        mov     d,m
        inx     h
        mov     c,m
        inx     h
        mov     b,m
        inx     h
        mov     a,m
        lxi     h,4*32
        dad     b
        shld    MyY
        lxi     h,6*32
        ani     FACESRIGHT
        jnz     HisOtherArm
        lxi     h,-6*32
HisOtherArm:
        dad     d
        shld    MyX
        xri     FACESRIGHT
        call    FaceRight
        mvi     a,5
        jmp     ShowPicture

; A shield makes its tile solid. Who pushes against it is hurt.
ActShield:
        lda     MyAct
        ora     a
        jnz     ShieldIsUp
        inr     a
        sta     MyAct
        lda     MyY+1
        rar
        mov     c,a
        lda     MyX+1
        ora     a
        rar
        mov     b,a
        mvi     a,TILESHIELD
        call    SetTile
ShieldIsUp:
        lda     Touching
        ani     WALLLEFT+WALLRIGHT
        rz
        mvi     b,14
        lxi     d,15*256+15
        call    HeIsNear
        mvi     a,1
        jc      HarmHim
        ret
