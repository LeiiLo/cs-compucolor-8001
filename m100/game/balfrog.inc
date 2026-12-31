
; The frog that Balrog becomes over the Gum Base. It is three things, one right after the other: this one is its
; body with the lower half of the picture, which knows what it does. Its mouth and its head follow it.
; 1 to 4 are what the script tells it: come, stand there, fight, be Balrog again. Times are frames.
FROGSTANDS .eq  16
CROUCHFOR .eq   3                ; and twice as long before the great leap
STEADIES .eq    2
FROGWEIGHT .eq  10
HOPACROSS .eq   26
HOPRISES .eq    -55&$ff
GREATLEAP .eq   $80
BALLSTEP .eq   48               ; 256 of these are the time between two balls
CANLOSE .eq     45               ; half as much as in the original, as all of its life: then it shuts its mouth
SHUTFOR .eq     3
DIESFOR .eq     31
CHANGESFOR .eq  47
ISGREAT .eq     $30              ; of MyCount: the third time. Its lower half counts the balls
; What it does by itself.
SITTING .eq     6
AIRBORNE .eq     7
TURNING .eq     8
SPITTING .eq    9
SHUTTING .eq    10
DYING   .eq     11
GAPING  .eq     12
; How it looks, in MyLife, which it does not need. The two others go by that.
CROUCHED .eq    1
GAPES   .eq     2
STRETCHED .eq   3
ISGONE  .eq     4
ActBalfrog:
        lda     MyAct
        ora     a
        jz      IsNotThere
        call    SeeRival
        add     a
        mov     e,a
        mvi     d,0
        lxi     h,FrogActs-2
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        xchg
        pchl
FrogActs:
        .dw     ItComes,ItBursts,SitsDown,ItDies,Flickers,Readies
        .dw     FrogInAir,TurnsToHim,Spits,Shuts,IsDying,ItGapes

ItComes:
        lxi     h,PackedColumns
        lxi     d,FrogColumns
        call    Unpack
        lxi     b,-$900          ; out of the rock
        call    LowerBy
        mvi     a,5
        sta     MyAct
Flickers:
        lda     FrameCount
        ani     1
        add     a
        adi     GAPES            ; or ISGONE
        jmp     SetPose
ItBursts:
        mvi     a,GAPING
        sta     MyAct
        call    InSmoke
ItGapes:
        mvi     a,GAPES
SetPose:
        sta     MyLife
        cpi     ISGONE
        jz      IsNotThere
        ora     a
        jz      ShowPicture
        dcr     a                ; crouched it is only its head that is lower
        jmp     ShowPicture
IsNotThere:
        xra     a
        sta     MyPicture
        ret

Readies:
        mvi     c,CROUCHFOR
        lda     MyCount
        cpi     ISGREAT
        jc      KnowCrouch
        mvi     c,2*CROUCHFOR
KnowCrouch:
        call    MyTime
        sui     FROGSTANDS
        jc      SitsStill
        sub     c
        jc      SitsLow
        cpi     STEADIES
        jc      SitsStill
        lxi     h,AIRBORNE
        shld    MyAct            ; and MyTimer
        mov     a,c
        cpi     CROUCHFOR
        lxi     b,HOPRISES*256+HOPACROSS
        jz      KnowLeap
        lxi     b,GREATLEAP*256
KnowLeap:
        mov     a,b
        sta     MyYM
        mov     a,c
        call    GoAhead
        mvi     a,SND30
FrogInAir:
        mvi     a,STRETCHED
        call    SetPose
        mvi     c,FROGWEIGHT
        call    FallWide
        ani     FLOOR
        lda     Hits
        jz      BackFromWall
; It lands, and shakes a small one loose. After the great leap there are six, and two large ones first.
        call    HitsGround
        lxi     h,MyCount
        mov     a,m
        cpi     ISGREAT
        mvi     b,1
        jc      ShakesLoose
        mvi     m,0
        mvi     b,8
ShakesLoose:
        push    b
        mvi     a,6
        cmp     b
        mvi     a,KIND110
        jnc     ThatOne
        mvi     a,KIND104
ThatOne:
        call    FromAbove
        pop     b
        dcr     b
        jnz     ShakesLoose
        lda     MyBits
        push    psw
        call    FaceHim
        pop     b
        lda     MyBits
        cmp     b
        lxi     h,TURNING
        jnz     BeginsThat
SitsDown:
        lxi     h,SITTING
BeginsThat:
        shld    MyAct            ; and MyTimer
        ret

; He is behind it: it slides on a little, and opens its mouth.
TurnsToHim:
        lda     MyXM
        mov     b,a
        ral
        mov     a,b
        rar
        sta     MyXM
        call    MovesMeAcross
        call    MyTime
        cpi     FROGSTANDS
        jc      SitsStill
        jz      SitsLow
        lxi     h,SPITTING
        shld    MyAct
        call    MouthsLife
        sui     CANLOSE
        jnc     KnowLimit
        xra     a
KnowLimit:
        sta     MyYM             ; it does not move now
        jmp     ItGapes
SitsLow:
        mvi     a,CROUCHED
        jmp     SetPose
SitsStill:
        xra     a
        jmp     SetPose

Spits:
        lxi     h,MyTimer
        mov     a,m
        adi     BALLSTEP
        mov     m,a
        rnc
        call    MouthsLife
        lxi     h,MyYM
        cmp     m
        lxi     h,MyCount
        jc      HadEnough
        inr     m
        mov     a,m
        ani     15
        jnz     SpitsBall
        lxi     h,SHUTTING       ; that is the last one
        shld    MyAct
SpitsBall:
        call    StoreMe
        mvi     a,4              ; 32 pixels ahead, and 8 up
        call    PutAhead
        lxi     h,MyY+1
        dcr     m
        mvi     b,KIND108
        jmp     ShootStored
HadEnough:
        mov     a,m
        ori     15               ; as if that had been all of them
        inr     a
        mov     m,a
        lxi     h,SHUTTING
        jmp     BeginsThat
Shuts:
        mvi     b,SHUTFOR
        call    MyTime
        jc      SitsLow
        jmp     SitsDown

ItDies:
        mvi     a,128            ; ItTrembles counts on it
        sta     MyX
        lxi     h,DYING
        shld    MyAct            ; and MyTimer
        call    InSmoke
IsDying:
        call    MyTime
        cpi     DIESFOR+CHANGESFOR
        jz      IsHimAgain
        cpi     DIESFOR
        lda     FrameCount
        jnc     ChangesBack
        rrc
        cc      SmokeHere
        call    ItGapes
        jmp     ItTrembles
ChangesBack:
        rrc
        jc      ItGapes
        mvi     a,ISGONE
        call    SetPose
        lda     KINDSIZE*KIND12+KindTable+KINDPICTURE
        sta     MyPicture
        ret
IsHimAgain:
        lxi     b,4*32           ; he is not as tall
        call    LowerBy
        mvi     a,KIND12
        call    BecomeKind
        mvi     a,10             ; to fly off
        sta     MyAct
        ret

; A thing of kind A falls from anywhere in the rock above.
FromAbove:
        push    psw
        call    StoreMe
        call    Random
        ani     31
        adi     5                ; half tiles
        sta     MyX+1
        call    Random
        ani     7
        sta     MyY+1
        pop     b
        lxi     d,TOPFALL*256
        jmp     SendStored

; A = the life of the mouth, which comes after its body.
MouthsLife:
        lhld    Slot
        lxi     d,THINGSIZE+THINGSHOCK+2
        dad     d
        mov     a,m
        ret
; Me goes A half tiles ahead.
PutAhead:
        call    GoAhead
        lxi     h,MyX+1
        add     m
        mov     m,a
        ret

; The mouth can be hurt while it is open. It is not seen, but it is what the panel shows the life of.
ActMouth:
        lxi     d,-THINGSIZE
        call    FollowFrog
        cpi     ISGONE
        rz
        mov     e,a
        cpi     GAPES
        mvi     a,BUSY+SHOOTABLE+4
        jz      MouthIsOpen
        mvi     a,BUSY+ARMOUR+4
MouthIsOpen:
        sta     KindTable+MOUTHFLAGS
        lxi     h,MouthIsAt
        mvi     d,0
        dad     d
        mov     l,m
        call    ToUnits
        xchg
        lhld    MyY
        call    Subtract
        shld    MyY
        mvi     a,3
        call    PutAhead
        lda     MyLife
        ora     a
        rar
        mov     b,a
        lda     MyLife
        add     b                ; as many stars as Balrog can have
        jmp     ShowLife
MouthIsAt:
        .db     24,20,16,43      ; pixels above the middle of the body
MOUTHFLAGS .eq  KINDSIZE*KIND1001+KINDFLAGS

ActHead:
        lxi     d,-2*THINGSIZE
        call    FollowFrog
        cpi     ISGONE
        jz      IsNotThere
        lxi     b,-32*32
        cpi     CROUCHED
        jnz     HeadIsHigh
        lxi     b,-28*32
HeadIsHigh:
        call    LowerBy          ; keeps A
        cpi     GAPES
        mvi     a,1
        jz      ShowPicture
        dcr     a
        jmp     ShowPicture

; Put Me where the body is, DE after my slot, facing as it does. A = how that looks. Without it I am gone, too.
FollowFrog:
        lhld    Slot
        dad     d
        mov     a,m
        cpi     KIND1000
        jnz     WithoutIt
        inx     h
        inx     h
        lxi     d,MyX
        mvi     b,4
        call    CopyBytes
        mov     a,m
        ani     FACESRIGHT
        push    h
        call    FaceRight
        pop     h
        lxi     d,THINGSHOCK+2-THINGBITS
        dad     d
        mov     a,m
        ret
WithoutIt:
        pop     h
        jmp     RemoveMe

        .in     game/misery.inc
