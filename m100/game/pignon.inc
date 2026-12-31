; Ma Pignon, the small ones that he shakes down, and the rocks.
; 0: he stands and blinks. 3: the fight begins. 4: he has landed, and crouches. 5: he hops. 6: he falls out of the ceiling. 7: he takes breath. 8: he
; flies at the wall. 9: rocks fall. 10: he runs until he is under him. 11: he crouches there. 12: he shoots up. 13: small ones fall. 14: he is beaten.
; What comes after he has crouched goes by MyCount: four hops and he flies, twice, then two hops and he runs. The original counts so, too.
FIGHTS  .eq     3
DUCKSFOR .eq    4
BREATHES .eq    4
SHAKESFOR .eq   10
HOPUP   .eq     -116&$ff
HOPFALL .eq     21
HOPSIDE .eq     51
CHARGES .eq     77
RUNSFOR .eq     51
SHOOTSUP .eq    -102&$ff
LANDSAT .eq     20               ; half tiles
MORELIFE .eq    45               ; he has 300, and MyLife at most 255
ISBEATEN .eq    255              ; of LifeToCome: the small ones go with him
SMALLLIVES .eq  94
ActPignon:
        lda     MyAct
        sui     FIGHTS
        jm      PignonWaits
        cpi     FIGHTACTS
        jnc     PignonIsBeaten
        lxi     h,PignonDone
        push    h
        lxi     h,PignonActs
        add     a
        mov     e,a
        mvi     d,0
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        xchg
        pchl
PignonActs .dw  PignonBegins,PignonCrouches,PignonHops,PignonSinks,PignonBreathes,PignonFlies
        .dw     PignonRocks,PignonRuns,PignonIsUnder,PignonShoots,PignonSmalls
FIGHTACTS .eq  *-PignonActs/2
; What he does to who touches him, and $80 if nothing can hurt him.
PignonHarms .db 0,1,1,3,1,$8a,4,1,1,$8a,10

PignonWaits:
        call    PassesShots
        mvi     b,32
        lxi     d,100*256+100
        call    HeIsNear
        cc      FaceHim
        mvi     c,10
        call    FallMe
        jmp     ActMegane

PignonIsBeaten:
        call    PassesShots
        mvi     a,ISBEATEN
        sta     LifeToCome
        lxi     h,MyX
        mvi     a,32
        xra     m
        mov     m,a
        mvi     c,5
        call    FallMe
        mvi     a,8
        jmp     ShowPicture
PassesShots:
        lxi     h,MyBits
        mov     a,m
        ori     UNTOUCHED
        mov     m,a
        ret

PignonDone:
        lda     MyLife
        ral
        jc      PignonLives
        lxi     h,LifeToCome
        mov     a,m
        mvi     m,0
        lxi     h,MyLife
        add     m
        mov     m,a
PignonLives:
        lda     MyAct
        lxi     d,PignonHarms-FIGHTS
        mov     l,a
        mvi     h,0
        dad     d
        mov     a,m
; A as in PignonHarms.
PignonHurts:
        push    psw
        ral
        cnc     IsSafe
        lxi     h,MyBits
        mov     a,m
        jc      NoneHurtsHim
        ani     $ff-UNHURT-UNTOUCHED
        jmp     KnowsHurt
NoneHurtsHim:
        ori     UNHURT
KnowsHurt:
        mov     m,a
        pop     psw
        ani     $7f
HurtsBy:
        push    psw
        call    Touches
        pop     b
        rnc
        mov     a,b
        ora     a
        rz
        jmp     HarmHim
; Carry if a missile, its burst or a stroke of the Blade is about.
IsSafe:
        lxi     h,Shots
        mvi     c,MOSTSHOTS
NextAbout:
        mov     a,m
        lxi     d,2
        dad     d
        ora     a
        jz      NotAbout
        mov     a,m
        ral
        rc
        mov     a,m
        ani     $f0
        cpi     ISBLADE
        stc
        rz
NotAbout:
        lxi     d,SHOTSIZE-2
        dad     d
        dcr     c
        jnz     NextAbout
        ora     a
        ret

PignonBegins:
        xra     a
        sta     MyCount
        mvi     a,MORELIFE
        sta     LifeToCome
PignonLands:
        xra     a
        sta     MyXM
        mvi     l,4
; Act L begins.
PignonNow:
        mvi     h,0
        shld    MyAct            ; and MyTimer
        ret

PignonCrouches:
        mvi     a,2
        call    ShowPicture
        mvi     b,DUCKSFOR
        call    MyTime
        rc
        call    FaceHim
        lxi     h,MyCount
        inr     m
        mov     a,m
        mvi     l,7
        cpi     5
        jz      PignonNow
        cpi     10
        jz      PignonNow
        cpi     13
        jnz     HopsNow
        xra     a
        sta     MyCount
        mvi     l,10
        jmp     PignonNow
HopsNow:
        call    Random
        ani     127
        cpi     2*HOPSIDE+1
        jnc     HopsNow
        sui     HOPSIDE
        sta     MyXM
        mvi     a,HOPUP
        sta     MyYM
        mvi     a,SND30
        mvi     l,5
        jmp     PignonNow

PignonHops:
        call    FaceHim
        lxi     h,MyYM
        mov     a,m
        mvi     b,3
        adi     26
        jm      HopIsSeen
        mvi     b,0
        cpi     53
        jc      HopIsSeen
        mvi     b,4
HopIsSeen:
        mov     a,b
        call    ShowPicture
        mvi     c,HOPFALL
        call    FallMe
        mov     b,a
        ani     WALL
        jz      HopsOn
        lxi     h,MyXM
        xra     a
        sub     m
        mov     m,a
HopsOn:
        mov     a,b
        ani     FLOOR
        rz
        jmp     PignonLands

; Out of the ceiling, through all that is above the middle of the room.
PignonSinks:
        lda     MyY+1
        cpi     16
        jnc     PignonHops
        mvi     a,4
        call    ShowPicture
        mvi     c,20
; Fall faster by C, and through everything.
SinksThrough:
        lda     MyYM
        add     c
        jm      SinksOn
        cpi     TOPFALL
        jc      SinksOn
        mvi     a,TOPFALL
SinksOn:
        sta     MyYM
        jmp     Drift

PignonBreathes:
        mvi     a,5
        call    ShowPicture
        mvi     b,BREATHES
        call    MyTime
        rc
        mvi     a,CHARGES
        call    GoAhead
        mvi     l,8
        jmp     PignonNow

PignonFlies:
        mvi     b,6
        call    Flickers
        call    MoveMe
        ani     WALL
        rz
        mvi     l,9
ShakesNow:
        call    PignonNow
        mov     l,h
        shld    MyXM             ; and MyYM
        jmp     ShakeHouse
; Picture B or the next, in turns.
Flickers:
        lda     FrameCount
        ani     1
        add     b
        jmp     ShowPicture

PignonRocks:
        mvi     b,6
        call    Flickers
        mvi     b,KIND314
        mvi     a,2
        jmp     ShakesOn
PignonSmalls:
        call    PointsUp
        mvi     b,KIND315
        xra     a
ShakesOn:
        call    ShakesLoose
        mvi     b,SHAKESFOR
        call    MyTime
        rc
        mvi     l,6
        jmp     PignonNow
; In every other frame one of kind B falls from half tile A, in some column from 4 to 16.
ShakesLoose:
        mov     c,a
        lda     MyTimer
        rar
        rc
        push    b
        call    StoreMe
        pop     b
        mov     h,c
        mvi     l,0
        shld    MyY
NoSuchColumn:
        call    Random
        ani     15
        cpi     13
        jnc     NoSuchColumn
        adi     4
        add     a
        mov     h,a
        mvi     l,0
        shld    MyX
        mov     d,l
        mov     e,l
        jmp     SendStored

PignonRuns:
        mvi     b,9
        call    Flickers
        mvi     a,RUNSFOR
        call    GoAhead
        call    MoveMe
        mvi     b,6              ; they run at each other with 11 dots a frame
        lxi     d,100*256+100
        call    HeIsNear
        rnc
        xra     a
        sta     MyXM
        mvi     l,11
        jmp     PignonNow

PignonIsUnder:
        mvi     a,2
        call    ShowPicture
        mvi     b,2
        call    MyTime
        rc
        mvi     a,SHOOTSUP
        sta     MyYM
        mvi     a,SND25
        mvi     l,12
        jmp     PignonNow

PignonShoots:
        call    PointsUp
        call    Drift
        lda     MyY+1
        cpi     2
        rnc
        mvi     l,13
        jmp     ShakesNow
PointsUp:
        lda     FrameCount
        ani     1
        mvi     a,3
        jz      ShowPicture
        mvi     a,11
        jmp     ShowPicture

; A small one does as he does in acts 4 and 5, once it is out of the ceiling. MyCount is its age.
ActSpore:
        lxi     h,MyCount
        inr     m
        mov     a,m
        cpi     SMALLLIVES
        jnc     SporeGoes
        lda     LifeToCome
        cpi     ISBEATEN
        jz      SporeGoes
        lda     MyAct
        ora     a
        jz      SporeFalls
        cpi     5
        jz      SporeHops
        mvi     a,2
        call    ShowPicture
        mvi     b,DUCKSFOR
        call    MyTime
        cnc     HopsNow
        jmp     SporeHurts
SporeHops:
        call    PignonHops
SporeHurts:
        mvi     a,3
        jmp     PignonHurts
SporeFalls:
        call    PignonSinks
        mvi     a,$83
        jmp     PignonHurts
SporeGoes:
        call    SmokeHere
        jmp     RemoveMe

; A rock falls to the floor, act 1, and on through it. It hurts who is below it.
ActPuff:
        mvi     c,13
        call    SinksThrough
        call    BeatsWings
        lda     MyAct
        ora     a
        lda     MyY+1
        jnz     PuffIsLow
        cpi     LANDSAT
        jc      PuffHurts
        lxi     h,1
        shld    MyAct
        mvi     a,-26&$ff
        sta     MyYM
        mvi     a,3
        sta     Shake
        mvi     a,SND12
        call    SmokeHere
        call    SmokeHere
        jmp     PuffHurts
PuffIsLow:
        cpi     2*17
        jnc     RemoveMe
PuffHurts:
        lhld    SelfY
        xchg
        lhld    MyY
        mov     a,l
        sub     e
        mov     a,h
        sbb     d
        rnc
        mvi     a,10
        jmp     HurtsBy
