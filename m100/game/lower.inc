; The creatures of the Sand Zone's lower half, the bones that they throw, and what Jenka's dogs do. Speeds are in eighths of an
; original pixel a frame.

; A Skullhead hops along and turns at walls. Or a crow carries it: then, and only then, it has a speed down while its act is 0, for its
; speeds are the slot of its crow.
SKULLHOPS .eq   56
SKULLGOES .eq   12               ; 13, but that hops 16 pixels in 36 ticks
ActSkull:
        lxi     h,MyAct
        mov     a,m
        ora     a
        jnz     SkullFlies
        lda     MyYM
        ora     a
        jnz     SkullHangs
        inr     m
        mvi     a,-SKULLHOPS&$ff
        sta     MyYM
        lda     MyCount          ; as much again if it has lost its crow
        adi     SKULLGOES
        call    GoAhead
SkullFlies:
        lda     MyYM
        ral
        mvi     a,0
        ral
        call    ShowPicture      ; its jaw is open on the way up
        mvi     c,CRITTERFALL
        call    FallMe
        mov     c,a
        ani     WALL
        jz      SkullLands
        call    TurnRound
        mvi     a,SKULLGOES
        call    GoAhead
SkullLands:
        mov     a,c
        ani     FLOOR
        rz
        xra     a
        sta     MyAct
        ret

; It hangs 16 pixels under its crow. When he has been near for a while it throws two bones, and after another while the next.
SKULLWAITS .eq  16
SKULLTHROWS .eq SKULLWAITS+9
SKULLSHUTS .eq  SKULLWAITS+16
SkullHangs:
        lhld    MyXM
        mov     a,m
        cpi     KIND51
        jnz     SkullFalls
        inx     h
        inx     h
        lxi     d,MyX
        mvi     b,4
        call    CopyBytes
        mov     a,m
        ani     FACESRIGHT
        lxi     d,THINGACT+1-THINGBITS
        dad     d
        mvi     m,0              ; it is still here, see ActRider
        call    FaceRight
        lxi     h,MyY+1
        inr     m
        inr     m
        lxi     h,MyTimer
        mov     a,m
        cpi     SKULLWAITS
        jnz     SkullGoesOn
        mvi     b,127
        lxi     d,96*256+96
        call    HeIsNear
        lxi     h,MyTimer
        jnc     SkullLooks
SkullGoesOn:
        inr     m
        mov     a,m
        cpi     SKULLTHROWS
        jz      ThrowBone
        cpi     SKULLTHROWS+2
        jz      ThrowBone
        cpi     SKULLSHUTS
        jc      SkullLooks
        mvi     m,0
SkullLooks:
        mvi     a,SKULLWAITS
        cmp     m                ; carry: its jaw is open
        mvi     a,0
        ral
        jmp     ShowPicture
SkullFalls:
        lxi     h,0
        shld    MyXM             ; and MyYM
        inr     l
        shld    MyAct            ; and MyTimer
        mvi     a,SKULLGOES
        sta     MyCount
        jmp     SkullFlies

ThrowBone:
        call    AimAtHim
        mvi     a,KIND50
        call    SendThing
        mvi     a,SND39
        ret
; It flies straight on until it meets something, falls from there, and is gone on the floor.
BONEBACK .eq    26
ActBone:
        lda     FrameCount
        ani     3
        call    ShowPicture
        lda     MyAct
        ora     a
        jnz     BoneFalls
        call    MoveMe
        ora     a
        rz
        lxi     h,MyAct
        inr     m
        mvi     b,BONEBACK
; Me has met A, and goes back from there with speed B.
BouncesOff:
        mov     c,a
        ani     WALL
        jz      NotOffWall
        lda     MyXM
        ral
        mov     a,b
        cnc     Negative
        sta     MyXM
NotOffWall:
        mov     a,c
        ani     FLOOR+CEILING
        rz
        ani     FLOOR
        mov     a,b
        cnz     Negative
        sta     MyYM
        ret
Negative:
        cma
        inr     a
        ret
BoneFalls:
        mvi     c,CRITTERFALL
        call    FallTo
        rz
        mvi     a,KIND4
        jmp     BecomeKind

; A crow with a skull goes up and down about the row MyCount. Its skull stops MyTimer in every frame: once that is over it is gone, and
; the crow comes for him. While no slot is free for the skull it waits.
RIDERSWAYS .eq  25
RIDERWAITS .eq  4
ActRider:
        lda     MyAct
        ora     a
        jnz     RiderFlies
        lhld    Slot
        push    h
        call    FreeSlot
        pop     d
        xchg
        shld    Slot
        rc
        push    h
        inr     a
        mvi     a,1
        sta     MyAct
        lda     MyY+1
        sta     MyCount
        mvi     a,RIDERSWAYS
        sta     MyYM
        call    StoreMe
        pop     d
        mvi     b,KIND49
        call    SendStored
RiderFlies:
        call    CrowLooks
        lxi     b,4*256+26
        lxi     d,51*256+13
        lxi     h,MyTimer
        mov     a,m
        cpi     RIDERWAITS
        jnc     ComesForHim
        inr     m
        call    FaceHim
        lda     FrameCount
        ani     1
        inr     a
        mov     c,a              ; 1.5 a frame
        mvi     b,RIDERSWAYS
        lxi     h,MyCount
        lda     MyY+1
        cmp     m
        call    PullDown
        jmp     MoveMe

; A crow sways about its place: each of its speeds goes up and down, in steps that MyTimer and MyCount have. With GLIDES it needs only every
; second frame. Once it was hit its act is 2 and it comes for him.
CROWSWAYS .eq   25
CROWSTEP .eq    5
ActCrow:
        call    CrowLooks
        lxi     h,MyAct
        mov     a,m
        cpi     2
        jz      CrowComes
        ora     a
        jnz     CrowIsCalm
        mvi     m,GLIDES+1
        call    AnySway
        sta     MyXM
        call    AnySway
        sta     MyYM
        mvi     a,CROWSTEP
        sta     MyTimer
        sta     MyCount
CrowIsCalm:
        lda     MyShock
        ora     a
        jnz     CrowIsHit
        call    FaceHim
        lxi     h,MyXM
        lxi     d,MyTimer
        call    Sway
        lxi     h,MyYM
        lxi     d,MyCount
        call    Sway
        jmp     Drift
; The speed at HL changes by what is at DE, and that turns round at the greatest.
Sway:
        ldax    d
        mov     c,a
        add     m
        mov     m,a
        cpi     CROWSWAYS
        jz      SwayTurns
        cpi     -CROWSWAYS&$ff
        rnz
SwayTurns:
        xra     a
        sub     c
        stax    d
        ret
; A = a speed from -15 to 20 in steps of 5.
AnySway:
        call    Random
        ani     7
        mov     b,a
        add     a
        add     a
        add     b
        sui     15
        ret
CrowIsHit:
        mvi     m,2
        lxi     h,0
        shld    MyXM             ; and MyYM
CrowComes:
        lxi     b,6*256+77
        lxi     d,77*256+26
; A crow flies at him, or away from under him if it is more than B half tiles below him. C and D are its greatest speeds down and across,
; and E that with which it comes back from what it meets.
ComesForHim:
        push    d
        push    b
        call    FaceHim
        lhld    SelfY
        xchg
        lhld    MyY
        call    Subtract         ; how far it is below him
        call    Gently
        pop     b
        pop     d
        push    d
        push    b
        mov     c,a
        mov     a,h
        ora     a
        jm      ComesNearer
        cmp     b
        jc      ComesNearer
        xra     a
        sub     c
        mov     c,a
ComesNearer:
        mov     b,d
        call    HastenBy
        call    Gently
        pop     b
        mov     b,c
        mov     c,a
        mov     a,h
        ral
        call    PullDown
        lda     MyShock
        ora     a
        jz      CrowMoves
        xra     a
        sta     MyXM
        lxi     h,MyYM
        mov     a,m
        adi     5
        mov     m,a
CrowMoves:
        call    MoveMe
        pop     d
        mov     b,e
        jmp     BouncesOff
; A = 2.5 on average.
Gently:
        lda     FrameCount
        ani     1
        adi     2
        ret
; MyYM = C more if carry, else less, but no more than B either way.
PullDown:
        jc      PullsDown
        xra     a
        sub     c
        mov     c,a
PullsDown:
        lda     MyYM
        call    Quicken
        sta     MyYM
        ret
CrowLooks:
        lda     MyShock
        ora     a
        jz      TakesTurns
        mvi     a,2
        jmp     ShowPicture

; A Skullstep goes from one foot to the other, 12 pixels up in each step. It turns at a wall that is there for three frames.
STEPGOES .eq    38
STEPHOPS .eq    64
STEPFALLS .eq   17
ActStep:
        lda     MyAct
        call    ShowPicture
        mvi     a,STEPGOES
        call    GoAhead
        mvi     c,STEPFALLS
        call    FallMe
        mov     c,a
        ani     FLOOR
        jz      StepOn
        mvi     a,-STEPHOPS&$ff
        sta     MyYM
        lxi     h,MyAct
        mov     a,m
        xri     1
        mov     m,a
StepOn:
        lxi     h,MyTimer
        mov     a,c
        ani     WALL
        jz      StepIsFree
        inr     m
        mov     a,m
        cpi     3
        mvi     a,-STEPHOPS&$ff  ; it climbs what is only the upper end of a slope
        jc      StepClimbs
        call    TurnRound
        mvi     m,0
        xra     a
StepClimbs:
        sta     MyYM
        ret
StepIsFree:
        mvi     m,0
        ret

; An Armadillo walks to and fro. When a missile bursts anywhere it draws in its head, and nothing hurts it.
CURLED  .eq     32
ActArmadillo:
        lxi     h,MyTimer
        mov     a,m
        ora     a
        jnz     IsCurled
        lda     HasBurst
        ora     a
        jz      WalksOn
        mvi     m,CURLED
        lxi     h,MyBits
        mov     a,m
        ori     UNHURT
        mov     m,a
        mvi     a,2
        jmp     ShowPicture
IsCurled:
        dcr     m
        rnz
        lxi     h,MyBits
        mov     a,m
        ani     $ff-UNHURT
        mov     m,a
WalksOn:
        call    TakesTurns
        mvi     a,13
        jmp     WalkAlong

; A Skeleton leaps at him, or away from him when it is hurt, and throws a bone from the highest point. It waits while he is far below it.
SKELETONFALLS .eq 8
ActSkeleton:
        call    FaceHim
        lda     MyAct
        ora     a
        jnz     SkeletonLeaps
        sta     MyXM
        call    ShowPicture
        mvi     c,SKELETONFALLS
        call    FallTo
        rz
        lda     SelfY+1
        lxi     h,MyY+1
        sub     m
        jm      SkeletonIsReady
        cpi     8
        rnc
SkeletonIsReady:
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     2
        rc
        lxi     h,1
        shld    MyAct            ; and MyTimer
        xra     a
        sta     MyCount
HowStrong:
        call    Random
        ani     3
        jz      HowStrong
        mov     b,a
        xra     a
Stronger:
        sui     26
        dcr     b
        jnz     Stronger
        sta     MyYM
        lda     MyShock
        ora     a
        mvi     a,13
        cnz     Negative
        call    GoAhead
SkeletonLeaps:
        mvi     a,1
        call    ShowPicture
        mvi     c,SKELETONFALLS
        call    FallTo
        jz      AboveGround
        xra     a
        sta     MyAct
        ret
AboveGround:
        lda     MyYM
        dcr     a
        rm
        lxi     h,MyCount
        mov     a,m
        ora     a
        rnz
        inr     m
        jmp     ThrowBone

        .do     SHYDOG
; The fan in the Deserted House, see WindBlows.
ActWind:
        >WHICHWAY
        rz                       ; without power
        call    TakesTurns
        jmp     TakesPlace

; A dog that is shy looks at him from 96 pixels on. From 32 on it runs, away from him at first, and does not stop again.
DOGRUNS .eq     31               ; in half a frame: it gets up a slope in two steps
ActRuns:
        lda     MyAct
        ora     a
        jnz     DogIsRunning
        call    ShowPicture
        mvi     b,96
        lxi     d,32*256+16
        push    d
        call    HeIsNear
        cc      FaceHim
        pop     d
        mvi     b,32
        call    HeIsNear
        rnc
        call    FaceHim
        call    TurnRound
        lxi     h,MyAct
        inr     m
DogIsRunning:
        lhld    Slot
        shld    DogIsAt
        call    TakesTurns
; It turns at both ends of this part of the zone.
        lxi     h,MyX+1
        mov     a,m
        cpi     4
        mvi     a,1
        jc      DogTurns
        lda     MapWidth
        add     a
        sui     5
        cmp     m
        mvi     a,0
        jnc     DogHurries
DogTurns:
        call    FaceRight
        xra     a
        sta     MyXM
DogHurries:
        call    DogGoesOn
DogGoesOn:
        lxi     b,DOGRUNS*256+3
        call    HastenBy
        mvi     c,3
        call    FallMe
        ani     WALL
        rz
        call    TurnRound
        mvi     a,DOGRUNS/2
        jmp     GoAhead

        .fi
; A dog that barks at him who is within 64 pixels. 10: it barks whatever he does. 12: it is quiet.
BARKSEACH .eq   5                ; frames
ActBarks:
        lda     MyAct
        cpi     10
        jz      Barks
        jnc     ActPerson
        call    FaceHim
        mvi     b,64
        lxi     d,16*256+16
        call    HeIsNear
        jnc     ActPerson
Barks:
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     BARKSEACH
        jc      IsBarking
        mvi     m,0
        xra     a
IsBarking:
        cpi     2
        jmp     FirstOrNext
; Jenka shuts her eyes now and then.
ActJenka:
        lda     FrameCount
        ani     63
        cpi     3
; Her picture, or the dog's: the second if carry.
FirstOrNext:
        mvi     a,0
        ral
        jmp     ShowPicture
; People that only stand there, and a dog that sleeps.
ActPerson:
        xra     a
        jmp     ShowPicture
