; The Sisters, in the Observation Room, and the flames that they breathe. See tools/oracle/sisters.py. They are five things, one right after the other:
; what nobody sees, in the middle, and keeps the time, and for each of the two a body and then her head.

SISTERSX .eq    160*32           ; the middle that they go about
SISTERSY .eq    128*32
SISTERSHAVE .eq 500              ; of life, both together
WILDBELOW .eq   300              ; then they breathe together
FARAPART .eq    90               ; half of how far they are from the middle, in pixels
COMECLOSE .eq   56
TWINTALL .eq   30
; What the middle does. Scripts begin 1 and 5.
SCOMES  .eq     1
SSPINS  .eq     2
SBACK   .eq     3
SBOTH   .eq     4
SDIES   .eq     5
SSHRINKS .eq    6
SOVER   .eq     8
; For how many frames they go how fast: 1, 2 or 3, or stand still. With $80 it is up to 94 frames more. A 0 ends it.
SpinsFirst .db  31,1,6,2,161,$83,12,2,7,1,0
SpinsOn .db     31,1,6,2,87,$83,12,2,7,1,0
SpinsBack .db   6,1,12,2,106,$83,12,2,7,1,0
SpinsBoth .db   31,0,31,1,6,2,119,3,12,2,7,1,0
SLOWEST .eq     205              ; a tick 1 of 1024 of a turn, here in 65536ths a frame

ActSisters:
        call    PeekKeys         ; all of them and twelve flames take long
        lda     Slot
        sta     SistersSlot
        lxi     h,FlamesNow
        mov     a,m
        mvi     m,0
        inx     h
        mov     m,a              ; FlamesWere
        call    TheirTime
        lda     MyAct
        sta     SistersAct
        ret
TheirTime:
        lda     MyAct
        cpi     SDIES
        jnc     TheyEnd
        cpi     SCOMES
        jnc     TheyFight
        lxi     h,SISTERSHAVE
        shld    SistersLife
        lxi     h,TWINTALL*256+FARAPART
        shld    TwinX            ; and TwinY
        lxi     h,0
        shld    TwinAngle
        ret
TheyFight:
        push    psw
        lhld    SistersLife
        mov     a,h              ; the bar shows half of it
        rar
        mov     a,l
        rar
        sta     MyLife
        mov     a,h
        ora     l
        jz      BothBeaten
        call    ShowBoss
        pop     psw
        cpi     SCOMES
        jnz     TheySpin
        mvi     b,21
        call    MyTime
        rc
        mvi     a,COMECLOSE
        sta     TwinX
        lxi     h,SpinsFirst
TheySpinOn:
        mvi     a,SSPINS
BeginSpin:
        sta     MyAct
        jmp     TakeSpin
BothBeaten:
        pop     psw
        jmp     KillMe
TheySpin:
        cpi     SBACK
        lda     SpinSpeed
        push    psw
        call    SpinBy
        pop     psw
        cz      Negate
        call    TurnBy
        lxi     h,SpinsFor
        dcr     m
        rnz
        lhld    SpinsAt
TakeSpin:
        mov     b,m
        inx     h
        mov     a,b
        ora     a
        jz      SpinEnds
        mov     a,m
        inx     h
        shld    SpinsAt
        push    psw
        ani     3
        sta     SpinSpeed
        pop     psw
        ral
        mov     a,b
        jnc     KnowSpin
        push    b
        call    Random
        pop     b
        ani     63
        add     b
        mov     b,a
        push    b
        call    Random
        pop     b
        ani     31
        add     b
KnowSpin:
        sta     SpinsFor
        ret
SpinEnds:
        lxi     h,SpinsBack
        lda     MyAct
        cpi     SSPINS
        mvi     a,SBACK
        jz      BeginSpin
        lxi     h,SpinsOn
        lda     MyAct
        cpi     SBOTH
        jz      TheySpinOn
        lhld    SistersLife
        lxi     d,-WILDBELOW
        dad     d
        lxi     h,SpinsOn
        jc      TheySpinOn
        lxi     h,SpinsBoth
        mvi     a,SBOTH
        jmp     BeginSpin
; HL = how far that is in a frame.
SpinBy:
        lxi     h,0
        ora     a
        rz
        lxi     h,SLOWEST
SpinFaster:
        dcr     a
        rz
        dad     h
        jmp     SpinFaster
TurnBy:
        xchg
        lhld    TwinAngle
        dad     d
        shld    TwinAngle
        ret

; Beaten. There is smoke all about, then they fall together to the middle, a flash, and nothing is left of them.
TheyEnd:
        jz      TheySmoke
        cpi     SSHRINKS
        jnz     TheyAreGone
        lxi     h,SLOWEST*4
        call    TurnBy
        lda     FrameCount
        ani     1
        inr     a
        mov     b,a
        lxi     h,TwinX
        mov     a,m
        sub     b
        mov     m,a
        inx     h
        mov     a,m
        sub     b
        mov     m,a
        jz      TheyMeet
        rnc
        mvi     m,0
TheyMeet:
        mvi     a,SND35
        jmp     NextOfThem
TheySmoke:
        call    SmokeAbout
        call    SmokeAbout
        mvi     b,31
        call    MyTime
        rc
NextOfThem:
        lxi     h,MyAct
        inr     m
        inx     h
        mvi     m,0
        ret
TheyAreGone:
        mvi     b,16
        call    MyTime
        rc
        mvi     a,SOVER
        sta     MyAct
        call    RemoveMe
; The spikes of the room go with them.
        lxi     h,Things
        mvi     b,MOSTTHINGS
IsSpike:
        push    b
        push    h
        mov     a,m
        cpi     KIND211
        jnz     NoSpike
        inx     h
        inx     h
        inx     h
        mov     a,m
        rrc
        mov     b,a
        inx     h
        inx     h
        mov     a,m
        rrc
        mov     c,a
        mvi     a,TILEEMPTY
        call    SetTile
        pop     h
        push    h
        lxi     b,THINGSIZE
        call    ClearBytes
NoSpike:
        pop     h
        lxi     d,THINGSIZE
        dad     d
        pop     b
        dcr     b
        jnz     IsSpike
        ret
SmokeAbout:
        call    StoreMe
        call    Random
        lxi     d,SISTERSX-4096
        call    PlaceAbout
        shld    MyX
        call    Random
        ani     $7f
        lxi     d,SISTERSY-2048
        call    PlaceAbout
        shld    MyY
SmokeThere:
        lxi     d,0
        mvi     b,KIND4
        jmp     SendStored
; HL = A pixels from DE.
PlaceAbout:
        mov     l,a
        mvi     h,0
        dad     h
        dad     h
        dad     h
        dad     h
        dad     h
        dad     d
        ret

; A body goes after its place on the way about the middle, an eighth of what is left a tick.
ActSister:
        lda     SistersAct
        cpi     SOVER
        jz      RemoveMe
        lxi     h,SistersSlot
        lda     Slot
        sub     m
        ani     $20              ; the second is on the other side
        add     a
        add     a
        mov     c,a
        lda     TwinAngle+1
        add     c
        push    psw
        lxi     h,TwinY
        call    AwayBy
        lxi     d,SISTERSY
        dad     d
        xchg
        lxi     h,MyY
        call    GlideTo
        pop     psw
        adi     64
        lxi     h,TwinX
        call    AwayBy
        lxi     d,SISTERSX
        dad     d
        xchg
        lxi     h,MyX
        call    GlideTo
        lda     SistersAct
        cpi     SDIES
        lxi     h,SISTERSX
        jnc     FaceThere
        lhld    SelfX
FaceThere:
        xchg
        lhld    MyX              ; it can be left of the room
        mov     a,l
        sub     e
        mov     a,h
        sbb     d
        ral
        mvi     a,0
        ral
        call    FaceRight
        lxi     h,MyTimer        ; her wings
        inr     m
        mov     a,m
        cpi     3
        jc      ShowPicture
        xra     a
        mov     m,a
        jmp     ShowPicture
; HL = the sine of the angle A times the half radius at HL. It is taken from between the two of the table that are next to it.
AwayBy:
        push    h
        mov     c,a
        lxi     d,0
        call    TwoSines
        call    TwoSines
        xchg                     ; four times 128 at most: an eighth of that
        dad     h
        dad     h
        dad     h
        dad     h
        dad     h
        mov     c,h
        pop     h
        mov     a,m
        jmp     Times
TwoSines:
        call    OneSine
OneSine:
        mov     a,c
        ani     $fc
        call    SineOf
        dad     d
        xchg
        inr     c
        ret
; The place at HL goes towards DE. Before the fight it is there at once.
GlideTo:
        lda     SistersAct
        cpi     SSPINS
        jc      IsThere
        push    h
        mov     a,e
        sub     m
        mov     e,a
        inx     h
        mov     a,d
        sbb     m
        mov     d,a
        xchg
        dad     h
        dad     h
        dad     h
        mov     c,h              ; a 32nd of the way, and 11 of those in a frame
        mvi     a,11
        call    Times
        xchg
        pop     h
        mov     a,m
        add     e
        mov     m,a
        inx     h
        mov     a,m
        adc     d
        mov     m,a
        ret
IsThere:
        mov     m,e
        inx     h
        mov     m,d
        ret

; A head is where the body before it is. While it is shut shots do nothing to it. What it loses both lose.
HEADHAS .eq     250
HSHUT   .eq     1
HOPEN   .eq     2
HBREATHES .eq   3
HREELS  .eq     4
HGAPES  .eq     5
HDEAD   .eq     6
MOSTFLAMES .eq  12
ActHead:
        lda     SistersAct
        cpi     SOVER
        jz      RemoveMe
        lhld    Slot
        lxi     d,THINGX-THINGSIZE
        dad     d
        mov     e,m
        inx     h
        mov     d,m
        inx     h
        mov     c,m
        inx     h
        mov     b,m
        dcr     b                ; 8 pixels up
        inx     h
        mov     a,m
        ani     FACESRIGHT
        lxi     h,-4*32
        jz      HeadToLeft
        lxi     h,4*32
HeadToLeft:
        dad     d
        shld    MyX
        mov     h,b
        mov     l,c
        shld    MyY
        call    FaceRight
        lxi     h,MyLife
        mvi     a,HEADHAS
        sub     m
        mvi     m,HEADHAS
        mov     e,a
        mvi     d,0
        lhld    SistersLife
        call    Subtract
        jnc     SomeIsLeft
        lxi     h,0
SomeIsLeft:
        shld    SistersLife
        lda     SistersAct
        cpi     SSPINS
        jc      HeadIsShut
        cpi     SBOTH
        jc      ByItself
        jz      Together
        mvi     a,HDEAD
        sta     MyAct
        call    HeadIsShut
        mvi     a,2
        jmp     ShowPicture
Together:
        lda     MyAct
        cpi     HGAPES
        jz      HeadGapes
        lxi     h,HGAPES
        shld    MyAct            ; and MyTimer
        mvi     a,10
        sta     MyCount
HeadGapes:
        call    Opens
        lxi     h,MyCount
        dcr     m
        rnz
        mvi     m,10             ; a flame in 32 ticks
        jmp     Breathe
ByItself:
        lda     MyAct
        dcr     a
        jz      StaysShut
        dcr     a
        jz      StaysOpen
        dcr     a
        jz      ItBreathes
        dcr     a
        jz      ItReels
; Shut for 100 to 200 ticks.
ShutHead:
        lxi     h,HSHUT
        shld    MyAct
        call    Random
        ani     31
        adi     31
        sta     MyCount
HeadIsShut:
        lda     MyBits
        ori     UNHURT
        sta     MyBits
        xra     a
        jmp     ShowPicture
StaysShut:
        call    HeadIsShut
        lxi     h,MyCount
        dcr     m
        rnz
        mvi     m,3              ; so many frames of a hit are too many
        lxi     h,HOPEN
        shld    MyAct
        ret
; Open for 150.
StaysOpen:
        call    Opens
        lda     MyShock
        ora     a
        jz      NotHurtNow
        lxi     h,MyCount
        dcr     m
        jz      ReelNow
NotHurtNow:
        lda     MyTimer
        cpi     47
        rc
        lxi     h,HBREATHES
        shld    MyAct
        mvi     a,162
        sta     MyCount
        ret
ReelNow:
        lxi     h,HREELS
        shld    MyAct
        mvi     a,SND51
        call    StoreMe
        jmp     SmokeThere
ItReels:
        mvi     a,2
        call    ShowPicture
        mvi     b,31
        call    MyTime
        rc
        jmp     ShutHead
; Seven flames in 50 ticks.
ItBreathes:
        mvi     b,17             ; 16 frames
        call    MyTime
        jnc     ShutHead
        lxi     h,MyCount
        mov     a,m
        adi     102
        mov     m,a
        rnc
; One flies at him, a little beside.
Breathe:
        lxi     h,FlamesWere
        mov     a,m
        cpi     MOSTFLAMES
        rnc
        inr     m
        mvi     a,SND33
        call    AimAtHim
        push    d
        call    StoreMe
        pop     d
        lda     MyBits           ; out of her mouth
        ani     FACESRIGHT
        mvi     a,-1&$ff
        jz      FlameLeaves
        mvi     a,1
FlameLeaves:
        lxi     h,MyX+1
        add     m
        mov     m,a
        mvi     b,KIND202
        jmp     SendStored
; Its mouth opens in 6 ticks. Then it can be hurt.
Opens:
        lxi     h,MyTimer
        inr     m
        jnz     StillOpens
        dcr     m
StillOpens:
        mov     a,m
        cpi     2
        jc      HeadIsShut
        lda     MyBits
        ani     $ff-UNHURT
        sta     MyBits
        mvi     a,1
        jmp     ShowPicture

; Straight on, up to a wall, or for 300 ticks.
ActFlame:
        lxi     h,FlamesNow
        inr     m
        xra     a
        call    ShowPicture
        call    MoveMe
        ora     a
        jnz     FlameEnds
        mvi     b,94
        call    MyTime
        rc
FlameEnds:
        lxi     h,0
        shld    MyXM
        mvi     a,KIND4
        jmp     BecomeKind
