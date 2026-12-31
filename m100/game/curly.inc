        .do     CHAPTER=6
; The people of part A, then Curly's fight and her Colons'.

; Whoever has something to do in a scene. 1: stands. 3: walks, by a pixel of the original's a tick. 5: the picture after those. 7: comes out of
; nothing. 10: walks up to him. 30: is thrown over, and lies there. 31 and 32 follow by themselves.
FADESIN .eq     20               ; frames
COMESTO .eq     20               ; pixels of the original
THROWNUP .eq    -51
THROWNFALL .eq  10
ActPerson:
        lda     MyAct
        cpi     3
        jc      StandsHere
        jz      PersonWalks
        cpi     7
        mvi     a,2
        jc      ShowPicture
        jz      OutOfNothing
        lda     MyAct
        cpi     30
        jc      ComesToHim
        jz      IsThrown
        cpi     32
        mvi     a,4
        jz      ShowPicture
        dcr     a
        call    ShowPicture
        mvi     c,THROWNFALL
        >FALLSTO
        rz
        mvi     a,32
        sta     MyAct
        ret
IsThrown:
        inr     a
        sta     MyAct
        mvi     a,-25&$ff        ; away from where it looks
        call    GoAhead
        mvi     a,THROWNUP&$ff
        sta     MyYM
        ret
OutOfNothing:
        mvi     a,FADESIN        ; so he is there and not there
        sta     MyShock
StandsStill:
        mvi     a,1
        sta     MyAct
StandsHere:
        xra     a
        jmp     ShowPicture
ComesToHim:
        call    FaceHim
        mvi     b,COMESTO
        lxi     d,32*256+32
        call    HeIsNear
        jc      StandsStill
PersonWalks:
        call    TakesTurns
        lda     FrameCount
        ani     1
        adi     25
        call    GoAhead
        jmp     Drift

; Curly waits, runs at him, slows down and takes aim, and shoots. In the original each of the first two lasts for 50 to 100 ticks, then
; 50 and 30. A missile that bursts puts her into her bubble, for 30. The Colons wait and run for up to 50 ticks each, jump until they are on
; the floor, and hit, fall and lie there. They all look at him as long as they wait, for nobody can tell that they do not.
AWAITS  .eq     10               ; acts
ARUNS   .eq     11
ALEAPS  .eq     12
AFALLS  .eq     20
ALIES   .eq     21
ABUBBLE .eq     14
HERFASTEST .eq  25               ; eighths of a pixel in a frame
HASTE   .eq     10
COLONFALL .eq   5
COLONJUMP .eq   -26
COLONLIFE .eq   200              ; never less than a missile takes
COLONHARM .eq   2
BULLETSPEED .eq 102              ; twice in a frame
BULLETHARM .eq  6
BACKBY  .eq     -6               ; 8 pixels while she shoots
ActCurly:
        call    ShowBoss
        lda     MyAct
        ora     a
        rz                       ; they talk
        lda     HasBurst
        ora     a
        jz      NoBurstNow
        lxi     h,ABUBBLE        ; its time begins
        shld    MyAct
        lxi     h,MyBits
        mov     a,m
        ori     UNHURT
        mov     m,a
        xra     a
        sta     MyXM
NoBurstNow:
        call    MovesMeAcross
        lda     MyAct
        sui     ARUNS
        mvi     b,31             ; frames
        jc      WaitsAWhile
        jz      RunsAWhile
        dcr     a
        jz      TakesAim
        dcr     a
        jz      ShootsAtHim
        mvi     a,3              ; the bubble
        call    ShowPicture

; Ten frames of it. Carry as long as it lasts, and A = the how manieth. Then Me begins anew.
LastsTen:
        mvi     b,10
        call    MyTime
        rc
BeginsAnew:
        call    Random
        ani     15
        mov     h,a
        mvi     l,AWAITS
        shld    MyAct
        lxi     h,MyBits
        mov     a,m
        ani     $ff-UNHURT-UNTOUCHED
        mov     m,a
        xra     a
        sta     MyXM
        ret

; For B frames, or up to 15 less.
WaitsAWhile:
        push    b
        call    FaceHim
        xra     a
        call    ShowPicture
        call    Random
        pop     b
        ani     15
        mov     c,a
; For B frames, and then the next begins with its frame C.
ForAWhile:
        call    MyTime
        rc
        lxi     h,MyAct
        inr     m
        inx     h
        mov     m,c
        ret
RunsAWhile:
        push    b
        call    TakesTurns
        lxi     b,HERFASTEST*256+HASTE
        call    HastenBy
        pop     b
        mvi     c,0
        jmp     ForAWhile

; She slides on for 8 pixels more.
TakesAim:
        lda     MyTimer
        add     a
        add     a
        cma
        adi     21
        jc      SlowsTo          ; 20, 16, 12...
        xra     a
SlowsTo:
        mov     b,a
        mvi     c,0
        call    HastenBy
        call    FaceHim
        xra     a
        call    ShowPicture
        lxi     b,16*256
        jmp     ForAWhile

; Five shots, each second frame. The original's are 8 in the same time.
ShootsAtHim:
        call    LastsTen
        rnc
        rar
        rnc
        lda     MyBits
        mov     c,a
        call    FaceHim
        lxi     h,MyBits
        mov     a,m
        mov     m,c              ; she does not turn
        xra     c
        jnz     HeIsBehind
        call    ShowPicture
        mvi     a,BULLETSPEED
        call    GoAhead
        call    Random           ; they spread a little
        ani     7
        sui     3
        mov     d,a
        lda     MyXM
        mov     e,a
        push    d
        mvi     a,BACKBY&$ff
        call    GoAhead
        call    StoreMe
        pop     d
        mov     a,e
        ral
        sbb     a
        ori     1
        lxi     h,MyX+1
        add     m
        mov     m,a
        mvi     a,128            ; 4 pixels lower: her own place is a whole tile
        sta     MyY
SendBullet:
        mvi     b,KIND123
        jmp     SendStored
HeIsBehind:
        mvi     a,2
        call    ShowPicture
        xra     a
        sta     MyXM
        call    StoreMe
        lxi     h,MyY+1
        dcr     m
        lxi     d,-BULLETSPEED*256
        jmp     SendBullet

ActBullet:
        lda     MyXM
        cpi     1
        sbb     a
        ani     1                ; up
        call    ShowPicture
        call    MoveMe
        ani     WALL+CEILING
        jnz     BulletBreaks
        call    Touches
        mvi     a,BULLETHARM
        cc      HarmHim
        call    MoveMe
        ani     WALL+CEILING
        rz
BulletBreaks:
        mvi     a,SND28
        jmp     RemoveMe

ActColon:
        lda     MyAct
        ora     a
        rz
        mvi     c,COLONFALL
        call    FallMe
        ani     FLOOR
        mov     c,a
        lxi     h,MyLife
        mov     a,m
        mvi     m,COLONLIFE
        cpi     COLONLIFE
        jnz     ColonIsHit
        lda     MyAct
        sui     ARUNS
        mvi     b,16             ; frames
        jc      WaitsAWhile
        jz      RunsAWhile
        dcr     a
        jz      ColonLeaps
        sui     AFALLS-ALEAPS
        jz      ColonFalls
        mvi     a,3
        call    ShowPicture
        mvi     b,125
        call    MyTime
        rc
        jmp     BeginsAnew
ColonLeaps:
        lxi     h,MyTimer
        mov     a,m
        mvi     m,1
        ora     a
        jz      LeapsUp
        mov     a,c
        ora     a
        jnz     BeginsAnew       ; it is on the floor
        call    Touches
        mvi     a,COLONHARM
        jc      HarmHim
        ret
ColonIsHit:
        lxi     h,AFALLS
        shld    MyAct
        lxi     h,MyBits
        mov     a,m
        ori     UNTOUCHED
        mov     m,a
        mvi     a,2
        call    ShowPicture
LeapsUp:
        mvi     a,COLONJUMP&$ff
        sta     MyYM
        ret
ColonFalls:
        mov     a,c
        ora     a
        rz
        xra     a
        sta     MyXM
        call    Random           ; for 94 to 125 frames
        ani     31
        mov     h,a
        mvi     l,ALIES
        shld    MyAct
        ret
        .fi
