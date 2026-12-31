; The Red Demon's hall in the Last Cave (Hidden): 276, what he throws, 277, the force fields that shut it, 13, and the lines that wake him, 46. And 253,
; which holds energy.

; The original's acts: below 10 he waits, 10: he is woken, 11: he aims and throws three times, 20: he crouches, 21: he leaps, and throws three times,
; 22: he has landed, 50: he is beaten, and falls, 51: he lies there. MyTimer counts the original's ticks.
AIMSFOR .eq     61
DUCKSDOWN .eq    21
RECOVERS .eq    22               ; the frame in which it lands is lost, 1.6 of them on average
FIRSTTHROW .eq  30               ; and the next two after 10 each
ARMISUP .eq     4
THROWNFROM .eq  10*32            ; in his leap from so much higher
LEAPSUP .eq     -77&$ff
LEAPSBY .eq     13
DEMONFALLS .eq  5
DEMONMORE .eq   45               ; he has 300, and MyLife at most 255
DEMONWORTH .eq  19
ActDemon:
        lxi     h,DemonGoes
        push    h
        lda     MyAct
        cpi     50
        jnc     DemonIsDone
        call    FaceHim
        lda     MyAct
        cpi     10
        jc      DemonWaits
        jz      DemonIsWoken
        cpi     20
        jc      DemonAims
        jz      DemonCrouches
        cpi     22
        jc      DemonLeaps
        mvi     a,1
        call    ShowPicture
        mvi     c,RECOVERS
        call    TicksGo
        rc
        jmp     DemonAgain
DemonWaits:
        xra     a
        call    ShowPicture
        lda     ScriptOn         ; never while another event goes on: that may be his death
        ora     a
        jnz     NoShotMeets
        mvi     a,FLAG1321       ; he was beaten before the seam: all that comes of it once more
        call    TestFlag
        jz      NoShotMeets
        sta     MyCount          ; and it leaves nothing any more
        lda     MyEvent
        call    StartEvent
NoShotMeets:
        lxi     h,MyBits
        mov     a,m
        ori     UNTOUCHED
        mov     m,a
        ret
DemonIsWoken:
        lxi     h,MyBits
        mov     a,m
        ani     $ff-UNTOUCHED
        mov     m,a
        mvi     a,DEMONMORE
        sta     LifeToCome
        xra     a
; A = how long he has aimed already.
DemonAgain:
        mvi     l,11
        mvi     b,2
; Act L begins, A ticks ago, with picture B.
DemonNow:
        mov     h,a
        shld    MyAct            ; and MyTimer
        mov     a,b
        jmp     ShowPicture
DemonAims:
        mvi     c,AIMSFOR
        call    TicksGo
        mvi     l,20
        mvi     b,1
        jnc     DemonNow
        lxi     h,0
        call    DemonThrows
        mvi     a,2
        jmp     ArmShows
DemonCrouches:
        mvi     c,DUCKSDOWN
        call    TicksGo
        rc
        mvi     l,21
        mvi     b,4
        call    DemonNow
        mvi     a,LEAPSUP
        sta     MyYM
        mvi     a,LEAPSBY
        jmp     GoAhead
DemonLeaps:
        mvi     c,255
        call    TicksGo
        lxi     h,-THROWNFROM
        call    DemonThrows
        mvi     a,4
ArmShows:
        aci     0
        jmp     ShowPicture

DemonIsDone:
        push    psw
        call    NoShotMeets
        pop     psw
        cpi     51
        rnz
        mvi     a,6
        call    ShowPicture
        lxi     h,MyXM           ; he slides on a little, by half as much each time, and to the left as to the right
        mov     a,m
        ral
        mov     a,m
        aci     0
        mov     b,a
        ral
        mov     a,b
        rar
        mov     m,a
        ret

; However it goes, he falls.
DemonGoes:
        mvi     c,DEMONFALLS
        call    FallMe
        ani     FLOOR
        jz      DemonLives
        lda     MyAct
        cpi     50
        jz      DemonDrops
        cpi     21
        jnz     DemonLives
        lxi     h,22
        shld    MyAct            ; and MyTimer
        xra     a
        sta     MyXM
        mvi     a,1
        call    ShowPicture
        call    ShakeHouse
; What he has beyond a byte comes as soon as there is room.
DemonLives:
        lda     MyLife
        ral
        rc
        lxi     h,LifeToCome
        mov     a,m
        mvi     m,0
        lxi     h,MyLife
        add     m
        mov     m,a
        ret
DemonDrops:
        inr     a
        sta     MyAct
        lda     MyCount
        ora     a
        lxi     d,0
        mvi     a,KIND1          ; worth DEMONWORTH: see ActEnergy
        cz      SendThing
        call    SmokeHere
        call    SmokeHere
        call    ShakeHouse
        mvi     a,SND72
        ret

; MyTimer goes on by the ticks of this frame. Carry if it is less than C, else it begins anew with what is over, which is A, too.
TicksGo:
        lxi     h,MyTimer
        lda     TicksNow
        add     m
        mov     m,a
        sub     c
        rc
        mov     m,a
        ret

; Carry if his arm is up. As it goes up he throws, from HL below his place.
DemonThrows:
        lda     MyTimer
        sui     FIRSTTHROW
        cmc
        rnc
        cpi     2*10+ARMISUP
        rnc
WhichThrow:
        sui     10
        jnc     WhichThrow
        adi     10
        cpi     ARMISUP
        rnc
        xchg
        lxi     h,TicksNow
        cmp     m
        jnc     HoldsArmUp
        lhld    MyY
        push    h
        dad     d
        shld    MyY
        call    AimAtHim
        mvi     a,KIND277
        call    SendThing
        pop     h
        shld    MyY
        mvi     a,SND39
HoldsArmUp:
        stc
        ret

; It flies until it touches anything. The original's slopes reach a quarter of a tile higher than they look, and the bump in the middle of the hall
; so stops what is thrown along the floor. It moves so much lower here, for the floor makes no more than a tick of that.
SLOPESREACH .eq 4*32
ActDemonShot:
        lda     FrameCount
        ani     1
        call    ShowPicture
        lhld    MyY
        lxi     d,SLOPESREACH
        dad     d
        shld    MyY
        call    MoveMe
        lhld    MyY
        lxi     d,-SLOPESREACH
        dad     d
        shld    MyY
        ora     a
        rz
        call    SmokeHere
        call    SmokeHere
        jmp     RemoveMe

; Act 0: its tile is not there yet, 1: it is, 20: it goes.
ActField:
        lxi     h,MyAct
        mov     a,m
        ora     a
        mvi     b,TILESHIELD
        jz      FieldChanges
        cpi     20
        jc      ShieldIsUp
        call    RemoveMe
        mvi     b,TILEEMPTY
        jmp     FieldIsGone
FieldChanges:
        inr     m
FieldIsGone:
        push    b
        lhld    MyY
        call    WhichTile
        mov     c,a
        lhld    MyX
        call    WhichTile
        mov     h,a
        pop     psw
        mov     b,h
        jmp     SetTile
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

; A line from the hall's floor to its ceiling: it is always as high as he is.
ActTrigger:
        lxi     h,MyBits
        mov     a,m
        ori     RUNSONTOUCH
        mov     m,a
        lhld    SelfY
        mov     a,h
        cpi     24               ; the hall's floor, row 12, stops it: nobody below wakes the Demon
        rnc
        shld    MyY
        ret

; Its number says how much energy it holds: see LeaveWorth.
ActCapsule:
        lda     FrameCount
        rrc
        ani     1
        jmp     ShowPicture
