; What is seen of the map, and the pictures drawn over it.

AHEAD   .eq     20               ; the view shows this many pixels more in front of him
MOSTASIDE .eq   43               ; and this many at most, to keep him in it
SHAFTFROM .eq   39               ; the shaft of the Sanctuary begins in this row
LOOKFRAMES .eq  10               ; up or down held this long moves the view

; Follow the player. Look goes from side to side by 2 pixels a frame when he
; turns. In the fight with Balrog it goes to the middle between the two. The view moves up or down a whole tile at a time, at most one a frame,
; to keep him within some rows of it.
UpdateCamera:
        call    FindEye
        .do     DEPTHS           ; the Heavy Press's hall is wider than the view: it stays between the two
        lhld    Watched
        mov     a,h
        ora     l
        jz      NoPress
        lhld    EyeX
        shld    RivalX
        lhld    SelfX
        shld    EyeX
        lhld    SelfY
        shld    EyeY
NoPress:
        .fi
        lxi     b,AHEAD*256+2    ; B = where Look goes, C = how far in a frame
        lda     Facing
        ora     a
        jz      LooksRight
        mvi     b,-AHEAD&$ff
LooksRight:
        .do     RIVER            ; where a current drives him he sees further that way
        lda     Slopes
        ani     FLOWSLEFT
        jz      NotToLeft
        mvi     b,-RUSHES&$ff
NotToLeft:
        lda     Slopes
        ani     FLOWSRIGHT
        jz      NotToRight
        mvi     b,RUSHES
NotToRight:
        .fi
        lda     RivalX+1
        ora     a
        jz      NoRival
        lhld    SelfX
        xchg
        lhld    RivalX
        call    Subtract
        dad     h
        mov     a,h              ; half of that, in pixels
        lxi     b,MOSTASIDE*256+4
        ora     a
        jm      RivalAtLeft
        cmp     b
        jnc     NoRival
        mov     b,a
        jmp     NoRival
RivalAtLeft:
        mvi     b,-MOSTASIDE&$ff
        cmp     b
        jc      NoRival
        mov     b,a
NoRival:
        .do     CHAPTER>1
        .do     CHAPTER=4+DEPTHS
        lda     Hidden
        ora     a
        .el
        lda     Watched+1        ; whom it follows is in its middle, as is he when he cannot be seen
        lxi     h,Hidden
        ora     m
        .fi
        jz      LooksThere
        mvi     b,0
LooksThere:
        .fi
        lxi     h,Look
        mov     a,b
        sub     m
        jm      LookLeft
        cmp     c
        jc      LookDone
        mov     a,c
        jmp     LookDone
LookLeft:
        add     c
        jp      LooksLess
        xra     a
LooksLess:
        sub     c
LookDone:
        add     m
        mov     m,a
        .do     CHAPTER=6
        call    AcrossCamera
        .el
        call    ViewAcross
        .fi

        lxi     h,LookTime
        lda     Keys
        mov     b,a
        ani     UP+DOWN
        jz      LookAhead
        mov     a,m
        cpi     LOOKFRAMES
        jnc     LookAway
        inr     m
LookAhead:
        lda     Keys
        ani     UP+DOWN
        jnz     KeepLook
        mov     m,a
KeepLook:
        .do     DESCENT          ; down the shaft he sees what he falls towards
        lda     EyeY+1
        cpi     SHAFTFROM*2
        lxi     d,1*256+2
        jnc     KeepRows
        .fi
        lxi     d,2*256+5        ; D to E are the rows he may be in
        lda     Touching
        ani     STANDING
        .do     RIVER
        jz      SwimsFree
        mvi     d,3
        jmp     KeepRows
SwimsFree:
        lda     Slopes
        ani     FLOWSUP+FLOWSDOWN
        jz      KeepRows
        mvi     d,4
        ani     FLOWSUP
        jnz     KeepRows
        lxi     d,2*256+3
        .el
        jz      KeepRows
        mvi     d,3
        .fi
        .do     FALLING+DEPTHS   ; there he sees what comes down on him
        .do     FALLING
        lda     BlocksIn
        .el
        lda     Watched+1        ; the Heavy Press
        .fi
        ora     a
        jz      KeepRows
        .do     FALLING
        lxi     d,5*256+6
        .el
        lxi     d,6*256+6        ; what can be hurt of it is seven rows above the floor
        .fi
        .fi
        jmp     KeepRows
LookAway:
        lxi     d,6*256+6
        mov     a,b
        ani     UP
        jnz     KeepRows
        lxi     d,1*256+1
KeepRows:
        .do     ORB              ; half way to the ball, so that he is in it too
        lda     Watched+1
        ora     a
        jz      KeepHim
        lxi     d,3*256+4
KeepHim:
        .fi
        lda     EyeY+1
        rar                      ; its tile. Carry is clear
        lxi     h,CameraY
        sub     m
        jm      ViewUp
        cmp     d
        jc      ViewUp
        cmp     e
        rz
        rc
        lda     MapHeight
        sui     8
        cmp     m
        rz
        inr     m
        ret
ViewUp:
        .do     DEEP
        lda     MapTop
        cmp     m
        rnc
        .el
        mov     a,m
        ora     a
        rz
        .fi
        dcr     m
        ret

; EyeX and EyeY = where Quote is, or the thing that is Watched.
FindEye:
        .do     CHAPTER=4        ; nobody else is watched there
        lhld    SelfY
        shld    EyeY
        lhld    SelfX
        shld    EyeX
        ora     a
        ret
        .el
        lhld    Watched
        mov     a,h
        ora     l
        lxi     d,THINGX
        dad     d
        jnz     SeeThing
        lxi     h,SelfX
SeeThing:
        mov     e,m
        inx     h
        mov     d,m
        inx     h
        mov     a,m
        inx     h
        mov     h,m
        mov     l,a
        shld    EyeY
        xchg
        shld    EyeX
        ora     a
        ret
        .fi

; Go straight to the player, for a new stage.
JumpCamera:
        call    FindEye
        xra     a
        sta     Look
        sta     LookTime
        sta     RivalX+1
        .do     DEEP
        sta     Ticks            ; to load a room is no time that is to be made up for
        .fi
        .do     CHAPTER=2+RUIN
        sta     LiftY+1
        .fi
        lda     EyeY+1
        rar
        sui     4
        jnc     NotAtTop
        xra     a
NotAtTop:
        .do     DEEP
        lxi     h,MapTop
        cmp     m
        jnc     BelowFirst
        mov     a,m
BelowFirst:
        .fi
        mov     b,a
        lda     MapHeight
        sui     8
        cmp     b
        jc      AtBottom
        mov     a,b
AtBottom:
        sta     CameraY

; CameraX = his middle in the middle, plus Look, as far as the map goes.
AcrossCamera:
        lhld    EyeX
        call    ToPixels
        lda     Look
        sui     48-4
        mov     e,a
        ral
        sbb     a
        mov     d,a
        dad     d
ClampCamera:
        mov     a,h
        ora     a
        jp      NotAtLeft
        lxi     h,0
NotAtLeft:
        xchg
        .do     HASPIECES
        lda     MapLeft
        mov     l,a
        mvi     h,0
        dad     h
        dad     h
        dad     h
        dad     h
        call    AtMostHL         ; DE is the larger one then
        .fi
        lda     MapWidth
        sui     12
        mov     l,a
        mvi     h,0
        dad     h
        dad     h
        dad     h                ; the furthest right it goes
        call    AtMostHL
        .do     FIELDS           ; nor beyond the last column that this piece has
        xchg
        lda     MapEnds
        sui     5
        mov     l,a
        mvi     h,0
        dad     h
        dad     h
        dad     h
        dad     h
        call    AtMostHL
        .fi
        shld    CameraX
        .do     CHAPTER=6
        .el
        shld    ViewX
        .fi
; A quake moves it by a pixel in every other frame.
        lda     Shake
        ora     a
        rz
        dcr     a
        sta     Shake
        rar
        rnc
        mov     a,h
        ora     l
        rz
        dcx     h
        shld    CameraX
        ret

; HL = the smaller of HL and DE.
AtMostHL:
        mov     a,e
        sub     l
        mov     a,d
        sbb     h
        rnc
        xchg
        ret

; Quote's pictures, in the order tools/art.py gives them.
STANDS  .eq     0                ; then two steps
LOOKSUP .eq     3                ; then two steps
LOOKSDOWN .eq   6
BACKTURNED .eq  7

DrawPlayer:
        call    TintQuote
        lda     Hidden
        ora     a
        rnz
        lda     SafeTime
        rrc
        rc
        lda     Touching
        ani     STANDING
        lda     Keys
        mov     b,a
        jz      Jumping
        lda     Inspecting
        ora     a
        mvi     c,BACKTURNED
        jnz     HavePicture
        mov     a,b
        ani     LEFT+RIGHT
        lxi     h,WalkTime
        jnz     Walking
        mvi     m,0
        mvi     c,STANDS
        jmp     MaybeUp
Walking:
        mov     a,m              ; six frames: a step, together, the other step, together
        inr     m
        cpi     5
        .do     CHAPTER=2        ; the next piece of the map is loaded over WalkTime: whatever is there then, he walks on
        jc      WalkOn
        mvi     m,0
        mvi     a,5
        .el
        jnz     WalkOn
        mvi     m,0
        .fi
WalkOn:
        mov     e,a
        mvi     d,0
        lxi     h,WalkPictures
        dad     d
        mov     c,m
MaybeUp:
        mov     a,b
        ani     UP
        jz      HavePicture
        mov     a,c
        adi     LOOKSUP
        mov     c,a
        jmp     HavePicture
Jumping:
        mvi     c,LOOKSUP+1
        mov     a,b
        ani     UP
        jnz     HavePicture
        mvi     c,LOOKSDOWN
        mov     a,b
        ani     DOWN
        jnz     HavePicture
        mvi     c,STANDS+2
        lda     PlayerYM+1
        ora     a
        jm      HavePicture
        dcr     c
HavePicture:
        .do     MASKED+PIGNONS           ; with the Mimiga Mask there are eight others
        push    b
        mvi     a,FLAGITEM24
        call    TestFlag
        pop     b
        mov     a,c
        jz      ShowsHisFace
        adi     8
ShowsHisFace:
        mov     l,a
        .el
        mov     l,c
        .fi
        mvi     h,0
        dad     h
        dad     h
        dad     h
        lxi     d,PlayerPictures
        dad     d
        push    h
        lda     Facing
        ora     a
        jz      FacesHisWay
        mvi     a,MIRRORED
FacesHisWay:
        sta     Mirror
        lhld    SelfY
        call    ToPixels
        mov     b,h
        mov     c,l
        lhld    SelfX
        call    ToPixels
        .do     SANDY
        lda     FLAG274/8+Flags
        ani     CARRIEDBIT
        jz      NobodyWithHim
; Jenka's puppy sits on his back: 4 pixels of the original's behind him and 10 above.
        push    h
        push    b
        lda     Mirror
        push    psw
        ora     a
        lxi     d,2
        jnz     BehindHim
        lxi     d,-2
BehindHim:
        dad     d
        xchg
        lxi     h,-5
        dad     b
        mov     b,h
        mov     c,l
        lxi     h,PUPPY-1*8+ThingPictures
        call    DrawSprite
        pop     psw
        sta     Mirror
        pop     b
        pop     h
NobodyWithHim:
        .fi
        xchg
        pop     h
        jmp     DrawSprite

WalkPictures:
        .db     1,1,0,2,2,0

; Draw the 8x8 picture at HL with its corner at pixel DE across and BC down the
; map, turned round if Mirror is MIRRORED. Its pixels are set, and those right next to
; them cleared. Pictures show what is right of him.
MIRRORED .eq    8
READY   .eq     $40              ; Mirror for columns that need no more copying
MOSTKEPT .eq    12               ; columns
KEPTSTART .eq   $e0
WHOLE   .eq     $80              ; and for half a big picture, with or without MIRRORED
BROAD   .eq     $20              ; and of more than MOSTKEPT columns
        .do     WEST+HASPIECES       ; a Kulala, or a Night Spirit
MOSTWIDE .eq    24
        .el
        .do     SANDY            ; and a Sandcroc
MOSTWIDE .eq    24
        .el
        .do     RIVER            ; and Ironhead
MOSTWIDE .eq    32
        .el
MOSTWIDE .eq    20
        .fi
        .fi
        .fi
        .do     CHAPTER>4
        .do     BIGGEST>MOSTWIDE
        .er     F,"A big picture is wider than WideUpper"
        .fi
        .fi
WIDESIZE .eq    2*MOSTWIDE+7
DrawSprite:
        push    h
        lhld    CameraX          ; L = place across the view + 7
        mov     a,e
        sub     l
        mov     e,a
        mov     a,d
        sbb     h
        mov     d,a
        lxi     h,7
        dad     d
        mov     a,h
        ora     a
        jnz     NotSeen
        mov     a,l
        cpi     96+7
        jnc     NotSeen
        sta     SpriteAcross
        lda     CameraY          ; L = place down the view + 8
        mov     l,a
        mvi     h,0
        dad     h
        dad     h
        dad     h
        mov     a,c
        sub     l
        mov     c,a
        mov     a,b
        sbb     h
        mov     b,a
        lxi     h,8
        dad     b
        mov     a,h
        ora     a
        jnz     NotSeen
        mov     a,l
        cpi     64+8
        jnc     NotSeen
        ora     a
        jz      NotSeen
        mov     c,a              ; C = place down + 8
        call    Tint

; Turning a picture takes longer than drawing it, and most look as in the last frame. So
; Kept has the last of them: 16 times 32 bytes, or 8 from part B on, each the address of a picture and its turned
; columns. Its place there tells the lines it is down in a page, and MIRRORED.
        pop     h
        .do     EAST
        lxi     d,WideUpper+3    ; only DrawClipped has READY, and says that this is no kept picture
        .el
        lxi     d,Turned
        .fi
        lda     Mirror
        cpi     READY
        jz      TurnIt
        mov     b,a
        mov     a,c
        ani     7
        ora     b
        mov     b,a
        ani     BROAD
        jnz     AWideOne
        .do     CHAPTER>3
        mov     a,b
        rrc
        lxi     d,Turned
        jc      TurnIt           ; only things are kept, and they are at every second line
        mov     e,a
        mov     a,l              ; its place depends on all three: few get in each other's way
        rrc
        rrc
        rrc
        add     e
        rrc
        rrc
        rrc
        mvi     d,/Kept
        .el
        mov     a,l              ; its place depends on all three: few get in each other's way
        rrc
        rrc
        rrc
        add     b
        ani     15
        rrc
        rrc
        rrc
        mov     e,a
        ani     1
        adi     /Kept
        mov     d,a
        mov     a,e
        .fi
        ani     KEPTSTART
        mov     e,a
        ldax    d
        cmp     l
        jnz     NotKept
        inr     e
        ldax    d
        cmp     h
        jnz     NotKept
        inr     e
        call    UseColumns
        jmp     HaveTurned
NotKept:
        mov     a,e
        ani     KEPTSTART
        mov     e,a
        mov     a,l
        stax    d
        inr     e
        mov     a,h
        stax    d
        inr     e
        jmp     TurnIt
; WideAt has the last wide one like it: its lines and MIRRORED, its address, its columns.
AWideOne:
        push    b
        xchg
        lhld    WideAt
        mov     c,h
        mov     a,b
        cmp     m
        mov     m,a
        jz      SameLines
        mvi     c,0
SameLines:
        inx     h
        mov     a,e
        cmp     m
        mov     m,a
        jz      SameLow
        mvi     c,0
SameLow:
        inx     h
        mov     a,d
        cmp     m
        mov     m,a
        jz      SameHigh
        mvi     c,0
SameHigh:
        inx     h
        mov     a,c
        pop     b
        xchg
        ora     a
        jz      TurnIt
        call    UseColumns
        jmp     HaveTurned
TurnIt:
        call    UseColumns
        push    d
        lda     Mirror
        cpi     READY
        jz      HaveColumns

; Copy the picture between two empty columns on each side.
        push    b
        jnc     CopyBig
        ora     a
        mvi     a,$23            ; INX H
        jz      PictureWay
        lxi     d,7
        dad     d
        mvi     a,$2b            ; DCX H
PictureWay:
        sta     PictureStep
        lxi     d,Padded+2
        mvi     b,8
CopyPicture:
        mov     a,m
        stax    d
        inx     d
PictureStep:
        inx     h
        dcr     b
        jnz     CopyPicture
        lxi     h,Padded
HaveCopy:
        pop     b
HaveColumns:
        shld    TurnFrom+1

; Turn each column, and its clear edge, round by the lines it is down in a page.
; Afterwards the first page needs the upper bits and the second page the lower.
        mov     a,c
        ani     7
        push    b
        mov     b,a
        mvi     a,TURNEDEND-TURNEDFULL
        sub     b
        push    psw
        adi     #TurnEdge
        mov     l,a
        mvi     a,/TurnEdge
        aci     0
        mov     h,a
        shld    EnterEdge+1
        pop     psw
        adi     #TurnColumn
        mov     l,a
        mvi     a,/TurnColumn
        aci     0
        mov     h,a
        shld    EnterColumn+1
        pop     h                ; the lines
        pop     d
        push    h
TurnFrom:
        lxi     h,Padded
TurnNext:
        mov     a,m
        inx     h
        mov     b,m
        inx     h
        ora     m
        dcx     h
        ora     b
        mov     c,a
        mov     a,b
        add     a
        ora     c
        mov     c,a
        mov     a,b
        ora     a
        rar
        ora     c
        cma
EnterEdge:
        jmp     TurnEdge
TURNEDFULL:
TurnEdge:
        rlc
        rlc
        rlc
        rlc
        rlc
        rlc
        rlc
TURNEDEND:
        stax    d
        inx     d
        mov     a,b
EnterColumn:
        jmp     TurnColumn
TurnColumn:
        rlc
        rlc
        rlc
        rlc
        rlc
        rlc
        rlc
        stax    d
        inx     d
        mov     a,e
TurnUntil:
        cpi     #Turned+20
        jnz     TurnNext
        pop     b

HaveTurned:
        mov     a,c              ; C = $ff shifted down by the same lines
        ani     7
        mov     e,a
        mvi     d,0
        lxi     h,LowerLines
        dad     d
        mov     a,c
        mov     c,m
        rrc
        rrc
        rrc
        ani     $0f              ; page + 1
        push    psw
        mov     l,a              ; HL = Frame + (page + 1) * 104 - 104 + across - 1
        add     a
        add     l
        mov     l,a              ; 3
        add     a
        add     a                ; 12
        mov     h,a
        pop     psw
        push    psw
        add     h                ; 13
        mov     l,a
        mvi     h,0
        dad     h
        dad     h
        dad     h
        lda     SpriteAcross
        mov     e,a
        mvi     d,0
        dad     d
DrawAt:
        lxi     d,Frame-STRIDE-8
        dad     d
        pop     psw
        push    psw
        .do     CHAPTER=6
        dcr     a
UpperPages:
        cpi     8                ; Buries has fewer
        push    h
        cc      DrawPage
        .el
        ora     a
        push    h
        cnz     DrawPage
        .fi
        pop     h
        pop     psw
LowerPages:
        cpi     8
        rnc
        lxi     d,STRIDE
        dad     d
        mov     a,c
        cma
        mov     c,a
        ora     a
        rz                       ; it fits in one page

; Draw the lines in C of the columns in Turned at HL, two in each turn.
DrawPage:
        mov     a,c
        cma
        mov     b,a
DrawFrom:
        lxi     d,Turned
        .do     ORB              ; what is big is at whole pages
        ora     a
        jz      DrawsAll
        .fi
DrawColumn:
        ldax    d
        ora     b
        ana     m
        mov     m,a
        inx     d
        ldax    d
        ana     c
        ora     m
        mov     m,a
        inx     d
DrawStep:
        inx     h
        ldax    d
        ora     b
        ana     m
        mov     m,a
        inx     d
        ldax    d
        ana     c
        ora     m
        mov     m,a
        inx     d
DrawStep2:
        inx     h
        mov     a,e
DrawUntil:
        cpi     #Turned+20
        jnz     DrawColumn
        ret
        .do     ORB
DrawsAll:
        lda     DrawUntil+1
        mov     c,a
AllColumns:
        ldax    d
        ana     m
        mov     b,a
        inx     d
        ldax    d
        ora     b
        mov     m,a
        inx     d
        inx     h
        ldax    d
        ana     m
        mov     b,a
        inx     d
        ldax    d
        ora     b
        mov     m,a
        inx     d
        inx     h
        mov     a,e
        cmp     c
        jnz     AllColumns
        mvi     c,$ff
        ret
        .fi
NotSeen:
        pop     h
        ret
LowerLines:
        .db     $ff,$fe,$fc,$f8,$f0,$e0,$c0,$80
; The turned columns are, or go, at DE.
UseColumns:
        xchg
        shld    DrawFrom+1
        xchg
        mov     a,e
ColumnBytes:
        adi     20               ; for a big picture there are more
        sta     TurnUntil+1
        sta     DrawUntil+1
        ret
