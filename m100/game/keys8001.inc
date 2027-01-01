; The keyboard and the ticks of the Compucolor 8001, by way of its TMS 5501.
;
; The keyboard gives a byte when a key goes down and raises the chip's sense line; bit 7 of the chip's
; output answers it. Bit 6 is the bell, on the same connector (manual: J2, "OUT 6A Bell"), of one pitch;
; the BEL character sounds it for 150 ms. The pin's name has no minus sign, unlike the answer's, so it
; is taken to ring while the pin is high: while a 0 is written, the outputs being the complement. Nothing says when a key is let go, and no two can be down. So an arrow starts a
; walk and the same arrow ends it.
;
; Where all this comes from: ISC's schematic of the 8001's CPU board (drawing 100105-1, its PROM
; table) has this TMS 5501 at ports 0 to 15, and shows the keyboard's connector J2 on it, the strobe
; on the sense line, and output bit 7 also picking which half of input lines 4 to 7 is read. The
; manuals have the pin names and the code table. None of it has been tried on a real 8001.
IOBASE  .eq     $00
TMSIN   .eq     IOBASE+1         ; read the input port
TMSWHICH .eq    IOBASE+2         ; read which interrupt, as an RST
TMSSTAT .eq     IOBASE+3         ; bit 5: one is waiting
TMSCMD  .eq     IOBASE+4         ; bit 0: reset
TMSOUT  .eq     IOBASE+7         ; the port's outputs are the complement
QUIET   .eq     $40              ; what is written while the bell is still
IS5     .eq     CHAPTER=5        ; 3C and 4A are without it, for room
IS6     .eq     CHAPTER=6
NOBELL  .eq     IS5+IS6
RINGFOR .eq     10               ; ticks: 150 ms
TMSMASK .eq     IOBASE+8
TMSTIMER4 .eq   IOBASE+12        ; counts down in steps of 64 microseconds
; Four of the Model 100's ticks are 15.6 ms. While the game waits for a frame to end it asks all the
; time; while it works, some milliseconds pass before it notices, so the timer is set shorter.
FOURWAIT .eq    244              ; 15.6 ms
FOURTICKS .eq   208              ; 13.3 ms
SENSOR  .eq     $d7              ; RST 2
TIMER4  .eq     $f7              ; RST 6
; What arrives is not ASCII but the keyboard's own lines: bits 0 to 3 the key, 4 Control, 5 Shift, 6
; the ASCII code's 16 and 7 its 64 (manual: connector J2, and the code set of appendix A-2, on which an
; owner noted the values read).
CODELEFT  .eq   $da              ; the arrows, as Control Z, Y, \ and J
CODERIGHT .eq   $d9
CODEUP  .eq     $dc
CODEDOWN .eq    $9a
CODESPACE .eq   $40              ; it comes as $60, and the Shift bit is taken off
CODEA   .eq     $81
CODEC   .eq     $83
CODEM   .eq     $8d
CODEP   .eq     $c0
CODES   .eq     $c3
CODEV   .eq     $c6
CODEX   .eq     $c8
CODEZ   .eq     $ca
LONGJUMP .eq    10               ; so many frames a jump key holds the jump
SHORTJUMP .eq   2

; Make the chip and the screen ours. Interrupts stay off: the ticks are asked for.
TakeOver:
        di
        mvi     a,1
        out     TMSCMD
        mvi     a,$44            ; the sensor and timer 4
        out     TMSMASK
        mvi     a,QUIET
        out     TMSOUT           ; while bit 7 of this is 0, Control, Shift and the high bits are read
        .do     NOBELL
        .el
        sta     Idle
        .fi
        xra     a
        sta     Ticks
        sta     JumpLeft
        sta     LastKeys
        mvi     a,FOURTICKS
        out     TMSTIMER4
        call    ClearLCD
        call    RedrawPanel
        jmp     SendAgain

GiveBack:
        mvi     a,1
        out     TMSCMD
        ret

; At the start of a frame: Pressed is what was typed since the last, and Keys that and what is
; held: the walk, looking up, and a jump for a while. LastKeys is the walk and the look.
ScanKeys:
        call    PeekKeys
        lxi     h,Caught
        mov     a,m
        mvi     m,0
        sta     Pressed
        mov     b,a
        .do     CHAPTER>1
        lxi     h,ChangeCaught
        mov     a,m
        mvi     m,0
        sta     ChangesNow
        .fi
        lda     LastKeys
        ora     b
        mov     b,a
        lda     JumpLeft
        ora     a
        jz      SetKeys
        dcr     a
        sta     JumpLeft
        mov     a,b
        ori     JUMP
        mov     b,a
SetKeys:
        mov     a,b
        sta     Keys
        ret

; Take what the chip has: called often, since a tick that is not taken in time is lost, and the
; game then runs slow.
PeekInWait:
        mvi     a,FOURWAIT
        jmp     PeekFor
; The same, keeping every register: for the middle of long loops.
PeekSafe:
        push    psw
        push    b
        push    d
        push    h
        call    PeekKeys
        pop     h
        pop     d
        pop     b
        pop     psw
        ret
PeekKeys:
        mvi     a,FOURTICKS
PeekFor:
        sta     Reload+1
PeekAgain:
        in      TMSSTAT
        ani     $20
        rz
        in      TMSWHICH
        cpi     TIMER4
        jz      Ticked
        cpi     SENSOR
        rnz
        in      TMSIN
        mov     b,a
        .do     NOBELL
        mvi     a,$80+QUIET      ; answer
        out     TMSOUT
        mvi     a,QUIET
        out     TMSOUT
        .el
        lda     Idle             ; answer, and leave the bell as it is
        ori     $80
        out     TMSOUT
        ani     $7f
        out     TMSOUT
        .fi
        call    OneKey
        jmp     PeekAgain
Ticked:
        .do     NOBELL
        .el
        push    h
        lxi     h,RingLeft
        dcr     m
        cz      Hush             ; also every 256 ticks after, which does no harm
        pop     h
        .fi
        lda     Ticks
        adi     4
        sta     Ticks
Reload: mvi     a,FOURTICKS
        out     TMSTIMER4
        jmp     PeekAgain

; Ring the bell: for when he is hurt, and when a weapon gains a level. All registers are kept.
        .do     NOBELL           ; 3C and 4A have no room for it, nor for the calls of it
        .el
Ring:
        push    psw
        mvi     a,RINGFOR
        sta     RingLeft
        xra     a
        sta     Idle
        out     TMSOUT
        pop     psw
        ret
Hush:
        mvi     a,QUIET
        sta     Idle
        out     TMSOUT
        ret
RingLeft .bs    1
Idle    .db     QUIET
        .fi

; Do what the key with code B does.
OneKey:
        mov     a,b
        ani     $df              ; with Shift or without
        mov     b,a
        .do     CHAPTER=6
        .el
        cpi     CODEV
        jz      NextView
        .fi
        lxi     h,KeyMap
FindKey:
        mov     a,m
        cpi     $ff
        rz
        inx     h
        cmp     b
        mov     c,m              ; the bit of Keys
        inx     h
        mov     d,m              ; and how long a jump
        inx     h
        jnz     FindKey
        mov     a,c
        ora     a
        jz      NoBit
        lxi     h,Caught
        ora     m
        mov     m,a
        mov     a,d
        ora     a
        jz      NoJump
        sta     JumpLeft
NoJump:
        lxi     h,LastKeys
        mov     a,c
        cpi     LEFT
        jz      Walk
        cpi     RIGHT
        jz      Walk
        cpi     UP
        jz      ToggleUp
        cpi     DOWN
        rnz
        mov     a,m              ; he looks up no more
        ani     $ff-UP
        mov     m,a
        ret
Walk:
        mov     a,m
        ana     c
        jnz     StopWalk
        mov     a,m
        ani     $ff-LEFT-RIGHT
        ora     c
        mov     m,a
        ret
StopWalk:
        mov     a,m
        ani     $ff-LEFT-RIGHT
        mov     m,a
        ret
ToggleUp:
        mov     a,m
        xri     UP
        mov     m,a
        ret
; No bit of Keys: stand still, or, with a number where the jump is, change the weapon.
NoBit:
        ora     d
        jz      StopAll
        .do     CHAPTER>1
        lxi     h,ChangeCaught
        ora     m
        mov     m,a
        .fi
        ret
StopAll:
        sta     LastKeys         ; A is 0
        ret

; Code, bit of Keys (0: stand still), frames of jump.
KeyMap:
        .db     CODELEFT,LEFT,0
        .db     CODERIGHT,RIGHT,0
        .db     CODEUP,UP,0
        .db     CODEDOWN,DOWN,0
        .db     CODEZ,JUMP,LONGJUMP
        .db     CODEC,JUMP,SHORTJUMP
        .db     CODEX,FIRE,0
        .db     CODEP,PAUSE,0
        .db     CODEM,MAP,0
        .db     CODESPACE,0,0
        .db     CODEA,0,1        ; the weapon before
        .db     CODES,0,2        ; and the next
        .db     $ff

JumpLeft .bs    1
