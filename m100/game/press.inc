; The Heavy Press, who fills columns 8 to 12 above the last hall of the Sanctuary. He is a part of the map, behind rock that breaks as his life
; goes, from below: row 8 leaves only air. This thing is his eye, the only place where he can be hurt, and one tile of the rock below it is open.
; His life is counted in fours, see HarmMe.
PRESSLEFT .eq   8
PRESSWIDE .eq   5
; 0: he waits, 1 and then 3: he fights, 2: he is beaten, 4: he breaks, 5: he falls, 6: the pieces beside the eye fall, too.
; MyXM = the rows that still hide him and 1, and MyCount = what comes next.
ActThePress:
        lxi     h,PressActs
        lda     MyAct
        jmp     ActsBy
PressActs:
        .dw     PressWaits,PressBegins,PressIsBeaten,PressFights,PressBreaks,PressFallsDown,PressFallsDown
PressWaits:
        lda     MyYM             ; a piece: see PiecesFall
        ora     a
        mvi     a,6
        jnz     ToAct
        lxi     h,MyBits
        mov     a,m
        ori     UNTOUCHED
        mov     m,a
        xra     a
        jmp     ShowPicture
PressBegins:
        lxi     h,MyBits
        mov     a,m
        ani     $ff-UNTOUCHED
        mov     m,a
        mvi     a,9
        sta     MyXM
        xra     a
        sta     MyCount
        mvi     a,3
        call    ToAct
        jmp     LightningComes
PressFights:
        xra     a
        call    ShowPicture
        call    ShowBoss
        mvi     b,45
        lxi     d,8*256+19
        call    HeIsNear
        mvi     a,10
        cc      HarmHim
        lda     MyXM             ; is his life less than so many times 17 and a half?
        cpi     2
        jc      AllIsOpen
        mov     l,a
        mvi     h,0
        mov     d,h
        mov     e,l
        dad     h                ; 2
        dad     h                ; 4
        dad     h                ; 8
        dad     d                ; 9
        dad     h                ; 18
        dad     d                ; 19
        dad     h                ; 38
        mov     a,l              ; and 35 is 3 less
        sub     e
        mov     l,a
        mov     a,h
        sbb     d
        mov     h,a
        mov     a,l
        sub     e
        mov     l,a
        mov     a,h
        sbb     d
        mov     h,a
        mov     a,l
        sub     e
        mov     e,a
        mov     a,h
        sbb     d
        mov     d,a              ; DE = 35 of them
        lda     MyLife
        mov     l,a
        mvi     h,0
        dad     h
        mov     a,l
        sub     e
        mov     a,h
        sbb     d
        cc      NextRowBreaks
AllIsOpen:
        lda     MyCount
        mov     e,a
        mvi     d,0
        lxi     h,PressWaitsFor
        dad     d
        mov     c,m
        call    TicksGo
        rc
        lxi     h,MyCount
        mov     a,m
        inr     m
        cpi     4
        jz      LightningAgain
        rrc
        lxi     h,17*512         ; from the right, then from the left
        jnc     SpinnerFrom
        lxi     h,3*512
SpinnerFrom:
        push    h
        call    StoreMe
        pop     h
        shld    MyX
        lxi     h,15*512
        shld    MyY
        lxi     d,-TOPFALL*256&$ff00
        mvi     b,KIND323
        jmp     SendStored
PressWaitsFor .db 101,80,80,80,59
LightningAgain:
        mvi     m,0
        mvi     a,100
        sta     MyTimer
LightningComes:
        call    StoreMe
        lxi     h,134*32
        shld    MyY
        lxi     d,0
        mvi     b,KIND325
        jmp     SendStored
; The lowest row of the rock that still hides him breaks.
NextRowBreaks:
        lxi     h,MyXM
        dcr     m
        mov     c,m
        mvi     b,PRESSLEFT
NextOfRow:
        mov     a,c
        cpi     7
        mvi     a,TILEPRESS
        jc      IsAPlate
        mvi     a,TILEPRESSLOW
        jz      IsAPlate
        mvi     a,TILEEMPTY
IsAPlate:
        call    SetsUnlessEye
        inr     b
        mov     a,b
        cpi     PRESSLEFT+PRESSWIDE
        jc      NextOfRow
        call    SmokeHere
        call    SmokeHere
        mvi     a,SND12
        ret
; Column B, row C becomes A, unless the eye is there.
SetsUnlessEye:
        mov     d,a
        mov     a,b
        cpi     10
        jnz     IsNoEye
        mov     a,c
        cpi     7
        rz
IsNoEye:
        mov     a,d
        push    b
        call    SetTile
        call    PeekKeys
        pop     b
        ret

; BOA 500. What he has sent goes.
PressIsBeaten:
        lxi     h,MyBits
        mov     a,m
        ori     UNTOUCHED+BUSY
        mov     m,a
        mvi     a,1
        sta     MyLife
        sta     MyXM             ; the next row that goes
        mvi     a,4
        call    ToAct
        call    StoreMe
        lhld    Slot
        push    h
        mvi     c,KIND325
        call    AllGo
        mvi     c,KIND330
        call    AllGo
        pop     h
        shld    Slot
        jmp     LoadMe
; Row after row of him goes, from above, until only the lowest is left.
PressBreaks:
        call    SmokeHere
        mvi     c,15
        call    TicksGo
        rc
        lxi     h,MyXM
        mov     c,m
        inr     m
        mov     a,c
        cpi     7
        jz      PiecesFall
        mvi     b,PRESSLEFT
NextGoes:
        mvi     a,TILEEMPTY
        call    SetsUnlessEye
        inr     b
        mov     a,b
        cpi     PRESSLEFT+PRESSWIDE
        jc      NextGoes
        mvi     a,SND12
        ret
PiecesFall:
        mvi     b,PRESSLEFT
NextPieceOfHim:
        push    b
        mvi     c,7
        mvi     a,TILEEMPTY
        call    SetsUnlessEye
        call    StoreMe
        pop     b
        push    b
        mov     a,b
        cpi     10
        jz      IsTheEye
        add     a
        mov     h,a
        mvi     l,0
        shld    MyX
        lxi     d,$100           ; which says that it is one
        mvi     b,KIND1322
        call    SendStored
IsTheEye:
        pop     b
        inr     b
        mov     a,b
        cpi     PRESSLEFT+PRESSWIDE
        jc      NextPieceOfHim
        xra     a
        sta     MyXM
        sta     MyCount
        mvi     a,5
        jmp     ToAct
FLOORAT .eq     26               ; half tiles: there he meets the floor of the hall, and breaks it
PressFallsDown:
        lda     MyAct
        sui     5
        call    ShowPicture
        lda     MyYM
        adi     10
        jm      PressGains
        cpi     TOPFALL
        jc      PressGains
        mvi     a,TOPFALL
PressGains:
        sta     MyYM
        call    Drift
        lda     MyCount
        ora     a
        jnz     PressIsThrough
        call    Touches
        mvi     a,127
        cc      HarmHim
        lda     MyY+1
        cpi     FLOORAT
        rc
        sta     MyCount
        mvi     a,-26&$ff
        sta     MyYM
        lda     MyAct
        cpi     5
        rnz
        call    SmokeHere
        call    SmokeHere
        mvi     a,SND12
        lxi     b,7*256+14
FloorBreaks:
        push    b
        call    OpensInHall
        call    PeekKeys
        pop     b
        inr     b
        mov     a,b
        cpi     14
        jc      FloorBreaks
        ret
PressIsThrough:
        lda     MyY+1
        cpi     17*2
        rc
        jmp     RemoveMe

; Lightning. It gathers for 50 ticks, and then strikes down to the floor: six things one below the other, of which those with a speed are no more than its lower parts.
ActLightning:
        lda     MyYM
        ora     a
        jnz     Strikes
        call    IsHarmless
        lda     FrameCount
        ani     1
        call    ShowPicture
        lda     MyTimer
        ora     a
        mvi     a,SND29
        mvi     c,51
        call    TicksGo
        rc
        mvi     a,SND101
        mvi     b,5
NextBelow:
        push    b
        call    StoreMe
        pop     b
        push    b
        mov     a,b
        add     a
        lxi     h,MyY+1
        add     m
        mov     m,a
        lxi     d,$100
        mvi     b,KIND325
        call    SendStored
        pop     b
        dcr     b
        jnz     NextBelow
        call    DoesHarm
        mvi     a,1
        sta     MyYM
        xra     a
        sta     MyTimer
Strikes:
        lda     FrameCount
        ani     1
        adi     2
        call    ShowPicture
        mvi     c,12
        call    TicksGo
        rc
        lda     MyY+1
        cpi     13*2
        cnc     SmokeHere
        jmp     RemoveMe
