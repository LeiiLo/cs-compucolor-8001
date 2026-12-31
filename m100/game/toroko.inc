; The storehouse of the Sand Zone: who plays which part there, and Toroko after the red flower with her blocks and flowers.

; Everything that somebody does there, or outside, is a line of this table: a sound at the beginning, how fast ahead and how fast down it
; begins (KEEPS: as before), a picture, how much faster it falls, until when, and what comes after that. A line lasts until one of the
; sides in it is touched, or for ENDSAFTER+n frames, or, with 0, until a script says something else.
KEEPS   .eq     $80
INTURNS .eq     $40              ; the picture, and the one after it
COMESANDGOES .eq $80             ; the picture, and none
ENDSAFTER .eq   $80
ANDTURNS .eq    $80              ; it goes on the other way
GOESAWAY .eq    $ff
ROLESIZE .eq    7
TOROKOFALL .eq  5
Roles:
; Toroko's come first: she grows, 3: waits, 4: crouches, leaps, lifts a block, throws it, falls, lands. 10: lifts one where she stands,
; and throws it.
        .db     0,0,0,0,TOROKOFALL,ENDSAFTER+16,1
        .db     0,0,0,INTURNS,TOROKOFALL,ENDSAFTER+16,2
        .db     0,0,0,1,TOROKOFALL,ENDSAFTER+16,3
        .db     0,0,0,1,TOROKOFALL,0,3
        .db     0,0,0,2,TOROKOFALL,ENDSAFTER+3,5
        .db     0,26,-77&$ff,3,TOROKOFALL,ENDSAFTER+4,6
        .db     0,KEEPS,KEEPS,4,TOROKOFALL,ENDSAFTER+10,7
        .db     0,KEEPS,KEEPS,5,TOROKOFALL,ENDSAFTER+1,8
        .db     0,KEEPS,KEEPS,3,TOROKOFALL,FLOOR,9
        .db     SND26,KEEPS,KEEPS,2,TOROKOFALL,ENDSAFTER+7,3
        .db     0,0,0,4,TOROKOFALL,ENDSAFTER+9,11
        .db     0,0,0,5,TOROKOFALL,ENDSAFTER+1,3
; 12: she is beaten, falls, lies on her knees, screams, is small and big in turns, small, and lies there. 18: she turns to dust.
        .db     0,KEEPS,KEEPS,3,TOROKOFALL,FLOOR,13
        .db     SND26,KEEPS,KEEPS,2,TOROKOFALL,ENDSAFTER+16,14
        .db     0,0,0,1,TOROKOFALL,ENDSAFTER+16,15
        .db     0,0,0,INTURNS,TOROKOFALL,ENDSAFTER+31,16
        .db     0,0,0,0,TOROKOFALL,ENDSAFTER+32,17
        .db     0,0,0,6,TOROKOFALL,0,17
        .db     SND29,0,0,COMESANDGOES+6,TOROKOFALL,ENDSAFTER+31,GOESAWAY
; The others', which are counted from here. 0 stands. 1 runs. 2 hops, then runs. 3 is thrown down, 4 lies there.
OTHERS  .eq     19
PERSONFALL .eq  10
        .db     0,0,0,0,PERSONFALL,0,0
        .db     0,51,0,INTURNS,PERSONFALL,0,1
        .db     0,13,-51&$ff,INTURNS,PERSONFALL,FLOOR,1
        .db     SND50,13,-51&$ff,2,PERSONFALL,FLOOR,4
        .db     0,0,0,3,PERSONFALL,0,4
; 5: King leaps. 6: he flies against the wall, and is thrown back. 8: whoever it is goes in smoke. 9: King does, and leaves his Blade.
        .db     0,51,-77&$ff,INTURNS,PERSONFALL+PERSONFALL,FLOOR,0
        .db     0,77,0,2,0,WALL,ANDTURNS+7
        .db     SND71,26,-51&$ff,2,PERSONFALL,FLOOR,4
        .db     SND29,0,0,COMESANDGOES,0,ENDSAFTER+20,GOESAWAY
        .db     SND29,0,0,COMESANDGOES+3,PERSONFALL,ENDSAFTER+31,10
        .db     0,0,0,4,PERSONFALL,0,10
; 11: Misery lifts her hand. 12: the Doctor turns and rises, and stays up there. 14: Misery flies off.
        .db     0,0,0,1,0,ENDSAFTER+34,0
        .db     0,0,-26&$ff,1,0,ENDSAFTER+10,13
        .db     0,0,0,1,0,0,13
        .db     0,0,0,0,-TOROKOFALL&$ff,CEILING,GOESAWAY
; 15: Toroko comes out of nothing, falls, and lies there.
        .db     SND29,0,0,COMESANDGOES,0,ENDSAFTER+20,16
        .db     0,0,0,0,TOROKOFALL,FLOOR,17
        .db     SND23,0,0,3,PERSONFALL,0,17
; 18: Balrog walks, stands over Toroko, and is beaten: then he flies off.
        .db     0,26,0,0,PERSONFALL,0,18
        .db     0,0,0,3,PERSONFALL,0,19
        .db     SND72,0,0,COMESANDGOES+2,PERSONFALL,ENDSAFTER+32,10
; Outside. 21: Quote looks up, is thrown down, and dissolves. 24: Misery comes out of nothing, waits; 25: comes down, stands there. 27: Balrog.
        .db     0,0,0,1,0,0,21
        .db     SND71,0,0,2,0,0,22
        .db     SND29,0,0,COMESANDGOES+2,0,ENDSAFTER+20,GOESAWAY
        .db     SND29,0,0,COMESANDGOES,0,ENDSAFTER+10,0
        .db     0,0,0,0,PERSONFALL,FLOOR,26
        .db     SND23,0,0,1,0,0,26
        .db     0,0,0,3,0,ENDSAFTER+31,0

; Misery who comes begins with 24, and Toroko who is called up with 15.
ActAppears:
        mvi     b,24
        jmp     BeginsWith
ActCalled:
        mvi     b,15
BeginsWith:
        lda     MyAct
        ora     a
        jnz     ActPlays
        mov     a,b
        sta     MyAct
; What somebody does, but Toroko after the flower.
ActPlays:
        lda     MyAct
        adi     OTHERS
PlayRole:
        mov     l,a
        mvi     h,0
        mov     e,l
        mov     d,h
        dad     h
        dad     d
        dad     h
        dad     d
        lxi     d,Roles
        dad     d
        lda     MyTimer
        ora     a
        jnz     GoesOnPlaying
        push    h
        mov     a,m
        ora     a
        jz      BeginsSilently
        cpi     SND26
        push    psw
        pop     psw
        jnz     BeginsSilently
        mvi     a,QUAKES
        sta     Shake
BeginsSilently:
        pop     h
        push    h
        inx     h
        mov     a,m
        inx     h
        cpi     KEEPS
        jz      KeepsSpeed
        push    h
        call    GoAhead
        pop     h
        mov     a,m
        sta     MyYM
KeepsSpeed:
        pop     h
GoesOnPlaying:
        inx     h
        inx     h
        inx     h
        push    h
        mov     a,m
        ani     INTURNS-1
        mov     b,a
        mov     a,m
        rlc
        jnc     IsThere
        lda     FrameCount
        rrc
        jnc     IsThere
        xra     a
        call    ShowThis
        jmp     IsShown
IsThere:
        mov     a,m
        ani     INTURNS
        jz      OnlyOne
        lda     FrameCount
        rrc
        ani     1
OnlyOne:
        add     b
        call    ShowPicture
IsShown:
        pop     h
        inx     h
        mov     c,m
        inx     h
        push    h
        call    FallMe
        pop     h
        mov     c,a
        mov     a,m
        ora     a
        jm      LastsAWhile
        inx     h
        ana     c
        jnz     PlaysNext
        mvi     a,1
        sta     MyTimer
        ret
LastsAWhile:
        ani     $7f
        mov     b,a
        inx     h
        push    h
        call    MyTime
        pop     h
        rc
PlaysNext:
        mov     a,m
        cpi     GOESAWAY
        jz      RemoveMe
        ora     a
        push    h
        cm      TurnRound
        pop     h
        mov     a,m
        ani     $7f
        mov     l,a
        mvi     h,0
        shld    MyAct            ; and MyTimer
        ret

; King, with his sword before him. 20: he gets it. While he lies there it is Toroko's hands that count.
ActKing:
        lda     MyAct
        cpi     4
        jz      ActPlays
        lxi     b,320
        lxi     d,0
        call    TakeInHand
        lda     MyAct
        cpi     20
        jnz     ActPlays
        lxi     h,0
        shld    MyAct
        mvi     a,KIND145
; Something in Me's hand.
GetsInHand:
        lxi     h,HandThrows
        mvi     m,0
        lxi     d,0
        jmp     SendThing
; What he has in his hand is BC further ahead than Me, and DE further down.
TakeInHand:
        lhld    MyY
        dad     d
        shld    HandY
        lda     MyBits
        sta     HandBits
        mov     h,b
        mov     l,c
        >WHICHWAY
        cz      Negate
        xchg
        lhld    MyX
        dad     d
        shld    HandX
        ret
; His sword.
ActSword:
        xra     a
        call    ShowPicture
IsInHand:
        lda     HandBits
        ani     FACESRIGHT
        call    FaceRight
        lhld    HandX
        shld    MyX
        lhld    HandY
        shld    MyY
        ret

; The lightning: more of it above the lowest piece.
ActLightning:
        lda     MyAct
        ora     a
        jnz     Strikes
        lda     MyEvent
        ora     a
        jz      StrikesNow       ; the pieces above
        xra     a
        call    ShowThis
        mvi     b,3
        call    MyTime
        rc
        mvi     a,SND101
        mvi     b,5
PieceAbove:
        push    b
        lxi     d,-512
        call    MoveUpBy
        lxi     d,0
        mvi     a,KIND146
        call    SendThing
        pop     b
        dcr     b
        jnz     PieceAbove
        lxi     d,5*512
        call    MoveUpBy
StrikesNow:
        lxi     h,1
        shld    MyAct
Strikes:
        xra     a
        call    ShowPicture
        mvi     b,4
        call    MyTime
        rc
        jmp     RemoveMe

; Toroko after the flower. Nothing hurts her before she is big, nor when she is beaten.
ActFrenzied:
        call    SeeRival
        call    ShowBoss
        lda     MyAct
        call    PlayRole
        lda     MyKind
        ora     a
        rz                       ; she is dust
        lda     MyAct
        cpi     3
        jc      CannotBeHurt
        jz      TorokoWaits
        cpi     12
        jnc     IsBeatenNow
        cpi     9
        jz      SlowsDown
        cpi     6
        jz      HoldsBlock
        cpi     10
        jz      HoldsBlock
        cpi     7
        jz      ThrowsBlock
        cpi     11
        rnz
ThrowsBlock:
        lxi     b,512
        lxi     d,0
        call    TakeInHand
        mvi     a,1
        sta     HandThrows
        ret
HoldsBlock:
        call    FaceHim
        lxi     b,-320
        lxi     d,-256
        call    TakeInHand
        lda     MyTimer
        ora     a
        mvi     a,KIND141
        jz      GetsInHand
        ret
IsBeatenNow:
        cpi     13
        cz      SlowsDown
CannotBeHurt:
        lxi     h,MyBits
        mov     a,m
        ori     UNHURT
        mov     m,a
        ret
; By a quarter.
SlowsDown:
        lda     MyXM
        mov     b,a
        ral
        mov     a,b
        rar
        mov     c,a
        ral
        mov     a,c
        rar
        add     c
        sta     MyXM
        ret
TorokoWaits:
        lxi     h,MyBits
        mov     a,m
        ani     $ff-UNHURT
        mov     m,a
        call    FaceHim
        lda     MyTimer
        ora     a
        jnz     GoesOnWaiting
        call    Random
        ani     31
        adi     8
        sta     MyCount
        ret
GoesOnWaiting:
        lda     HasBurst
        ora     a
        jnz     LeapsNow
        lxi     h,MyCount
        dcr     m
        rnz
        call    Random
TorokoChooses:
        ani     1
        jnz     LeapsNow
        lxi     h,10
        shld    MyAct            ; and MyTimer
        jmp     HoldsBlock
LeapsNow:
        lxi     h,4
        shld    MyAct
        ret

; Her block. It is in her hands, flies at him, and is broken for a while.
ActBlock:
        lda     MyAct
        dcr     a
        jz      BlockFlies
        jp      BlockIsBroken
        call    IsInHand
        lda     HandThrows
        ora     a
        rz
        sta     MyAct
        mvi     a,SND39
        call    AimAtHim
        mov     a,e
        ora     d
        jnz     KnowsWhere
        mvi     e,-51&$ff        ; he is right there: to the left
KnowsWhere:
        mov     a,e
        add     a
        sta     MyXM
        mov     a,d
        add     a
        sta     MyYM
        ret
BlockFlies:
        call    MoveMe
        ora     a
        rz
        lxi     h,2
        shld    MyAct            ; and MyTimer
        mvi     a,SND12
        .in     game/smoke.inc
BlockIsBroken:
        mvi     b,2
        call    MyTime
        rc
        mvi     a,KIND142
        jmp     BecomeKind

; The flower falls, sits, buds, and hops after him.
FLOWERFALLS .eq 10
FLOWERSITS .eq  19               ; frames
ActFlower:
        lda     MyAct
        ora     a
        jnz     FlowerIsDown
        mvi     a,2
        call    ShowPicture
        mvi     c,FLOWERFALLS
        call    FallMe
        ani     FLOOR
        rz
        lxi     h,1
        shld    MyAct            ; and MyTimer
        mvi     a,1
        jmp     ShowPicture
FlowerIsDown:
        mvi     b,FLOWERSITS
        call    MyTime
        jnc     FlowerHops
        cpi     3
        jc      IsShut
        cpi     FLOWERSITS-5
        cmc
IsShut:
        jmp     FirstOrNext
FlowerHops:
        lxi     h,0
        shld    MyAct
        call    FaceHim
        mvi     a,26
        call    GoAhead
        mvi     a,-26&$ff
        sta     MyYM
        ret
