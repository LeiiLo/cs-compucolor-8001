; The Polar Star, and what it shares with the missiles of missile.inc. A shot goes 8 pixels a
; tick, half a tile, and is tried at every step.

; Of a shot. SHOTLEFT is 0 for a free one.
SHOTSIZE .eq    8                ; steps left and 1, way, level, place across, down, spark
SHOTSPARK .eq   7
STARSHOTS .eq   2                ; at a time
        .do     CHAPTER=1
MOSTSHOTS .eq     STARSHOTS
        .el
MISSILES .eq    6
        .do     CHAPTER=2
MOSTSHOTS .eq     STARSHOTS+MISSILES
        .el
BALLS   .eq     4
        .do     WITHHER
MOSTHIS .eq     STARSHOTS+MISSILES+BALLS
HERSHOTS .eq    4                ; Curly's
HERS    .eq     4                ; in their SHOTLEVEL
MOSTSHOTS .eq     MOSTHIS+HERSHOTS
        .el
        .do     OUTER
MOSTSHOTS .eq     STARSHOTS+MISSILES+BALLS+1+DEPTHS+DEPTHS+BALLOS+BALLOS+ORB+ORB ; Curly's come last
        .el
MOSTSHOTS .eq     STARSHOTS+MISSILES+BALLS
        .fi
        .fi
        .fi
        .fi
STEPS   .eq     3                ; a frame
        .do     ORB
NEARSTEPS .eq   4                ; half tiles: no shot and no missile flies further in a frame
MOSTNEARS .eq   12
        .fi
SPARKTIME .eq   2                ; frames that the end of a shot shows
SHOCKTIME .eq   5                ; frames that a hit shows
STAR    .eq     $43              ; a block that breaks

; Ways: 0 left, 1 up, 2 right, 3 down.
Shoot:
        .do     CHAPTER>5
        call    HisMachine
        jnz     MachineTurns
        .fi
        .do     OUTER
        call    HasSpur
        jnz     SpurTurns
        .fi
        lda     Pressed
        ani     FIRE
        rz
        lda     Hidden
        lxi     h,NoControl
        ora     m
        rnz
        lda     GunLevel
        ora     a
        rz
        mov     c,a              ; C = level
        .do     CHAPTER>1
        lda     Armed
        ora     a
        .do     CHAPTER=2
        jnz     ShootMissile
        .el
        jz      ShootStar
        dcr     a
        jz      ShootMissile
        .do     HASBLADE
        dcr     a
        jnz     ShootBlade
        .fi
        jmp     ShootBall
ShootStar:
        .fi
        .fi
        lxi     h,Shots
        mov     a,m
        ora     a
        jz      FreeShot
        lxi     h,Shots+SHOTSIZE
        mov     a,m
        ora     a
        rnz                      ; two at a time
FreeShot:
        .do     CHAPTER>1
        mvi     a,1
        sta     AnyShots
        .fi
        mvi     a,SND32
        mov     a,c
        inr     a
        add     a
        add     a
        inr     a
        mov     m,a              ; 8, 12 or 16 steps, and 1
        inx     h
        lda     Facing
        ora     a
        mvi     b,2
        lxi     d,192-256        ; it begins 6 pixels in front of him, after its first step
        jz      ShootsRight
        mvi     b,0
        lxi     d,256-192
ShootsRight:
        lda     Keys             ; Down goes to the carry, Up to the sign
        add     a
        mvi     a,1
        jm      ShootsUpright
        jnc     ShootsAcross
        lda     Touching
        ani     STANDING
        jnz     ShootsAcross     ; down only in the air
        mvi     a,3
ShootsUpright:
        dcr     b                ; 1 pixel in front, and 8 above or below
        mov     b,a
        lxi     d,32
        jp      ShootsAcross
        lxi     d,-32
ShootsAcross:
        mov     m,b
        inx     h
        mov     m,c
        inx     h
        push    h
        lhld    SelfX
        dad     d
        xchg
        pop     h
        mov     m,e
        inx     h
        mov     m,d
        inx     h
        push    h
        lhld    SelfY
        mov     a,b
        rrc
        jc      AboveHim
        lxi     d,96             ; 3 pixels below his middle
        dad     d
AboveHim:
        xchg
        pop     h
        mov     m,e
        inx     h
        mov     m,d
        inx     h
        mvi     m,0
        ret

UpdateShots:
        .do     CHAPTER=1
        lxi     h,Shots
        call    FlyShot
        lxi     h,Shots+SHOTSIZE
        .el
        xra     a
        sta     AnyShots
        .do     CHAPTER>5
        sta     HasBurst         ; all that lives has seen it
        .fi
        lxi     h,FlyShot
; Call HL for each shot, with HL at it.
EachShot:
        shld    ShotRoutine
        lxi     h,Shots
        mvi     b,MOSTSHOTS
NextShot:
        push    h
        push    b
        lxi     d,ShotDone
        push    d
        xchg
        lhld    ShotRoutine
        xchg
        push    d
        ret
ShotDone:
        .do     KINGS+UNDEAD+ORB
        call    PeekKeys         ; six missiles look at all sixteen balls
        .fi
        pop     b
        pop     h
        lxi     d,SHOTSIZE
        dad     d
        dcr     b
        jnz     NextShot
        ret
        .fi
FlyShot:
        mov     a,m
        ora     a
        rz
        push    h
        lxi     d,ThisShot
        mvi     b,SHOTSIZE/4
        call    CopyFour
        .do     ORB
        call    ListNears
        .fi
        .do     CHAPTER>1
        lda     ShotLevel
        ora     a
        jm      FlyMissile
        .do     CHAPTER>2
        cpi     ISBALL
        jnc     FlyBall
        .do     HASBLADE
        cpi     ISBLADE
        jnc     FlyBlade
        .fi
        .fi
        .fi
        mvi     a,STEPS
NextStep:
        sta     StepsLeft
        call    ShotStep
        lda     ThisShot
        ora     a
        jz      ShotFlown
        lda     StepsLeft
        dcr     a
        jnz     NextStep
ShotFlown:
        .do     CHAPTER>1
        lxi     h,AnyShots
        lda     ThisShot
        ora     m
        mov     m,a
        .fi
        pop     d
        lxi     h,ThisShot
        mvi     b,SHOTSIZE/4
        jmp     CopyFour

ShotStep:
        lxi     h,ThisShot
        dcr     m
        jz      EndShot
        .do     CHAPTER>5
        lda     ShotWay          ; one of the Machine Gun drifts
        rrc
        lxi     h,ShotY
        jnc     DriftsBy
        lxi     h,ShotX
DriftsBy:
        lda     ThisShot+SHOTSPARK
        ora     a
        cnz     AddSmall
        .fi
StepAhead:
        lxi     b,0              ; how far off its front is: 2 pixels ahead
        lxi     d,0
        lda     ShotWay
        dcr     a
        jnz     StepAcross
        lxi     h,ShotY+1
        dcr     m
        lxi     b,-64
        jmp     Stepped
StepAcross:
        lxi     h,ShotX+1
        jm      StepLeft
        dcr     a
        jz      StepRight
        lxi     h,ShotY+1
        inr     m
        lxi     b,64
        jmp     Stepped
StepLeft:
        dcr     m
        lxi     d,-64
        jmp     Stepped
StepRight:
        inr     m
        lxi     d,64
Stepped:
        lhld    ShotY
        dad     b
        push    h
        lhld    ShotX
        dad     d
        pop     d
        call    IsInside
        jnc     HitThings
        lda     Kind
        .do     CHAPTER>2
        cpi     NET
        jz      HitThings
        .fi
        cpi     STAR
        mvi     a,SND28
        jnz     HitsWall
        mvi     a,TILEEMPTY
        call    SetTile
        mvi     a,SND12
        .do     CHAPTER>1
        .do     OUTER
        lda     ShotLevel
        ani     $f0
        cpi     ISBEAM
        jz      HitThings
        .fi
        jmp     EndShot
HitsWall:
        lda     ShotLevel
        ora     a
        jm      Burst
        .do     HASPIECES
        cpi     ISNEMESIS
        jnc     HitsRock
        .fi
        .do     HASBLADE
        cpi     ISBLADE
        jnc     HitThings
        .fi
HitsRock:
        mvi     a,SND28
        .el
HitsWall:
        .fi
EndShot:
        mvi     a,SPARKTIME
        sta     ThisShot+SHOTSPARK
        xra     a
        sta     ThisShot
        ret

        .do     ORB
; Of up to forty Targets a shot can meet few in one frame. It looks at those only, at each of its steps.
ListNears:
        xra     a
        sta     NearCount
        lda     TargetCount
        mov     b,a
        lda     ShotX+1
        adi     3+NEARSTEPS
        mov     c,a
        lxi     h,Targets
        jmp     AnyNears
NextNear:
        mov     e,m
        inx     h
        mov     d,m              ; DE = its THINGX+1
        inx     h
        xchg
        mov     a,c
        sub     m
        xchg
        cpi     2*NEARSTEPS+7
        jc      NearlyThere
AnyNears:
        dcr     b
        jp      NextNear
        ret
NearlyThere:
        push    h
        lxi     h,THINGY-THINGX
        dad     d
        lda     ShotY+1
        sub     m
        adi     3+NEARSTEPS
        cpi     2*NEARSTEPS+7
        jnc     NotNearIt
        lxi     h,NearCount
        mov     a,m
        cpi     MOSTNEARS
        jnc     NotNearIt
        inr     m
        add     a
        adi     #Nears
        mov     l,a
        aci     /Nears
        sub     l
        mov     h,a
        mov     m,e
        inx     h
        mov     m,d
NotNearIt:
        pop     h
        jmp     AnyNears
        .fi

; Hurt the first of the Targets that this shot is in.
HitThings:
        .do     ORB
        lda     NearCount
        .el
        lda     TargetCount
        .fi
        mov     b,a
        lda     ShotX+1
        adi     3
        mov     c,a
        .do     ORB
        lxi     h,Nears
        .el
        lxi     h,Targets
        .fi
        jmp     AnyTargets
; Most are far off, so this is quick to go by.
NextTarget:
        mov     e,m
        inx     h
        mov     d,m              ; DE = its THINGX+1
        inx     h
        xchg
        mov     a,c
        sub     m
        xchg
        cpi     7
        jc      CloseAcross
AnyTargets:
        dcr     b
        jp      NextTarget
        ret
CloseAcross:
        push    h
        push    b
        lxi     h,THINGY-THINGX
        dad     d
        lda     ShotY+1
        call    IsClose
        jnc     NotThisOne
        lxi     h,-THINGX-1
        dad     d
        shld    Slot
        call    LoadMe
        lda     MyKind
        call    FindKind
        lxi     d,KINDFLAGS
        dad     d
        mov     a,m
        .do     CHAPTER=1
        ani     SHOOTABLE
        jz      NotThisOne
        lda     ShotLevel
        .el
        .do     CHAPTER>5
        lda     MyBits
        ani     UNHURT           ; the same bit as ARMOUR
        jnz     HasArmour
        mov     a,m
        .fi
        ani     SHOOTABLE+ARMOUR
        jz      NotThisOne
        .do     CHAPTER>5
HasArmour:
        .fi
        sta     Armoured
        lda     ShotLevel
        ora     a
        jm      MissileReach
        .do     CHAPTER>2
        cpi     ISBALL
        jnc     BallReach
        .fi
        .fi
        .do     HASBLADE
        cpi     ISBLADE
        jnc     BladeReach
        .fi
        .do     CHAPTER>5
        .do     WITHHER
        call    WhoseShot
        .el
        mov     c,a
        lda     Rounds
        ora     a
        .fi
        mov     a,c
        lxi     b,2*256+2        ; the Machine Gun's reach 2 pixels any way
        jnz     GoesAcross
        .fi
        add     a
        mov     c,a              ; it reaches 2 pixels to a level across its way
        mvi     b,6              ; and 6 along it
        lda     ShotWay
        rar
        jnc     GoesAcross
        mov     b,c
        mvi     c,6
GoesAcross:
        lxi     h,ShotX
        call    InMyBox
        jc      HitTarget
NotThisOne:
        pop     b
        pop     h
        jmp     AnyTargets
HitTarget:
        .do     CHAPTER>1
        lda     ShotLevel
        ora     a
        jm      MissileHits
        .fi
        pop     b
        pop     h
        .do     CHAPTER>1
        lda     Armoured
        ani     SHOOTABLE
        jnz     NoArmour
        mvi     a,SND31
        jmp     EndShot
NoArmour:
        .fi
        lda     ShotLevel        ; 1, 2 or 4 of its life
        .do     CHAPTER>2
        cpi     ISBALL
        jnc     BallHits
        .fi
        .do     HASBLADE
        cpi     ISBLADE
        jnc     BladeHits
        .fi
        .do     CHAPTER>5
        .do     WITHHER
        call    WhoseShot
        .el
        mov     c,a
        lda     Rounds
        ora     a
        .fi
        mov     a,c
        jz      ByAStar
        add     a                ; or 2, 4 or 6
        jmp     KnowHarm
ByAStar:
        .fi
        cpi     3
        jnz     KnowHarm
        inr     a
KnowHarm:
        mov     c,a
        .do     CHAPTER>1
        lxi     h,EndShot
        push    h
; Me loses C life, and what that does to it. Igor has twice as much as a byte can hold, and so have the frog, Omega and Curly.
HarmMe:
        .do     TWICELIFE
        lda     MyKind
        .do     MAZE
        .do     CLINIC
        cpi     KIND160          ; Puu Black
        .el
        .do     CORE
        cpi     KIND1300
        .el
        .do     RIVER
        cpi     KIND1400         ; Ironhead
        .el
        .do     DEPTHS
        cpi     KIND1322         ; the Heavy Press
        .el
        .do     BALLOS
        .do     FILM             ; nobody
        ora     a
        .el
        cpi     KIND340
        .fi
        .el
        .do     ORB              ; all four of his parts
        cpi     KIND1366         ; but not the eyes that fly about him
        jnc     LosesLife
        cpi     KIND1360
        jnc     QuarterOf
        ora     a
        .el
        cpi     KIND1200         ; Monster X
        jz      QuarterOf
        cpi     KIND169          ; and Balrog
        .fi
        .fi
        .fi
        .fi
        .fi
        .fi
        .el
        .do     CHAPTER=2
        cpi     KIND88
        .el
        .do     CHAPTER=4
        cpi     KIND1001
        .el
        .do     CHAPTER=8
        cpi     KIND140          ; Toroko
        .el
        cpi     KIND118          ; Curly
        jz      HalfAsMuch
        cpi     KIND1100         ; Omega's shell
        .fi
        .fi
        .fi
        .fi
        jnz     LosesLife
        .do     GIANT+CORE+RIVER+DEPTHS+BALLOS+ORB ; a quarter
QuarterOf:
        lxi     h,HalfPoint
        mov     a,m
        add     c
        mov     c,a
        ani     3
        mov     m,a
        mov     a,c
        rrc
        rrc
        ani     $3f
        mov     c,a
        .el
HalfAsMuch:
        lxi     h,HalfPoint
        mov     a,m
        add     c
        rar
        mov     c,a
        sbb     a
        ani     1
        mov     m,a
        .fi
LosesLife:
        .fi
        .fi
        mvi     a,SHOCKTIME
        sta     MyShock
        lxi     h,MyLife
        mov     a,m
        sub     c
        mov     m,a
        jz      HitKills
        jnc     HitHurts
HitKills:
        call    KillMe
        jmp     HitDone
HitHurts:
        call    MyVoice
        adi     SND70
HitDone:
        .do     CHAPTER=1
        call    StoreMe
        jmp     EndShot
        .el
        jmp     StoreMe
        .fi

; Carry if A and the byte at HL, both half tiles, are 3 or less apart.
IsClose:
        sub     m
        adi     3
        cpi     7
        ret

DrawShots:
        call    TintShots
        xra     a                ; not as the last thing was
        sta     Mirror
        .do     CHAPTER=1
        lxi     h,Shots
        call    DrawShot
        lxi     h,Shots+SHOTSIZE
        .el
        lxi     h,DrawShot
        jmp     EachShot
        .fi
DrawShot:
        mov     a,m
        inx     h
        ora     a
        jnz     ShotFlies
        push    h
        lxi     d,SHOTSPARK-1
        dad     d
        mov     a,m
        ora     a
        jz      NoSpark
        dcr     m
        pop     h
        mvi     a,6              ; the spark is the last picture
        inx     h
        jmp     HaveShot
NoSpark:
        pop     h
        ret
ShotFlies:
        mov     a,m
        inx     h
        .do     CHAPTER>1
        mov     c,a
        mov     a,m
        ora     a
        .do     CHAPTER>2
        jm      IsMissile
        cpi     ISBALL
        jnc     DrawBall
        .do     HASBLADE
        cpi     ISBLADE
        jnc     DrawBlade
        .fi
IsMissile:
        ora     a
        .fi
        mov     a,c
        jm      DrawMissile
        .fi
        ani     1
        mov     a,m              ; the level
        .do     WITHHER
        jz      DrawsAcross
        ani     3                ; HERS look like his
        jmp     DrawsUpright
DrawsAcross:
        ani     3
        .el
        jnz     DrawsUpright
        .fi
        sui     3
DrawsUpright:
        adi     2
HaveShot:
        .do     HASBLADE
        lxi     d,ShotPictures
; Number A of the pictures at DE, which may be any of the first 256.
TakesPicture:
        inx     h
        push    h
        mov     l,a
        mvi     h,0
        dad     h
        dad     h
        dad     h
        .el
        inx     h
        add     a
        add     a
        add     a
        push    h
        mov     l,a
        mvi     h,0
        lxi     d,ShotPictures
        .fi
        dad     d
        xthl
        mov     e,m
        inx     h
        mov     d,m
        inx     h
        push    d
        mov     a,m
        inx     h
        mov     h,m
        mov     l,a
        call    ToPixels
        mov     b,h
        .do     EAST             ; as things are, see DrawThing
        mov     a,l
        ani     $fe
        mov     c,a
        .el
        mov     c,l
        .fi
        pop     h
        call    ToPixels
        xchg
        pop     h
        jmp     DrawSprite

; Levels 1 to 3 across, then up and down.
ShotPictures:
        .db     $10,$10,$10,$10,$10,$10,$10,$10
        .db     $18,$18,$18,$18,$18,$18,$18,$18
        .db     $38,$38,$38,$38,$38,$38,$38,$38
        .db     0,0,0,0,$ff,0,0,0
        .db     0,0,0,$ff,$ff,0,0,0
        .db     0,0,0,$ff,$ff,$ff,0,0
        .db     $00,$14,$08,$36,$08,$14,$00,$00
        .do     CHAPTER>1
; Missiles to the left, up, to the right and down, and two puffs of a burst.
MISSILEPICTURE .eq 7
        .db     $10,$38,$38,$38,$7c,$44,$00,$00
        .db     $00,$00,$60,$3e,$3f,$3e,$60,$00
        .db     $00,$00,$44,$7c,$38,$38,$38,$10
        .db     $00,$00,$03,$3e,$7e,$3e,$03,$00
        .db     $18,$66,$42,$81,$81,$42,$66,$18
        .db     $00,$18,$2c,$5a,$34,$18,$00,$00
        .do     CHAPTER>2
; Fireballs.
BALLPICTURE .eq 13
        .db     $00,$00,$38,$4c,$54,$64,$38,$00
        .db     $00,$00,$38,$64,$54,$4c,$38,$00
        .db     $00,$38,$4c,$8e,$92,$e2,$64,$38
        .db     $00,$38,$64,$e2,$92,$8e,$4c,$38
        .do     MAZE
; The first Snake. The others are as the large balls.
        .db     $18,$0c,$06,$06,$0c,$18,$30,$18
        .db     $18,$30,$60,$60,$30,$18,$0c,$18
        .fi
        .fi
        .fi
