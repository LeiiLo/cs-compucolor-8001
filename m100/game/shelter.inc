; What part C has for its last two scenes: the Shelter's door, and the bike. See also ActPerson.
        .in     game/smoke.inc

DoorBursts:
        call    SmokeHere
        call    SmokeHere
        call    SmokeHere
        jmp     RemoveMe

; The bike. 1: both of them are on it. 2: it shakes, runs away to the left with them, turns round,
; and comes back through the air. In the original it runs on in between. Here it waits as soon as
; nobody can see it: what is further away stands still.
BIKERUNS .eq    10               ; frames
BIKEFACES .eq   13
BIKEFLIES .eq   86
BIKESPEED .eq   -99
BIKEPULL .eq    5
BIKEWAITS .eq   116              ; so fast it is when it has just left the view
BIKERISES .eq   6                ; half tiles
BIKEAIR .eq     -127
ActBike:
        lda     MyAct
        ora     a
        rz
        dcr     a
        mvi     a,1
        jz      ShowPicture
        lda     FrameCount
        rrc
        cc      SmokeHere
        mvi     a,SND34
        lxi     h,MyTimer
        inr     m
        mov     a,m
        cpi     BIKERUNS
        jc      BikeShakes
        mvi     a,BIKESPEED&$ff
        jz      BikeGoes
        mov     a,m
        cpi     BIKEFLIES
        jnc     BikeAway
        cpi     BIKEFACES
        cz      FaceRight        ; A is not 0
        lda     MyXM
        adi     BIKEPULL
        cpi     BIKEWAITS
        rz
BikeGoes:
        sta     MyXM
        jmp     Drift
BikeAway:
        jnz     Drift
        lxi     h,MyY+1
        mov     a,m
        sui     BIKERISES
        mov     m,a
        xra     a
        call    FaceRight        ; to the left
        mvi     a,BIKEAIR&$ff
        jmp     BikeGoes
BikeShakes:
        sta     MyShock
        ret
