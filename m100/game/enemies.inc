; How enemies and what they leave move, and what they do to him. Each routine moves Me
; by a frame. MyXM and MyYM are speeds, in eighths of an original pixel a frame.
; The original's numbers are for 3.2 ticks to a frame.

WALL    .eq     WALLLEFT
TOPFALL .eq     77

; Fall faster by C, and move.
FallMe:
        lda     MyYM
        add     c
        jm      KeepFall
        cpi     TOPFALL
        jc      KeepFall
        mvi     a,TOPFALL
KeepFall:
        sta     MyYM

; Move Me by MyXM and MyYM, and stop at walls, floors and ceilings. For a wall the point
; UNDERFOOT above the lowest of each side counts, for the others the middle. A = what was
; touched: WALL, FLOOR, CEILING.
UNDERFOOT .eq   3*32
MoveMe:
        .do     CHAPTER>2
        call    MovesMeAcross
        jmp     MoveDown
MovesMeAcross:
        .fi
        xra     a
        sta     Hits
        lda     MyXM
        ora     a
        .do     CHAPTER<3
        jz      MoveDown
        .el
        rz
        .fi
        call    ToPlace
        xchg
        lhld    MyX
        dad     d
        shld    MyX
        lxi     b,KINDBOX
        call    MyEdge
        lda     MyXM
        ora     a
        cm      Negate
        push    h
        xchg
        lhld    MyX
        dad     d
        push    h
        lxi     b,KINDBOX+2
        call    MyEdge
        xchg
        lhld    MyY
        dad     d
        lxi     d,-UNDERFOOT
        dad     d
        xchg
        pop     h
        call    IsInside
        pop     d
        .do     CHAPTER<3
        jnc     MoveDown
        .el
        rnc
        .fi
        lda     Kind
        cpi     $50              ; a slope stops nobody sideways
        .do     CHAPTER<3
        jnc     MoveDown
        .el
        rnc
        .fi
        mov     a,b
        add     a
        mov     h,a
        mvi     l,0              ; the middle of that tile
        inr     h                ; its right edge, if he goes left
        mov     a,d
        ora     a
        jm      BesideWall
        dcr     h
        dcr     h
BesideWall:
        call    Subtract
        shld    MyX
        mvi     a,WALL
        sta     Hits
        .do     CHAPTER>2
        ret
        .fi
MoveDown:
        lda     MyYM
        call    ToPlace
        xchg
        lhld    MyY
        dad     d
        shld    MyY
        lxi     b,KINDBOX+1
        lda     MyYM
        ral
        jc      GoesUp
        inx     b
GoesUp:
        call    MyEdge
        lda     MyYM
        ora     a
        cm      Negate
        push    h
        xchg
        lhld    MyY
        dad     d
        xchg
        .do     FLIERS
        call    FootX
        .el
        lhld    MyX
        .fi
        call    IsInside
        lda     Hits
        jnc     NotStopped
        lda     Kind
        cpi     $50
        jnc     OnSlope
        lda     MyYM             ; a block: 0 for its top, 255 for its bottom
        ral
        sbb     a
        jc      OnSurface
        push    b                ; a slope may begin on its top
        mov     a,c
        add     a
        mov     d,a
        dcr     d
        dcr     d
        mvi     e,255
        .do     FLIERS
        call    FootX
        .el
        lhld    MyX
        .fi
        call    IsInside
        lda     Kind
        jnc     OnBlock
        cpi     $50
        jc      OnBlock
        pop     h
OnSlope:
        lda     Surface
        jmp     OnSurface
OnBlock:
        pop     b
        xra     a
OnSurface:
        pop     d
        mov     l,a
        mvi     h,0
        dad     h
        mov     a,c
        add     a
        dcr     a                ; the top of that tile
        add     h
        mov     h,a
        call    Subtract
        shld    MyY
        lxi     h,MyYM
        mov     a,m
        mvi     m,0
        ora     a
        lda     Hits
        jm      HitHead
        ori     FLOOR
        ret
NotStopped:
        pop     d
        ret
HitHead:
        ori     CEILING
        ret

; HL = 4 times the signed A: a speed as units of a place.
ToPlace:
        mov     l,a
        ral
        sbb     a
        mov     h,a
        dad     h
        dad     h
        ret
; HL = the pixels at offset BC of my kind's record, as units of a place.
MyEdge:
        lhld    MyRecord
        dad     b
        mov     l,m
        jmp     ToUnits
Subtract:
        mov     a,l
        sub     e
        mov     l,a
        mov     a,h
        sbb     d
        mov     h,a
        ret

; Carry if the place HL across, DE down is inside something solid. B and C = its tile,
; Kind = what that is, and for a slope Surface = how far down the tile it begins there, of 256.
IsInside:
        inr     h                ; from now on 0 is the edge of the first tile
        inr     d
        mov     a,h
        ora     a
        rar
        mov     b,a
        mov     a,d
        ora     a
        rar
        mov     c,a
        push    d
        push    h
        call    AttrAt
        pop     h
        pop     d
        ani     $df
        sta     Kind
        cpi     $50
        jnc     InSlope
        .do     DEPTHS
        cpi     BOMBTILE
        stc
        rz
        .fi
        cpi     SOLID
        cmc
        ret
InSlope:
        push    b
        mov     c,a
        mov     a,d
        rar
        mov     a,e
        rar
        mov     b,a              ; how far down the tile, of 256
        mov     a,h
        rar
        mov     a,l
        rar
        ora     a
        rar
        mov     e,a              ; half of how far across
        mov     a,c
        ani     4
        mov     d,a
        mov     a,c
        jnz     SlopeIsFloor
        xri     2                ; $50 to $53 have the surfaces of $56, $57, $54, $55
SlopeIsFloor:
        rar
        mov     c,a
        mov     a,e
        jnc     DeepHalf
        xri     $80
DeepHalf:
        mov     e,a
        mov     a,c
        rar
        mov     a,e
        jnc     FallsRight
        cma
FallsRight:
        sta     Surface
        mov     e,a
        mov     a,d
        ora     a
        mov     a,e
        jnz     UnderSurface
        mov     a,b              ; a ceiling
        mov     b,e
UnderSurface:
        cmp     b
        pop     b
        ret

; Carry if he is less than B pixels to either side of Me, D above and E below.
HeIsNear:
        push    d
        mov     c,b
        lhld    MyX
        xchg
        lhld    SelfX
        call    IsWithin
        pop     b
        rnc
        lhld    MyY
        xchg
        lhld    SelfY
        jmp     IsWithin

; Show picture A of my kind. For a while after a hit it is in turns not there, or a pixel
; aside if it is a big one, see DrawBig.
ShowPicture:
        lhld    MyRecord
        inx     h
        inx     h
        add     m
        cpi     BIGPICTURE
        jnc     ShowThis
        mov     b,a
        lda     MyShock
        rar
        mov     a,b
        jnc     ShowThis
        .do     CORE
ActCoreWall:
        .fi
        xra     a
ShowThis:
        sta     MyPicture
        ret

; A = any number. It goes through 65,535 others before it begins again (a 16-bit xorshift).
Random:
        lhld    Seed
        mov     a,h
        ora     l
        jnz     HaveSeed
        inr     l
HaveSeed:
        mov     a,h
        rar
        mov     a,l
        rar
        xra     h
        mov     h,a
        mov     a,l
        rar
        mov     a,h
        rar
        xra     l
        mov     l,a
        xra     h
        mov     h,a
        shld    Seed
        ret

; It looks at him, and jumps when he is close.
        .do     CHAPTER<6+RIVER+OUTER
        .do     CHAPTER=1+VILLAGE
CRITTERWAITS .eq 31
CRITTERNEAR .eq 64
        .el
        .do     CHAPTER=2+RUIN
CRITTERWAITS .eq 3
        .el
CRITTERWAITS .eq 2               ; turns
        .fi
        .do     CHAPTER=2+RUIN
CRITTERNEAR .eq 48
        .el
CRITTERNEAR .eq 96
        .fi
        .fi
        .do     CHAPTER<3+OUTER
CROUCHTIME .eq  3
        .el
CROUCHTIME .eq  2
        .fi
        .fi
        .do     CAVERN
CRITTERFALL .eq 14               ; 13.6
CRITTERJUMP .eq 84               ; 77, but in our bigger steps it would not get as high with that
        .el
CRITTERFALL .eq 10
        .fi
        .do     CHAPTER<6+RIVER+OUTER-PIGNONS-THRONE
ActCritter:
        lda     MyAct
        .do     CHAPTER>2+OUTER
        cpi     COMESDOWN        ; more of that in grass.inc
        jz      ComesOver
        cpi     FLIES3
        jz      Flies
        .fi
        dcr     a
        jz      Crouches
        dcr     a
        .do     CHAPTER<3+OUTER
        jz      Leaps
        .el
        jz      LeapsUp
        .fi
        .do     CHAPTER>1+VILLAGE
        .do     CHAPTER=2+RUIN
        xra     a
        .el
        mvi     a,GLIDES         ; every second frame will do for one that sits
        .fi
        sta     MyAct            ; not SITS
        .fi
        call    FaceHim
        lxi     h,MyTimer
        mov     a,m
        cpi     CRITTERWAITS
        jnc     HasWaited
        inr     m
HasWaited:
        .do     CHAPTER<3+OUTER
        mvi     b,112
        lxi     d,80*256+80
        .el
        mvi     b,127
        lxi     d,128*256+48
        .fi
        call    HeIsNear
        mvi     a,0
        ral
        call    ShowPicture      ; its eyes open
        lda     MyShock
        ora     a
        jnz     GetsReady
        lda     MyTimer
        cpi     CRITTERWAITS
        jc      Stays
        mvi     b,CRITTERNEAR
        .do     CHAPTER<3+OUTER
        .do     CAVERN
        lxi     d,80*256+96
        .el
        lxi     d,80*256+48
        .fi
        .el
        lxi     d,CRITTERNEAR*256+48
        .fi
        call    HeIsNear
        jnc     Stays
GetsReady:
        lxi     h,1
        shld    MyAct            ; and MyTimer
        jmp     Stays
Crouches:
        call    ShowPicture
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     CROUCHTIME
        jc      Stays
        mvi     a,2
        sta     MyAct
        .do     CHAPTER<3+OUTER
        .do     CAVERN
        mvi     a,-CRITTERJUMP&$ff
        .el
        mvi     a,-TOPFALL&$ff
        .fi
        .el
        call    OfKind
        .db     JUMPS
        .fi
        sta     MyYM
        .do     CAVERN           ; see Leaps
        .el
        mvi     a,13
        call    GoAhead
        .fi
        mvi     a,SND30
        .do     CHAPTER>2+OUTER
        jmp     LeapsUp
        .el
Leaps:
        mvi     a,2
        call    ShowPicture
        .do     CAVERN           ; a wall does not stop it for good
        mvi     a,26
        call    GoAhead
        .fi
        mvi     c,CRITTERFALL
        >FALLSTO
        rz
        mvi     a,SND23
        .do     CAVERN
        lxi     h,0
        .el
        lxi     h,CRITTERWAITS-3*256
        .fi
        shld    MyAct
        xra     a
        sta     MyXM
        jmp     ShowPicture
        .fi
; The floor under it can be shot away, but it need not look for it in every frame.
Stays:
        lda     MyYM
        ora     a
        mvi     c,CRITTERFALL
        jnz     FallMe
        lda     FrameCount
        .do     CHAPTER<3+OUTER-CAVERN
        ani     3
        .el
        ani     2
        .fi
        rnz
        .do     CHAPTER=1+VILLAGE
        jmp     FallMe
        .el
        >FALLSTO
        rz
        lhld    MyAct            ; and MyTimer
        .do     CHAPTER=2+RUIN
        lxi     d,-CRITTERWAITS*256
        .el
        lxi     d,-CRITTERWAITS*256-GLIDES
        .fi
        dad     d
        mov     a,h
        ora     l
        rnz
        lhld    MyRecord
        inx     h
        inx     h
        lda     MyPicture
        cmp     m
        rnz                      ; it looks at him
        mvi     a,SITS
        sta     MyAct
        ret
        .fi
        .fi

        .do     CHAPTER=1+VILLAGE
; It swings up and down about the place where it began.
SWING   .eq     38
ActBat:
        call    TakesTurns
        lda     MyAct
        dcr     a
        jz      BatWaits
        jp      Swings
        call    Random
        ani     15
        mov     h,a
        mvi     l,1
        shld    MyAct            ; and MyTimer
        lda     MyY+1
        sta     MyCount
        ret
BatWaits:
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     16
        rc
        mvi     a,2
        sta     MyAct
        mvi     a,SWING
        sta     MyYM
        jmp     MoveMe
Swings:
        call    FaceHim
        lda     FrameCount       ; 2.5 a frame
        ani     1
        adi     2
        mov     c,a
        mvi     b,SWING

        .fi
        .do     CHAPTER=1+VILLAGE+CAVERN+THRONE-DEPTHS-BALLOS-ORB
; Go faster by C towards the height where it began, but no faster than B.
SwingBack:
        lxi     h,MyCount
        lda     MyY+1
        sub     m
        lda     MyYM
        jm      SwingsDown
        sub     c
        sub     c
SwingsDown:
        add     c
        mov     c,a
        sub     b
        jm      NotTooFast
        mov     c,b
NotTooFast:
        mov     a,c
        add     b
        jp      NotTooSlow
        xra     a
NotTooSlow:
        sub     b
        sta     MyYM
        .do     CAVERN
        jmp     Drift
        .el
        jmp     MoveMe
        .fi

        .fi
        .do     CHAPTER=1+VILLAGE
; The fish does the same, a little.
FISHSWING .eq   13
ActFish:
        call    TakesTurns
        lxi     h,MyAct
        mov     a,m
        ora     a
        jnz     Bobs
        inr     m
        lda     MyY+1
        sta     MyCount
        mvi     a,5
        sta     MyYM
Bobs:
        lxi     b,FISHSWING*256+1
        jmp     SwingBack

; Mushrooms stand, turn and walk as they like, and hop when they are hit.
MUSHROOMSPEED .eq 13
WALKLASTS .eq    16
WALKS   .eq     5                ; of 256: how often one begins to walk, and to turn
TURNS   .eq     6
ATREST  .eq     $80              ; its act on the ground: see Resting in thing.inc
HOP     .eq     29
ActMushroom:
        lda     MyAct
        cpi     2
        jz      Hops
        lda     MyShock
        ora     a
        jnz     BeginsHop
        lda     MyAct
        ora     a
        jm      Rests
        dcr     a
        jz      MushroomWalks
        xra     a                ; it stands, and falls until it can rest
        sta     MyXM
        call    ShowPicture
        mvi     c,CRITTERFALL
        >FALLSTO
        rz
        mvi     a,ATREST
        sta     MyAct
        ret
Rests:
        lda     Dice
        cpi     WALKS
        jc      BeginsWalk
        cpi     WALKS+TURNS
        rnc
        jmp     TurnRound
BeginsWalk:
        lxi     h,1
        shld    MyAct            ; and MyTimer
MushroomWalks:
        call    TakesTurns
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     WALKLASTS
        mvi     a,MUSHROOMSPEED
        jc      WalkAlong
        call    WalkAlong
        xra     a
        sta     MyAct
        ret
BeginsHop:
        mvi     a,2
        sta     MyAct
        mvi     a,-HOP&$ff
        sta     MyYM
        lda     MyKind
        cpi     KIND81
        jnz     Hops
        lda     MyBits           ; the big one hops at him, but looks where it did
        push    psw
        call    FaceHim
        mvi     a,MUSHROOMSPEED
        call    GoAhead
        pop     psw
        sta     MyBits
Hops:
        mvi     a,1
        call    ShowPicture
        mvi     c,CRITTERFALL
        >FALLSTO
        rz
        xra     a
        sta     MyAct
        ret
        .fi

        .do     WALKERS
; Go A forward, and turn round at a wall.
        .do     RUIN+PIGNONS+UNDEAD+DEPTHS+BALLOS+ORB ; nobody needs that there
        .el
WalkAlong:
        call    GoAhead
        mvi     c,CRITTERFALL
        call    FallMe
        ani     WALL
        rz
TurnRound:
        lda     MyBits
        xri     FACESRIGHT
        sta     MyBits
        ret
        .fi
        .fi
; MyXM = A, the way it faces.
GoAhead:
        mov     b,a
        >WHICHWAY
        mov     a,b
        jnz     AheadIsRight
        cma
        inr     a
AheadIsRight:
        sta     MyXM
        ret

        .do     CHAPTER=1+VILLAGE
; The gravekeeper waits, comes, lifts his knife and strikes. MyCount is what life he has
; while nothing can hurt him.
LIFTTIME .eq    13
STRIKETIME .eq  20
KNIFEHARM .eq   10
ActKeeper:
        lda     MyAct
        cpi     3
        jz      Lifts
        ora     a
        jnz     KeeperIsUnhurt
        inr     a
        sta     MyAct
        lda     MyLife
        sta     MyCount
KeeperIsUnhurt:
        .do     VILLAGE
        lxi     h,MyBits         ; a beam goes by him, too
        mov     a,m
        ori     UNTOUCHED
        mov     m,a
        .fi
        mvi     a,255
        sta     MyLife
        xra     a
        sta     MyShock
        call    FaceHim
        lda     MyAct
        dcr     a
        jnz     KeeperComes
        call    ShowPicture
        mvi     b,127            ; 128 in the original, but two of those do not fit a byte
        lxi     d,48*256+32
        call    HeIsNear
        jnc     Stays
        mvi     a,2
        sta     MyAct
        jmp     Stays
KeeperComes:
        call    TakesTurns
        mvi     b,16
        mov     c,b
        lhld    MyX
        xchg
        lhld    SelfX
        call    IsWithin
        jnc     NotYetThere
        lxi     h,3
        shld    MyAct            ; and MyTimer
        .do     VILLAGE
        lxi     h,MyBits
        mov     a,m
        ani     $ff-UNTOUCHED
        mov     m,a
        .fi
        lda     MyCount
        sta     MyLife
        mvi     a,SND34
NotYetThere:
        mvi     a,13
        call    GoAhead
        mvi     c,CRITTERFALL/2
        jmp     FallMe
Lifts:
        xra     a
        sta     MyXM
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     LIFTTIME
        mvi     a,2
        jc      ShowPicture
        mvi     a,SND106
        mov     a,m
        cpi     LIFTTIME+STRIKETIME
        jc      Strikes
        xra     a
        sta     MyAct
        ret
Strikes:
        mvi     a,3
        call    ShowPicture
        lda     ScriptOn
        ora     a
        rnz
        lxi     b,6*256+20       ; behind and before him
        >WHICHWAY
        jnz     StrikesRight
        lxi     b,20*256+6
StrikesRight:
        lhld    MyX
        xchg
        lhld    SelfX
        call    IsWithin
        rnc
        lxi     b,14*256+10
        lhld    MyY
        xchg
        lhld    SelfY
        call    IsWithin
        rnc
        mvi     a,KNIFEHARM
        jmp     HarmHim
        .fi

        .do     CHAPTER=1
; What scripts have people do, by the original's numbers. 0 is to stand.
; 6: King and Toroko are thrown back. Then he lies there, and she runs.
THROWN  .eq     55
ActKnocked:
        lda     MyAct
        cpi     8
        jnc     TorokoActs
        sui     5
        rc
        jz      HasLanded
        dcr     a
        jnz     IsThrown
        mvi     a,7
        sta     MyAct
        mvi     a,-THROWN&$ff
        sta     MyYM
IsThrown:
        mvi     a,1
        call    ShowPicture
        lda     MyKind
        cpi     KIND60
        mvi     a,13
        jz      ThrownBy
        add     a
ThrownBy:
        call    GoAhead
        mvi     c,CRITTERFALL
        >FALLSTO
        rz
        mvi     a,5
        sta     MyAct
        ret
HasLanded:
        lda     MyKind
        cpi     KIND60
        rnz
        call    TakesTurns
        mvi     a,51
        jmp     WalkAlong
        .fi

        .do     CHAPTER<3
; 8: Jack walks.
ActJack:
        lda     MyAct
        sui     8
        mvi     a,0
        jnz     ShowPicture
        call    TakesTurns
        mvi     a,26
        jmp     WalkAlong
        .fi
        .do     CHAPTER=2
        .el
        .do     EAST
        .el
; 2: Mahin turns round to him.
ActMahin:
        lda     MyAct
        ani     2
        rrc
        jmp     ShowPicture
        .fi
        .fi
        .do     CHAPTER=1

; The door that is an enemy opens its eye.
ActDoor:
        mvi     b,64
        lxi     d,64*256+64
        call    HeIsNear
        mvi     a,0
        ral
        jmp     ShowPicture
        .fi

ActSmoke:
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     4
        rc
        jmp     RemoveMe

; Two pictures in turn.
TakesTurns:
        lda     FrameCount
        rrc
        ani     1
        jmp     ShowPicture

; What a kill leaves. MyCount is how much energy it is worth.
LASTS   .eq     172              ; frames
ActEnergy:
        .do     RIVER
        call    IsSwimming
        jz      ActHeart
        .fi
        lda     MyAct
        ora     a
        jnz     Bounces
        inr     a
        sta     MyAct
        lxi     h,MyCount        ; one that a script puts there is worth 1
        mov     a,m
        ora     a
        jnz     HasWorth
        .do     RUIN             ; none does there, but a dragon that falls leaves one
        mvi     m,DRAGONWORTH
        .el
        .do     MANYTHINGS+THRONE-FALLING     ; the Demon's, and the big ones of a capsule: who becomes a thing has no count yet
        mvi     m,DEMONWORTH
        .el
        inr     m
        .fi
        .fi
HasWorth:
        call    Random
        ani     63
        sui     32
        sta     MyXM
        call    Random
        ani     63
        cma
        sta     MyYM
Bounces:
        mvi     c,7
        call    FallMe
        mov     c,a
        ani     WALL
        lda     MyXM
        jz      NotBack
        cma
        inr     a
NotBack:
        mov     b,a
        mov     a,c
        ani     FLOOR
        mov     a,b
        jz      InFlight
        mvi     a,-32&$ff
        sta     MyYM
        mov     a,b              ; half the speed
        ral
        mov     a,b
        rar
InFlight:
        sta     MyXM
ActHeart:
        .do     CHAPTER>1
        >WHICHWAY
        jnz     NotYetGoing      ; one that lies there from the start
        .fi
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     LASTS
        jnc     RemoveMe
        cpi     LASTS-16
        jnz     NotYetGoing
        mvi     a,16             ; blink as if hit
        sta     MyShock
NotYetGoing:
        call    TakesTurns
        call    Touches
        .do     RIVER
        jc      IsTaken
        call    IsSwimming       ; there the current takes it with it
        rnz
        lda     MyXM
        lxi     b,77*256+$ff
        call    Quicken
        sta     MyXM
        jmp     ActCarried
IsTaken:
        .el
        rnc
        .fi
        lda     MyKind
        cpi     KIND1
        lda     MyCount
        jz      IsEnergy
        .do     CHAPTER=1
        lxi     b,KINDWORTH
        lhld    MyRecord
        dad     b
        lda     Life
        add     m
        .el
        cpi     7                ; from whom was worth more than 6 there is more
        mvi     b,2
        jc      KnowMuch
        mvi     b,6
KnowMuch:
        .do     KINGS+UNDEAD     ; nobody leaves any there
        mov     a,b
        .el
        lda     MyKind
        cpi     KIND86
        mov     a,b
        jz      IsShells
        .fi
        lxi     h,Life
        add     m
        .fi
        lxi     h,MaxLife
        cmp     m
        jc      Healed
        mov     a,m
Healed:
        call    SetLife
        mvi     a,SND20
        jmp     RemoveMe
        .do     CHAPTER>1-UNDEAD
IsShells:
        rrc                      ; 1 or 3
        lxi     h,Shells
        add     m
        inx     h                ; MostShells
        cmp     m
        jc      ShellsFit
        mov     a,m
ShellsFit:
        sta     Shells
        call    StatusChanged
        mvi     a,SND42
        jmp     RemoveMe
        .fi
IsEnergy:
        push    psw
        mvi     a,SND14
        pop     psw
        call    AddEnergy
        jmp     RemoveMe

; Me has no life left. If that starts its event, the event says what becomes of it. But
; not while there is another: then the next hit does it.
KillMe:
        lda     MyBits
        ani     RUNSONKILL
        jz      LeaveWorth
        xra     a
        sta     MyLife
        lda     ScriptOn
        ora     a
        jz      RunMyEvent
        ret
; What it is worth stays: a heart one time in five, and as often a missile if he can shoot it.
LeaveWorth:
        .do     HALL
        lda     MyKind
        cpi     KIND309
        jz      ButeFalls
        .do     DEPTHS
        cpi     KIND310
        jz      ButeFalls
        cpi     KIND311
        jz      ButeFalls
        cpi     KIND317
        jz      MesaDies
        cpi     KIND322
        jz      LightsBomb
        .fi
        .fi
        .do     MAZE
        .do     CORE+RIVER+OUTER
        .el
        lda     MyKind
        cpi     KIND153
        jz      GaudiFalls
        .do     NEST
        cpi     KIND173
        jz      ArmourBursts
        cpi     KIND175
        jz      LeavesShell
        cpi     KIND176
        jz      LeavesShell
        .el
        cpi     KIND155
        jz      GaudiFalls
        .fi
        .fi
LeaveNow:
        .fi
        .do     WINDY
        lda     MyKind
        cpi     KIND35
        jz      MannanFalls
        .fi
        .do     FEWHIDDEN+RIVER+RUIN  ; 2, 6, 13 and 15
        lda     MyKind
        cpi     KIND125
        jz      LeaveHidden
        .do     RUIN
        cpi     KIND200
        jz      DragonFalls
        .fi
        .fi
        call    MyVoice
        adi     SND50
        .do     CHAPTER=6
        lda     MyKind
        cpi     KIND44
        jz      PolishBursts
        .fi
        .do     MANYTHINGS+THRONE-KINGS-UNDEAD-FALLING-BALLOS-ORB
        lda     MyKind
        cpi     KIND253
        jz      CapsuleOpens
        .fi
        lxi     b,KINDWORTH
        lhld    MyRecord
        dad     b
        mov     a,m
        .do     NEST
        mov     b,a
        lda     MyKind
        cpi     KIND154
        mov     a,b
        jnz     WorthThat
        lda     MyCount          ; it had armour
        ora     a
        mov     a,b
        jz      WorthThat
        mvi     a,ARMOURWORTH
WorthThat:
        .fi
        push    psw
        call    RemoveMe
        call    Random
        mov     b,a
        pop     psw
        ora     a
        mov     c,a
        mvi     a,KIND4
        jz      BecomeKind
        push    b
        mov     a,b
        cpi     52
        mvi     a,KIND87
        jc      LeaveHeart
        .do     CHAPTER>1
        mov     a,b
        cpi     103
        jnc     LeaveEnergy
        .do     KINGS+UNDEAD
        .el
        .do     CHAPTER=2
        lda     ShellLevel
        .el
        lda     MostShells       ; ShellLevel is of the next weapon, whichever that is
        .fi
        ora     a
        mvi     a,KIND86
        jnz     LeaveHeart
        .fi
LeaveEnergy:
        .fi
        mvi     a,KIND1
LeaveHeart:
        call    BecomeKind
        pop     b
        mov     a,c
        sta     MyCount
        ret
        .do     MANYTHINGS+THRONE-KINGS-UNDEAD-FALLING-BALLOS-ORB
; What it held comes out, as energy and as nothing else: in pieces, for what is over once a level is full counts for nothing.
CapsuleOpens:
        call    SmokeHere
        call    SmokeHere
        .do     HELL             ; bit 7 only says that it is no event's
        lda     MyEvent
        ani     $7f
        sta     MyEvent
        .fi
CapsuleGives:
        call    PeekKeys         ; there can be six
        lda     MyEvent
        mov     c,a
        cpi     DEMONWORTH+1
        jc      CapsuleLast
        sui     DEMONWORTH
        sta     MyEvent
        mvi     a,KIND1
        lxi     d,0
        call    SendThing
        jmp     CapsuleGives
CapsuleLast:
        push    b
        call    RemoveMe
        jmp     LeaveEnergy
        .fi

; A = 0 to 2 for how big I sound.
MyVoice:
        lhld    MyRecord
        lxi     d,KINDFLAGS
        dad     d
        mov     a,m
        ani     VOICE
        rrc
        ret

        .do     FILM             ; nothing hurts him there, and his gun gets no more energy
HarmHim:
AddEnergy:
        ret
        .el
; Take A of his life, unless he was hurt just now.
SAFEFRAMES .eq  40
HarmHim:
        mov     c,a
        .do     CHAPTER>5
        lda     ScriptOn         ; nothing hurts him while something is said or shown
        ora     a
        rnz
        .fi
        lxi     h,SafeTime
        mov     a,m
        ora     a
        rnz
        mvi     m,SAFEFRAMES
        sta     Inspecting
        .do     NOBELL
        .el
        call    Ring
        .fi
        mvi     a,SND16
        .do     RIVER
        call    IsSwimming       ; there it does not throw him up
        jz      NotThrown
        .fi
        lxi     h,-$400
        shld    PlayerYM
NotThrown:
        lda     GunLevel
        ora     a
        jz      NoGunYet
        .do     MAZE
        mvi     a,FLAGITEM19     ; and twice as much of the gun's energy, or as much with the Arms Barrier
        call    Owns
        .do     OUTER          ; the Spur holds more than half of what a byte can
        mov     a,c
        jnz     CostsLess
        add     a
CostsLess:
        mov     b,a
        lda     GunEnergy
        sub     b
        jnc     EnergyLeft
LoseLevel:
        mov     b,a
        lxi     h,GunLevel
        dcr     m
        mov     a,m
        jz      LowestLevel
        call    EnergyNeed
        add     b
        jnc     LoseLevel
        jmp     EnergyLeft
        .el
        lda     GunEnergy
        jnz     CostsLess
        sub     c
CostsLess:
        sub     c
        .fi
        .el
        lda     GunEnergy        ; and twice as much of the gun's energy
        sub     c
        sub     c
        .fi
        .do     OUTER
        .el
LoseEnergy:
        jp      EnergyLeft
        mov     b,a
        lxi     h,GunLevel
        dcr     m
        mov     a,m
        jz      LowestLevel
        call    EnergyNeed
        add     b
        jmp     LoseEnergy
        .fi
LowestLevel:
        inr     m
EnergyLeft:
        sta     GunEnergy
NoGunYet:
        lda     Life
        sub     c
        jz      Dies
        jnc     SetLife
Dies:
        xra     a
        call    SetLife
        mvi     a,1
        sta     Hidden
        mvi     a,EVENTDEAD
        jmp     StartEvent

; Give the gun A more energy.
AddEnergy:
        lxi     h,GunEnergy
        add     m
        mov     b,a
        lda     GunLevel
        call    EnergyNeed
        cmp     b
        jz      EnergyFull
        jnc     KeepEnergy
EnergyFull:
        .do     OUTER
        mov     c,b
        .fi
        mov     b,a
        lda     GunLevel
        cpi     3
        jz      KeepEnergy
        inr     a
        sta     GunLevel
        .do     OUTER
        call    HasSpur
        jz      NoSpurLoads
        mov     a,c              ; the rest is for the next level, and nothing is heard of that
        sub     b
        mov     b,a
        jmp     KeepEnergy
NoSpurLoads:
        .fi
        mvi     b,0
        mvi     a,SND27
        .do     NOBELL
        .el
        call    Ring
        .fi
KeepEnergy:
        mov     m,b
        jmp     StatusChanged

; A = how much energy level A holds: 10, 20, 10. The third of the Fireball holds 20.
EnergyNeed:
        .do     CHAPTER>5
        push    h
        mov     l,a
        .do     OUTER
        call    HasSpur
        jz      NotSpurs
        mov     a,l
        pop     h
        cpi     2                ; the Spur 40, 60, 200
        mvi     a,40
        rc
        mvi     a,60
        rz
        mvi     a,FULLSPUR
        ret
NotSpurs:
        .fi
        .do     MAZE
        call    NeedsMuch
        .el
        call    HisMachine
        .fi
        mov     a,l
        pop     h
        jz      NeedsLess
        cpi     2                ; the Machine Gun's hold 30, 40, 16
        mvi     a,30
        rc
        mvi     a,40
        rz
        mvi     a,16
        ret
NeedsLess:
        .do     HASBLADE
        push    h
        mov     l,a
        lda     Armed
        .do     HASBOOST
        cpi     1
        jnz     NoShells
        mvi     a,FLAG766
        call    Owns
        jz      NoShells
        mvi     a,3              ; Super Missiles need 30, 60, 10
NoShells:
        .fi
        cpi     3
        mov     a,l
        pop     h
        jnz     NeedsNoMore
        .do     HASPIECES
        push    psw
        lda     Armed
        cpi     3
        jnz     ItIsTheBlade     ; Super Missiles
        call    HasNemesis
        jz      ItIsTheBlade
        pop     psw
        mvi     a,1              ; the Nemesis' always 1
        ret
ItIsTheBlade:
        pop     psw
        .fi
        cpi     2                ; the Blade's 30, 60, none
        mvi     a,30
        rc
        mvi     a,60
        rz
        .do     HASBOOST
        lda     Armed
        dcr     a
        mvi     a,10
        rz
        .fi
        xra     a
        ret
NeedsNoMore:
        .fi
        .fi
        cpi     2
        mvi     a,10
        .do     CHAPTER>2
        rc
        jz      Holds20
        lda     Armed
        ani     2
        mvi     a,10
        rz
Holds20:
        .el
        rnz
        .fi
        add     a
        ret
        .fi
