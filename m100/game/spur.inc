; The Spur, in chapter 7. It takes the Polar Star's place, and flag arms13 says so. A press shoots as that does at its best. While Fire
; is held it loads: his level and energy are what is loaded, and 1 and 0 when nothing is. When he lets go at level 2 or 3 or with
; all that it holds, a beam goes through everything on its way. There is one at a time, in the last slot of the shots: how many steps it
; and its trail still have, and 1; its way; ISBEAM and 1 to 3; the place of its head; and how many steps that has gone.
ISBEAM  .eq     $20
TRAILS  .eq     22               ; steps of half a tile that the trail is long, and stays
BEAMTIME .eq    31+TRAILS        ; and the head goes 30
FULLSPUR .eq    200

; A = 0 and Z unless it is in his hand. Changes only A.
HasSpur:
        lda     Armed
        ora     a
        jnz     NotHis
        mvi     a,FLAGARMS13
        jmp     Owns
; Z if it is full. HL = his level and energy.
IsFull:
        lhld    GunLevel
        mov     a,l
        cpi     3
        rnz
        mov     a,h
        cpi     FULLSPUR
        ret

; Before he takes another weapon: what is loaded is lost.
Unload:
        xra     a
        sta     Loaded
        call    HasSpur
        rz
        lxi     h,1
        shld    GunLevel
        ret

; Every frame with it in his hand.
SpurTurns:
        lda     Hidden
        lxi     h,NoControl
        ora     m
        rnz
        lda     Keys
        ani     FIRE
        jz      LetsGo
        lda     Pressed          ; so he had let go of it since the last frame
        ani     FIRE
        cnz     LetsGo
        call    IsFull
        jz      IsLoaded
        mvi     a,FLAGITEM20
        call    Owns
        lxi     b,6*256+102      ; 2 a tick
        jz      LoadsMore
        lxi     b,9*256+154      ; or 3 with the Turbocharge
LoadsMore:
        lxi     h,GunTime
        mov     a,m
        add     c
        mov     m,a
        mvi     a,0
        adc     b
        call    AddEnergy
        call    IsFull
        jz      IsLoaded
        mvi     a,1
        sta     Loaded
        lda     GunLevel
        lxi     h,LoadTones-1
        call    ToneOf
        mvi     a,SND59
        jmp     LoadSound
IsLoaded:
        lxi     h,Loaded         ; 2 since that is heard
        mvi     a,2
        cmp     m
        jz      MayShoot
        mov     m,a
        mvi     a,SND65
LoadSound:
MayShoot:
        lda     Pressed
        ani     FIRE
        rz
        lda     Beam
        ora     a
        rnz
        mvi     c,3
        jmp     ShootStar
LetsGo:
        lxi     h,Loaded
        mov     b,m
        mvi     m,0
        lhld    GunLevel
        xchg
        mov     a,e
        dcr     a
        ora     d
        rz                       ; nothing is loaded
        push    b
        push    d
        lxi     h,1
        shld    GunLevel
        call    StatusChanged
        pop     d
        pop     b
        mov     a,b
        ora     a
        rz                       ; that was from a save
        dcr     e
        rz
        lda     Beam
        ora     a
        rnz
        mov     a,d
        cpi     FULLSPUR
        jnz     KnowBeam
        inr     e
KnowBeam:
        mov     a,e
        lxi     h,BeamTones-1
        call    ToneOf
        mov     a,e
        add     a
        add     a
        sta     BeamLife
        mov     a,e
        adi     ISBEAM
        mov     c,a
        lxi     h,Beam
        call    FreeShot         ; as the Polar Star does. Then HL = its SHOTSPARK
        lxi     d,-SHOTSPARK
        dad     d
        mvi     m,BEAMTIME
        mvi     a,SND62
        ret
; A = byte A of the table at HL. Keeps the rest but HL.
ToneOf:
        add     l
        mov     l,a
        mvi     a,0
        adc     h
        mov     h,a
        mov     a,m
        ret
; The upper bytes of the pitches.
LoadTones .db   $06,$04,$03
BeamTones .db   $04,$08,$11

; From FlyShot, with it in ThisShot.
FlyBeam:
        mvi     a,STEPS
BeamGoes:
        sta     StepsLeft
        lxi     h,ThisShot
        dcr     m
        jz      BeamGone
        mov     a,m
        cpi     TRAILS+1
        jc      TrailEnds
        lda     BeamLife
        ora     a
        jnz     BeamFlies
        mvi     m,TRAILS         ; it is used up
        jmp     TrailEnds
BeamFlies:
        sta     BeamHarm
        lxi     h,ThisShot+SHOTSPARK
        inr     m
        call    StepAhead
TrailEnds:
        lda     StepsLeft
        dcr     a
        jnz     BeamGoes
        jmp     ShotFlown
BeamGone:
        xra     a
        sta     ThisShot+SHOTSPARK
        jmp     ShotFlown

; From HitThings, for each that is near. The head harms as much as it has life left, which was 4, 8 or 12, and has 1 less after that. The
; trail harms 3, 6 or 11 more, and reaches 6 pixels every way. The head reaches 2, 4 or 6 across its way.
BeamReach:
        lxi     b,6*256+6
        lxi     h,ShotX
        call    InMyBox
        jnc     NotThisOne
        lda     ShotLevel
        ani     3
        add     a
        mov     c,a
        mvi     b,6
        lda     ShotWay
        rrc
        jnc     HeadAcross
        mov     b,c
        mvi     c,6
HeadAcross:
        lxi     h,ShotX
        call    InMyBox
        mvi     c,0
        jnc     OnlyTrail
        lxi     h,BeamLife
        mov     a,m
        ora     a
        jz      HeadHarms
        dcr     m
HeadHarms:
        lda     BeamHarm
        mov     c,a
OnlyTrail:
        lda     Armoured
        ani     SHOOTABLE
        jz      NotThisOne
        lda     ShotLevel
        ani     3
        mov     b,a
        add     a
        add     b
        cpi     9
        jnz     TrailHarms
        adi     2
TrailHarms:
        add     c
        mov     c,a
        lxi     h,NotThisOne
        push    h
        jmp     HarmMe

; Its lines go right into Frame, from the end of the trail to the head. One is a dot thick, or two with one between them, or four.
DrawBeam:
        lhld    Beam+5
        call    ToDots
        lda     CameraY
        mov     l,a
        mvi     h,0
        dad     h
        dad     h
        dad     h
        call    InTheView
        push    h
        lhld    Beam+3
        call    ToDots
        lhld    CameraX
        call    InTheView
        pop     d                ; HL = its middle across, DE = down
        lxi     b,96*256+64
        lda     Beam+1
        rrc
        jnc     LiesAcross
        xchg                     ; HL = its middle along its way, DE = beside it
        lxi     b,64*256+96      ; and B and C how far the view goes there
LiesAcross:
        push    d
        push    b
        lda     Beam
        mov     c,a
        lda     Beam+SHOTSPARK
        cmp     c
        jc      NotYetLess
        mov     a,c
NotYetLess:
        cpi     TRAILS
        jc      KnowTrail
        mvi     a,TRAILS
KnowTrail:
        add     a
        add     a
        mov     c,a              ; so many dots behind the head's middle, and 4 before it
        lda     Beam+1
        ani     2
        mov     a,c
        jnz     GoesOnward
        mvi     a,4              ; to the left and up it begins with the head
GoesOnward:
        cma
        mov     e,a
        mvi     d,$ff
        inx     d
        dad     d
        xchg                     ; DE = where it begins
        mov     a,c
        adi     4
        mov     l,a
        mvi     h,0
        dad     d                ; HL = after its end
        pop     b
        mov     a,d
        ral
        jnc     BeginsInside
        lxi     d,0
BeginsInside:
        mov     a,d
        ora     a
        jnz     NoBeam
        ora     h
        jm      NoBeam
        jnz     EndsOutside
        mov     a,l
        cmp     b
        jc      EndsInside
EndsOutside:
        mov     l,b
EndsInside:
        mov     a,l
        sub     e
        jz      NoBeam
        jc      NoBeam
        mov     b,a              ; B dots from E on
        pop     h
        lda     Beam+2
        ani     3
        mov     d,a
        dcr     a
        cma
        inr     a
        add     l                ; its first line is that many less 1 beside the middle
        mov     l,a
        mov     a,h
        ora     a
        rnz
        mov     a,l
        adi     3
        rc
        cmp     c
        rnc
        mvi     h,%1
        dcr     d
        jz      KnowLines
        mvi     h,%101
        dcr     d
        jz      KnowLines
        mvi     h,%1111
KnowLines:
        lda     Beam+1
        rrc
        jc      GoesUpright
; Lines H from row L on, B dots from column E on.
        mov     d,l
        push    h
        call    FramePlace
        pop     d
        push    h
        mov     l,d
        mvi     h,0
        inr     c
MoveLines:
        dcr     c
        jz      LinesMoved
        dad     h
        jmp     MoveLines
LinesMoved:
        xchg
        pop     h
        push    h
        push    d
        mov     a,e
        call    DrawLines
        pop     d
        pop     h
        mov     a,d
        ora     a
        rz
        lxi     d,STRIDE
        dad     d
DrawLines:
        push    b
        mov     c,a
NextInLine:
        mov     a,m
        ora     c
        mov     m,a
        inx     h
        dcr     b
        jnz     NextInLine
        pop     b
        ret
; Lines H from column L on, B dots from row E on.
GoesUpright:
        mov     d,e
        mov     e,l
        push    h
        call    FramePlace
        pop     d
        mvi     a,1
        inr     c
FirstBit:
        dcr     c
        jz      KnowFirstBit
        add     a
        jmp     FirstBit
KnowFirstBit:
        mov     c,a
PageOfBeam:
        mvi     e,0              ; what it is in this page
RowOfBeam:
        mov     a,e
        ora     c
        mov     e,a
        mov     a,c
        rlc
        mov     c,a
        dcr     b                ; keeps the carry
        jz      PageIsKnown
        jnc     RowOfBeam
PageIsKnown:
        push    h
        push    d
LineOfBeam:
        mov     a,d
        ora     a
        jz      LinesDrawn
        rar
        mov     d,a
        jnc     NotThisLine
        mov     a,m
        ora     e
        mov     m,a
NotThisLine:
        inx     h
        jmp     LineOfBeam
LinesDrawn:
        pop     d
        pop     h
        mov     a,b
        ora     a
        rz
        push    d
        lxi     d,STRIDE
        dad     d
        pop     d
        jmp     PageOfBeam
NoBeam:
        pop     h
        ret
; DE = the place HL in dots, signed.
ToDots:
        mov     a,h
        push    psw
        call    ToPixels
        xchg
        pop     psw
        cpi     $e0
        rc
        mov     a,d
        ori     $fc
        mov     d,a
        ret
; HL = where in the view the middle is of a picture that begins at DE, when the view begins at HL.
InTheView:
        mov     a,e
        sub     l
        mov     l,a
        mov     a,d
        sbb     h
        mov     h,a
        lxi     d,4
        dad     d
        ret
; HL = where row D of the view is in Frame at column E, and C = how far down that page.
FramePlace:
        lxi     h,Frame
        mov     a,d
        ani     7
        mov     c,a
        mov     a,d
        mvi     d,0
        dad     d
        lxi     d,STRIDE
FramePage:
        sui     8
        rc
        dad     d
        jmp     FramePage

; It for the Polar Star, wherever that is.
        .do     RUIN+FIELDS      ; nobody needs that there
        .el
OnTAM:
        .do     CLIFF            ; the Blade for the Nemesis, or that for the Blade: flag 1372 says which it is
        lda     Armed
        lxi     h,GunLevel
        cpi     3
        jz      StarIsHere
        lxi     h,BladeLevel
        .el
        mvi     a,FLAGARMS13
        call    SetFlag
        lda     Armed
        lxi     h,GunLevel
        ora     a
        jz      StarIsHere
        lxi     h,FireLevel
        dcr     a
        jz      StarIsHere
        lxi     h,ShellLevel
        .fi
StarIsHere:
        mvi     m,1
        inx     h
        mvi     m,0
        jmp     StatusChanged
        .fi
