; The monsters' nest: Fire Whirrs, armoured Gaudis, their eggs, Buyobuyos and what lets them out, and the Fuzz.

; What the button has opened is so in each piece that is loaded after it.
OpenShafts:
        xra     a                ; and nobody shoots there yet
        sta     HerWait
        sta     HerBurst
        mvi     a,FLAG782
        call    TestFlag
        jz      ForgetAround
        lxi     h,Opened         ; stage, column, row, tile
NextOpened:
        lda     Stage
        cmp     m
        inx     h
        mov     b,m
        inx     h
        mov     c,m
        inx     h
        mov     a,m
        inx     h
        push    h
        cz      SetTile
        pop     h
        mov     a,l
        cpi     #OPENEDEND&$ff
        jnz     NextOpened
        jmp     ForgetAround

; A Fire Whirr swings up and down about the height at which it began (MyCount). When he has been within ten tiles of it for a
; while it blows flames at him. MyTimer counts that.
WHIRRSWING .eq  26
FLAMESPEED .eq  26               ; a pixel a tick
FLAMESLAST .eq  80
FLAMESAT .eq    7
FLAMESAGAIN .eq -31
ActWhirr:
        call    FaceHim
        call    TakesTurns
        mvi     b,WHIRRSWING
        call    SwingAbout
        lxi     b,20*256+10
        call    HeIsAround
        rnc
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     FLAMESAT
        rnz
        mvi     m,FLAMESAGAIN&$ff
        mvi     a,FLAMESPEED
        call    GoAhead
        mov     e,a
        mvi     d,0
        mvi     a,KIND172
        call    SendThing
        jmp     SheAims

; Carry if he is less than B half tiles across and C down from Me.
HeIsAround:
        lxi     h,SelfX+1
        jmp     IsAround

; Wait for up to 16 frames at first, with carry. Then go faster by 2.5 a frame towards the height where it began, but no faster than B.
SWINGS  .eq     18               ; its act then, and before that it counts up to it
SwingAbout:
        lxi     h,MyAct
        mov     a,m
        cpi     SWINGS
        jz      SwingsOn
        inr     m
        ora     a
        jz      SwingBegins
        cpi     SWINGS-1
        rc
        mov     a,b
        sta     MyYM
        jmp     SwingsOn
SwingBegins:
        lda     MyY+1
        sta     MyCount
        call    Random
        ani     15
        inr     a
        sta     MyAct
        stc
        ret
SwingsOn:
        lda     FrameCount
        ani     1
        adi     2
        mov     c,a
        lxi     h,MyCount
        lda     MyY+1
        cmp     m
        jc      SwingsBack       ; it is above
        mov     a,c
        cma
        inr     a
        mov     c,a
SwingsBack:
        lda     MyYM
        call    Quicken
        sta     MyYM
        push    psw
        xra     a
        sta     Hits
        call    MoveDown
        pop     psw              ; a roof or floor stops it, but not its speed
        sta     MyYM
        ora     a
        ret

; The flames go straight on, up to a wall.
ActFlames:
        call    TakesTurns
        call    MoveMe
        ani     WALL
        jnz     SparkEnds
        mvi     b,FLAMESLAST     ; or they would wait for him where he does not see them
        call    MyTime
        rc
        jmp     SparkEnds

; An armoured Gaudi. It waits until he is within twelve tiles, crouches, hops to where it began and beyond, and at every third time leaps high and
; throws two blades. The low half of its act is what it does, the high half how many hops it has made. MyCount is where it began.
ARMOURWORTH .eq 15
AWAITS  .eq     1
ACROUCHES .eq   2
AHOPS   .eq     3
ALEAPS  .eq     4
ALANDS  .eq     5
ONEHOP  .eq     $10
HOPSPEED .eq    26
LEAPSPEED .eq   6
BLADE1  .eq     10               ; frames after it has leapt
BLADE2  .eq     13
ActArmoured:
        call    FaceHim
        lxi     h,MyTimer
        inr     m
        lda     MyAct
        ani     $0f
        jz      ArmouredBegins
        dcr     a
        jz      ArmouredWaits
        dcr     a
        jz      ArmouredCrouches
        dcr     a
        jz      ArmouredFlies
        dcr     a
        jz      ArmouredLeaps
        lda     MyXM             ; it slides on a little
        mov     b,a
        ral
        mov     a,b
        rar
        sta     MyXM
        lxi     h,MyTimer
        mov     a,m
        cpi     2
        jc      ArmouredFalls
        jmp     ArmouredStands
ArmouredBegins:
        lda     MyX+1
        sta     MyCount
        lxi     h,2*256+AWAITS
        shld    MyAct            ; and MyTimer
        jmp     ArmouredFalls
ArmouredStands:
        lda     MyAct
        ani     $f0
        ori     AWAITS
        sta     MyAct
        xra     a
        sta     MyTimer
        sta     MyXM
        call    ShowPicture
        jmp     ArmouredFalls
ArmouredWaits:
        call    ShowPicture      ; A = 0
        lda     MyTimer
        cpi     4
        jc      ArmouredFalls
        lxi     b,24*256+20
        call    HeIsAround
        jnc     ArmouredFalls
        lxi     h,MyAct
        inr     m
        xra     a
        sta     MyTimer
        inr     a
        call    ShowPicture
        jmp     ArmouredFalls
ArmouredCrouches:
        mvi     a,2
        call    ShowPicture
        xra     a
        sta     MyTimer
        lxi     h,MyAct
        mov     a,m
        adi     ONEHOP
        cpi     3*ONEHOP
        lxi     b,-HOPSPEED&$ff*256+HOPSPEED
        jc      ArmouredHops
        mvi     a,ALEAPS-1
        lxi     b,-TOPFALL&$ff*256+LEAPSPEED
ArmouredHops:
        inr     a                ; AHOPS or ALEAPS
        mov     m,a
        mov     a,b
        sta     MyYM
        lxi     h,MyCount
        lda     MyX+1
        cmp     m
        mov     a,c
        jc      ArmouredTurned   ; to the right, if it is left of where it began
        cma
        inr     a
ArmouredTurned:
        sta     MyXM
        jmp     ArmouredFalls
ArmouredLeaps:
        lda     MyTimer
        cpi     BLADE1
        jz      ThrowsBlade
        cpi     BLADE2
        mvi     a,2
        jnz     ArmsDown
ThrowsBlade:
        mvi     a,KIND174
        call    ShootAtHim
        call    SheAims
        mvi     a,3
ArmsDown:
        call    ShowPicture
ArmouredFlies:
        call    ArmouredFalls
        ani     FLOOR
        rz
        lxi     h,MyAct
        mov     a,m
        ani     $f0
        ori     ALANDS
        mov     m,a
        xra     a
        sta     MyTimer
        inr     a
        call    ShowPicture
        mvi     a,SND23
        ret
ArmouredFalls:
        mvi     c,GAUDIPULL
        jmp     FallMe

; It has no more life than its armour. MyCount says so when it has fallen.
ArmourBursts:
        call    GaudiFalls
        sta     MyCount          ; A = its speed
        ret

; What it throws flies straight on, springs back from whatever it meets first, falls, and is gone at the floor.
ActBlades:
        call    TakesTurns
        lda     MyAct
        ora     a
        jnz     BladesFall
        lda     MyXM
        push    psw
        call    MoveMe
        pop     b
        ora     a
        rz
        lxi     h,MyAct
        inr     m
        mov     c,a
        ani     WALL
        mov     a,b
        jz      NoWallMet
        ora     a
        mvi     a,HOPSPEED
        jm      NoWallMet
        mvi     a,-HOPSPEED&$ff
NoWallMet:
        sta     MyXM
        mov     a,c
        ani     FLOOR
        mvi     a,-HOPSPEED&$ff
        jnz     SpringsUp
        mov     a,c
        ani     CEILING
        jz      SpringsAside
        mvi     a,HOPSPEED
SpringsUp:
        sta     MyYM
SpringsAside:
        mvi     a,SND31
        ret
BladesFall:
        mvi     c,GAUDIPULL
        >FALLSTO
        rz
        jmp     RemoveMe

; An egg falls to the floor, or up to the roof if it faces right. From then on it only needs to be looked at when it is hit.
EGGPULL .eq     5
ActEgg:
        xra     a
        call    ShowPicture
        lda     MyAct
        ora     a
        rnz
        >WHICHWAY
        mvi     c,EGGPULL
        jz      EggFalls
        mvi     c,-EGGPULL&$ff
EggFalls:
        call    FallMe
        ani     CEILING+FLOOR
        rz
        mvi     a,STAYSHID
        sta     MyAct
        ret

; Me, an egg or what lets out Buyobuyos, is broken. Its shell stays, and what it was worth lies there, too.
LeavesShell:
        sui     KIND175-1        ; 1 for an egg, 2 for the other
        lxi     h,MyShock
        mvi     m,0
        call    ShowPicture
        lda     MyBits
        ani     $ff-HARMS
        ori     UNTOUCHED
        sta     MyBits
        mvi     a,STAYSHID
        sta     MyAct
        sta     MyLife           ; a second shot in the same frame breaks nothing more
        lhld    Slot
        push    h
        call    StoreMe
        call    FreeSlot
        jc      NotSent
        call    LeaveNow
        call    StoreMe
        jmp     NotSent

; What lets out Buyobuyos: when he has been within ten tiles for a while, on the side to which it opens, one, three times, and then it rests.
OPENSAT .eq     4
OPENSFOR .eq    3
LETSOUT .eq     77
ActNest:
        lda     MyAct
        ora     a
        jnz     NestOpens
        call    ShowPicture
        lxi     b,20*256+20
        call    HeIsAround
        rnc
        >WHICHWAY                ; it hangs from the roof
        lda     SelfY+1
        lxi     h,MyY+1
        jnz     NestHangs
        sub     m
        jmp     IsHeBefore
NestHangs:
        mov     b,a
        mov     a,m
        sub     b
IsHeBefore:
        cpi     2
        rp                       ; he is a tile or more behind it
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     OPENSAT
        rnz
        mvi     m,0
        jmp     NextAct
NestOpens:
        call    TakesTurns
        mvi     b,OPENSFOR
        call    MyTime
        rc
        xra     a
        sta     MyAct
        lxi     h,MyCount
        inr     m
        mvi     a,2
        cmp     m
        mvi     a,OPENSAT-7
        jnc     ComesSoon
        mvi     m,0
        mvi     a,OPENSAT-32
ComesSoon:
        sta     MyTimer
        mvi     a,SND39
        call    SheAims
        call    StoreMe
        >WHICHWAY
        lxi     h,MyY+1
        lxi     d,LETSOUT*256
        jz      LetsOneUp
        inr     m
        jmp     LetsOneOut
LetsOneUp:
        lxi     d,-LETSOUT&$ff*256
        dcr     m
LetsOneOut:
        mvi     b,KIND177
        jmp     SendStored

; A Buyobuyo flies on until it is beside him, and comes a pixel a tick to the side where he was then, swinging up and down, and to and fro if it began
; the other way. Any wall ends it. MyAct is 1 or 2 for the way in which its speed up and down changes, and MyCount where it should be across.
BUYOSWING .eq   25
BUYOMOST .eq    51
BUYOFOR .eq     94
ActBuyobuyo:
        call    TakesTurns
        lxi     h,MyAct
        mov     a,m
        ora     a
        jnz     BuyobuyoComes
        lda     MyYM
        ora     a
        mvi     a,BUYOMOST
        jp      BuyobuyoUp
        mvi     a,-BUYOMOST&$ff
BuyobuyoUp:
        sta     MyYM
        lhld    MyY
        xchg
        lhld    SelfY
        lxi     b,16*256+16
        call    IsWithin
        jnc     BuyobuyoMoves
        call    FaceHim
        call    Random
        mov     b,a
        ani     1
        inr     a
        sta     MyAct
        dcr     a
        mvi     a,BUYOSWING
        jz      BuyobuyoTurns
        mvi     a,-BUYOSWING&$ff
BuyobuyoTurns:
        sta     MyYM
        mov     a,b
        ani     2
        mvi     a,BUYOSWING
        jz      BuyobuyoAside
        mvi     a,-BUYOSWING&$ff
BuyobuyoAside:
        sta     MyXM
        call    SmallX
        sta     MyCount
BuyobuyoMoves:
        call    MoveMe
        ora     a
        rz
        jmp     SparkEnds
BuyobuyoComes:
        mov     c,m
        lda     MyYM
        dcr     c
        jnz     BuyobuyoRises
        sui     5                ; from 25 down to -25
        cpi     -BUYOSWING&$ff
        jmp     DoesItTurn
BuyobuyoRises:
        adi     5
        cpi     BUYOSWING
DoesItTurn:
        sta     MyYM
        jnz     TurnsNotYet
        mov     a,m
        xri     3
        mov     m,a
TurnsNotYet:
        lda     FrameCount       ; 6.4 half pixels a frame
        ani     1
        mvi     b,6
        jz      GoalMoves
        inr     b
GoalMoves:
        >WHICHWAY
        mov     a,b
        jnz     GoalIsRight
        cma
        inr     a
GoalIsRight:
        lxi     h,MyCount
        add     m
        mov     m,a
        call    SmallX
        lxi     h,MyCount
        sub     m
        mvi     c,5
        jm      GoalIsAhead
        mvi     c,-5&$ff
GoalIsAhead:
        lda     MyXM
        mvi     b,BUYOMOST
        call    Quicken
        sta     MyXM
        mvi     b,BUYOFOR
        call    MyTime
        jc      BuyobuyoMoves
        jmp     SparkEnds
; A = where Me is across, in half pixels of the original, of 128 pixels.
SmallX:
        lhld    MyX
        dad     h
        dad     h
        dad     h
        dad     h
        mov     a,h
        ret

; A Fuzz swings as a Whirr does, but further. Five small ones go round it, and come after him when it is dead. MyXM is how far round they are,
; and MyTimer how far round the next will be, for which there may be no room yet.
FUZZSWING .eq   38
FUZZTURNS .eq   13               ; of 256, a frame
SMALLONES   .eq     5
ActFuzz:
        lda     MyAct
        ora     a
        jnz     MoreBalls
        mvi     a,120
        sta     MyXM
MoreBalls:
        lda     MyTimer
        cpi     SMALLONES*51
        jz      FuzzHasBalls
        lhld    Slot
        push    h
        call    FreeSlot
        pop     h
        shld    Slot
        jc      FuzzHasBalls
        lxi     h,MyTimer
        mov     e,m
        mvi     a,51
        add     e
        mov     m,a
        push    d
        call    StoreMe
        lxi     d,-THINGS
        lhld    Slot
        dad     d
        dad     h
        dad     h
        dad     h
        dad     h
        mov     a,h              ; which one it is
        pop     d
        mov     d,a
        mvi     b,KIND188
        call    SendStored
        call    PeekKeys         ; three of them can begin at once
        jmp     MoreBalls
FuzzHasBalls:
        call    FaceHim
        call    TakesTurns
        mvi     b,FUZZSWING
        call    SwingAbout
        rc
        lxi     h,MyXM
        mov     a,m
        adi     FUZZTURNS
        mov     m,a
        ret

; One of the five: MyXM is how much further round than the first it is, and MyYM which slot the Fuzz has.
BALLMOST .eq    102
ActFuzzBall:
        call    FaceHim
        xra     a
        call    ShowPicture
        lda     MyAct
        ora     a
        jnz     BallComes
        lda     MyYM
        mov     l,a
        mvi     h,0
        dad     h
        dad     h
        dad     h
        dad     h
        lxi     d,Things
        dad     d
        mov     a,m
        cpi     KIND187
        jnz     BallIsFree
        inx     h
        inx     h
        call    NextWord         ; HL = where it is across, DE = the place after that
        push    h
        xchg
        call    NextWord
        push    h
        lxi     h,MyXM-MyY-2     ; its count of how far round they are
        dad     d
        lda     MyXM
        add     m
        push    psw
        adi     64
        call    SineOf           ; 32 pixels up and down
        dad     h
        dad     h
        dad     h
        pop     psw
        pop     d
        dad     d
        shld    MyY
        call    SineOf           ; and 20 across
        mov     d,h
        mov     e,l
        dad     h
        dad     h
        dad     d
        pop     d
        dad     d
        shld    MyX
        ret
BallIsFree:
        lxi     h,MyAct
        inr     m
        call    Random
        ani     31
        sui     16
        sta     MyXM
        call    Random
        ani     31
        sui     16
        sta     MyYM
BallComes:
        lxi     b,BALLMOST*256+5
        call    HastenBy
        lhld    MyY
        xchg
        lhld    SelfY
        call    Subtract
        mov     a,h
        ora     a
        lxi     b,HOPSPEED*256+5
        jp      BallSinks
        mvi     c,-5&$ff
BallSinks:
        lda     MyYM
        call    Quicken
        sta     MyYM
        jmp     Drift

        .in     game/sine.inc
