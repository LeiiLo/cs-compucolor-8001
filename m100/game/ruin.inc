; What moves in the Egg Corridor after the explosion. Each routine moves Me by a frame, as in enemies.inc.

; The saving and the healing spot. One that comes after a fight can be looked at once it has fallen.
ActFalls:
        mvi     c,CRITTERFALL
        call    FallTo
        rz
        lxi     h,MyBits
        mov     a,m
        ori     RUNSONDOWN
        mov     m,a
        ret

; What is left of a Sky Dragon. It rests until he is within 7 tiles of it, trembles for 30 ticks, and breathes five flames in 40 at where he
; was then.
DRAGONSEES .eq  112
DRAGONMOUTH .eq 14*32
ActDragon:
        call    PeekKeys         ; where there is one, there is much to do
        lda     MyAct
        dcr     a
        jz      DragonTrembles
        jp      DragonBreathes
        lda     FrameCount
        rrc
        rrc
        rrc
        ani     1
        call    ShowPicture
        lxi     h,MyTimer
        mov     a,m
        ora     a
        jz      DragonLooks
        dcr     m
        rnz
DragonLooks:
        mvi     b,DRAGONSEES
        call    HeIsAcross
        rnc
        lxi     h,1
        shld    MyAct            ; and MyTimer
        ret
DragonTrembles:
        call    FaceHim
        lda     FrameCount
        ani     1
        call    ShowPicture
        mvi     b,10
        call    MyTime
        rc
        lxi     h,2
        shld    MyAct
        mvi     a,$ff            ; the first in this frame
        sta     MyCount
        lda     SelfX+1          ; it does not move, so there is room for where he is, in half tiles
        sta     MyXM
        lda     SelfY+1
        sta     MyYM
DragonBreathes:
        mvi     a,2
        call    ShowPicture
        mvi     b,19
        call    MyTime
        jc      DragonSpits
        call    Random           ; 100 to 200 ticks
        ani     31
        adi     31
        mov     h,a
        mvi     l,0
        shld    MyAct
        ret
DragonSpits:
        cpi     13
        rnc
        lxi     h,MyCount
        mov     a,m
        adi     102              ; every 8 ticks
        mov     m,a
        rnc
        mvi     a,SND33
        call    StoreMe
        >WHICHWAY
        lxi     d,DRAGONMOUTH
        jnz     MouthIsRight
        lxi     d,-DRAGONMOUTH
MouthIsRight:
        lhld    MyX
        dad     d
        shld    MyX
        lhld    SelfX
        push    h
        lhld    SelfY
        push    h
        mvi     l,$80
        lda     MyXM
        mov     h,a
        shld    SelfX
        lda     MyYM
        mov     h,a
        shld    SelfY
        call    AimAtHim
        pop     h
        shld    SelfY
        pop     h
        shld    SelfX
        call    Thrice
        mvi     b,KIND202
        jmp     SendStored
; E and D = three times what they were.
Thrice:
        mov     a,e
        add     a
        add     e
        mov     e,a
        mov     a,d
        add     a
        add     d
        mov     d,a
        ret
; It has no more life than it can lose, falls, and lies there. All its energy stays, and never a heart.
DragonFalls:
        lda     MyBits
        ani     FACESRIGHT
        sta     MyBits
        lxi     d,0
        mvi     a,KIND1          ; that is worth DRAGONWORTH as long as nobody says otherwise
        call    SendThing
        mvi     a,KIND201
        call    BecomeKind
        mvi     a,HASFALLEN
        sta     MyAct
        ret
DRAGONWORTH .eq 20
HASFALLEN .eq   42               ; the act of a dragon and a big stalactite that lie there: see seam.inc

; Carry if he is less than B pixels beside me, however far up or down.
HeIsAcross:
        mov     c,b
        lhld    MyX
        xchg
        lhld    SelfX
        jmp     IsWithin
; Carry if he is above my middle.
HeIsAbove:
        lhld    MyY
        xchg
        lhld    SelfY
        jmp     Subtract

; A stalactite. When he is under it, it trembles for 30 ticks and falls. A small one breaks then; a big one holds who stands on it or beside
; it, wherever it is, but kills him who is under it, and lies there until it is shot.
SPIKESEES .eq   12
SPIKENEAR .eq   32
SPIKELOW .eq  9*32             ; a big one hangs so far below its tile
ActSpike:
        lda     MyAct
        dcr     a
        jm      SpikeBegins
        jz      SpikeHangs
        dcr     a
        jz      SpikeTrembles
        dcr     a
        jnz     SpikeHolds
        lda     MyYM
        adi     PRESSFALL
        jp      SpikeFalls
        mvi     a,127            ; as fast as we can say
SpikeFalls:
        call    KeepFall
        ani     FLOOR
        jnz     SpikeLands
        call    IsSmallSpike
        jnz     PressKills
        ret
SpikeBegins:
        lxi     h,1
        shld    MyAct
        call    IsSmallSpike
        rz
        lhld    MyY
        lxi     d,SPIKELOW
        dad     d
        shld    MyY
        lda     MyBits
        ori     UNHURT
        sta     MyBits
        ret
SpikeHangs:
        mvi     b,SPIKESEES
        call    HeIsAcross
        jnc     SpikeHolds
        call    HeIsAbove
        jc      SpikeHolds
        lxi     h,2
        shld    MyAct            ; and MyTimer
        mvi     a,SND26          ; the view may be too low to show it
SpikeHolds:
        call    IsSmallSpike
        rz
        mvi     b,SPIKENEAR      ; there is room for three
        call    HeIsAcross
        rnc
        jmp     TakesPlace
SpikeTrembles:
        lxi     h,SpikeHolds
        push    h
        mvi     b,10
        call    MyTime
        jnc     SpikeLoosens
        rar
        rc
        lxi     h,MyX            ; one of our pixels
        mov     a,m
        xri     $40
        mov     m,a
        ret
SpikeLoosens:
        mvi     a,3
        sta     MyAct
        ret
SpikeLands:
        mvi     a,SND12
        call    SmokeHere
        call    SmokeHere
        call    IsSmallSpike
        jz      RemoveMe
        lxi     h,HASFALLEN
        shld    MyAct
        lda     MyBits
        ani     $ff-UNHURT
        sta     MyBits
        ret
IsSmallSpike:
        lda     MyKind
        cpi     KIND204
        ret

; The bomb hovers about its place. Once he is near or it is hit it says 5, 4, 3, 2, 1, and does 30 to him who is still there. That it goes on
; while he runs away is what FOLLOWS is for.
BOMBSEES .eq    80
BOMBROW .eq     2*7              ; there is one
BOMBSWING .eq   13
ActBomb:
        lxi     b,BOMBSWING*256+3
        lda     MyY+1
        cpi     BOMBROW
        jc      BombRises
        mvi     c,-3&$ff
BombRises:
        lda     MyYM
        ora     a
        jnz     BombSways
        mvi     a,BOMBSWING      ; it is never 0 again
BombSways:
        call    Quicken
        sta     MyYM
        lxi     h,MyY
        call    DriftAlong
        lda     MyAct
        ora     a
        jnz     BombCounts
        lda     MyShock
        ora     a
        jnz     BombBegins
        mvi     b,BOMBSEES
        call    HeIsAcross
        rnc
BombBegins:
        lxi     h,FOLLOWS
        shld    MyAct            ; and MyTimer
BombCounts:
        lxi     h,MyTimer
        mov     a,m
        ora     a
        cz      BombSays
        mvi     b,19
        call    MyTime
        rc
        mvi     m,0
        lxi     h,MyCount
        inr     m
        mov     a,m
        cpi     5
        rc
        mvi     b,127
        lxi     d,102*256+102
        call    HeIsNear
        mvi     a,30
        cc      HarmHim
        call    SmokeHere
        call    SmokeHere
        call    SmokeHere
        call    SmokeHere
        call    ShakeHouse
        mvi     a,SND35
        jmp     RemoveMe
BombSays:
        mvi     a,SND43
        call    StoreMe
        lxi     h,MyX+1
        inr     m
        inr     m
        lda     MyCount
        mov     d,a
        mvi     e,26
        mvi     b,KIND207
        jmp     SendStored
; What it says comes out of it to the right, and stays for a moment. MyYM says which it is.
ActCount:
        lda     MyYM
        call    ShowPicture
        mvi     b,13
        call    MyTime
        jnc     RemoveMe
        cpi     4
        rnc
        lda     MyXM
        lxi     h,MyX
        jmp     DriftAlong
