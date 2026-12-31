; The Machine Gun, from chapter 4 on. He can have it for the Polar Star. Then it is in that one's place wherever that is asked for, and
; Rounds says so: it is the shots that are left and 1, or 0 without it. Its shots are like those of the Polar Star, but fly 20 steps, drift
; a little, which their SHOTSPARK keeps until it is a spark, and harm twice as much.
FULLROUNDS .eq  101
FLIESFOR .eq    21
FIRESBY .eq     137              ; of 256 in a frame: one shot in 6 ticks
LOADSBY .eq     164              ; and one more in 5
LOADSFASTER .eq 154              ; with the Turbocharge one more in 2: one a frame and this many of 256

; A = 0 and Z unless it is in his hand.
HisMachine:
        lda     Armed
        ora     a
        jnz     NotHis
        lda     Rounds
        ora     a
        ret
NotHis:
        xra     a
        ret

; Every frame with it in his hand.
MachineTurns:
        lda     Hidden
        lxi     h,NoControl
        ora     m
        rnz
        lxi     h,GunTime
        lda     Keys
        ani     FIRE
        jnz     HoldsFire
        .do     MAZE
        mvi     a,FLAGITEM20
        call    Owns
        jz      LoadsSlowly
        mvi     a,LOADSFASTER
        add     m
        mov     m,a
        mvi     a,1
        aci     0
        mov     c,a
        lda     Rounds
        cpi     FULLROUNDS
        rnc
        add     c
        cpi     FULLROUNDS
        jc      SetRounds
        mvi     a,FULLROUNDS
        jmp     SetRounds
LoadsSlowly:
        .fi
        mvi     a,LOADSBY
        add     m
        mov     m,a
        rnc
        lda     Rounds
        cpi     FULLROUNDS
        rnc
        inr     a
SetRounds:
        sta     Rounds
        lda     Message
        ora     a
        rnz
        jmp     ShowRounds
HoldsFire:
        lda     Pressed
        ani     FIRE
        jz      FiresOn
        mvi     m,64             ; at once, and the next one 6 ticks later
        jmp     FiresNow
FiresOn:
        mvi     a,FIRESBY
        add     m
        mov     m,a
        rnc
FiresNow:
        lxi     h,STARSHOTS+MISSILES*SHOTSIZE+Shots
        lxi     d,SHOTSIZE
        mvi     b,BALLS          ; there is room for no more, and he does not throw balls now
FindRound:
        mov     a,m
        ora     a
        jz      FreeRound
        dad     d
        dcr     b
        jnz     FindRound
        ret
FreeRound:
        lda     Rounds
        dcr     a
        cpi     1
        mvi     a,SND37
        rc
        push    h
        lda     Rounds
        dcr     a
        call    SetRounds
        pop     h
        lda     GunLevel
        mov     c,a
        call    FreeShot         ; as the Polar Star does. Then HL = its SHOTSPARK, B = its way
        push    h
        call    Random
        mov     c,a
        ani     3
        mov     e,a
        mov     a,c
        ral
        mov     a,e
        aci     -2&$ff           ; -2 to 2, the ends half as often
        pop     h
        mov     m,a
        lxi     d,3-SHOTSPARK
        dad     d
        mov     a,b
        rrc
        mvi     a,48             ; it begins 6 pixels further ahead, or 2
        jnc     FurtherAhead
        mvi     a,16
FurtherAhead:
        call    HisWay
        call    AddSmall
        dcx     h
        dcx     h
        dcx     h
        mvi     m,FLIESFOR
; At level 3 it pushes him the other way if he shoots up or down.
        mov     a,b
        rrc
        rnc
        lda     GunLevel
        cpi     3
        rnz
        lhld    PlayerYM
        mov     a,b
        ani     2
        jnz     PushesUp
        inr     h
        jmp     IsPushed
PushesUp:
        mov     a,h
        ral
        jc      AlreadyRises
        ora     a                ; half of how he falls
        mov     a,h
        rar
        mov     h,a
        mov     a,l
        rar
        mov     l,a
AlreadyRises:
        dcr     h                ; and 1 pixel a tick up, until that makes 2
        dcr     h
        mov     a,h
        xri     $80
        cpi     $7c
        jnc     IsPushed
        adi     2
        cpi     $7c
        rc                       ; he rises faster than that by himself
        lxi     h,-$400
IsPushed:
        shld    PlayerYM
        ret

        .do     SANDY
; The Polar Star for it.
OnTAM:
        mvi     a,FLAGARMS4
        call    SetFlag
        mvi     a,FULLROUNDS
        sta     Rounds
        lda     Armed
        lxi     h,GunLevel
        ora     a
        jz      TradesHere
        lxi     h,FireLevel
        dcr     a
        jz      TradesHere
        lxi     h,ShellLevel
TradesHere:
        mvi     m,1
        inx     h
        mvi     m,0              ; its energy
        jmp     StatusChanged
        .fi

ShowRounds:
        lda     Rounds
        dcr     a
        lxi     h,MostRounds
        jmp     ShowStock
MostRounds .db  FULLROUNDS-1
MachineText .az "Machine Gun, level "
RoundsText .az  "Shots"
