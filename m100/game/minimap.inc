; The map of the room, which W shows once he has the Map System: a dot for each tile, the
; room in the middle of the view. The largest room is 60 by 60, but
; for the Egg Corridor. As in the original a few
; more rows appear in each frame, and he is a dot that blinks.
MAPROWS .eq     4
StartMap:
        mvi     a,FLAGITEM2
        call    TestFlag
        rz
        .do     FIELDS
        lda     MapLeft          ; no piece is wider than what it can show
        add     a
        mov     b,a
        lda     MapAcross
        add     a
        mov     e,a
        add     b
        mov     d,a
        mvi     a,96
        sub     e
        rar
        sub     b
        mov     c,a
        .el
        .do     CLIFF            ; B = the first column that is there, D = the one after the last that it shows, C = where column 0 would be
        lda     MapLeft
        add     a
        mov     b,a
        lda     MapWidth
        sub     b
        cpi     97
        jc      AllColumns
        mvi     a,96             ; there is no more of the lowest piece
AllColumns:
        mov     e,a
        add     b
        mov     d,a
        mvi     a,96
        sub     e
        rar
        sub     b
        mov     c,a
        .el
        .do     CHAPTER>1
; Of a wide one it shows 96 columns, with him in the middle as far as that goes.
        lxi     h,MapWidth
        lxi     b,0              ; B = the first column, C = where that is shown
        mvi     a,96
        sub     m
        jc      IsWide
        ora     a
        rar
        mov     c,a
        mov     d,m
        jmp     KnowColumns
IsWide:
        cma
        inr     a
        mov     d,a              ; the last it can begin with
        lda     TileX
        sui     48
        jc      FromTheLeft
        mov     b,a
        cmp     d
        jc      FromTheLeft
        mov     b,d
FromTheLeft:
        xra     a
        sub     b
        mov     c,a
        mvi     a,96
        add     b
        mov     d,a
KnowColumns:
        .fi
        .fi
        .fi
        .do     CHAPTER>1
        lxi     h,MapFrom
        mov     m,b
        inx     h
        mov     m,d
        inx     h
        mov     m,c
        .fi
        .do     DEEP
        .do     MAZE
        lxi     h,MapLast        ; none has more than 64 rows
        lda     MapHeight
        mov     m,a
        mov     b,a
        mvi     a,HIGH*8
        sub     b
        rar
        dcx     h
        mov     m,a
        .fi
        lda     MapTop
        inr     a
        .el
        .do     MAZE
; Of one with more than 64 rows it shows as many, with him in the middle as far as that goes.
        lda     MapHeight
        mov     e,a              ; the last row to draw
        mvi     b,0              ; and the first, from 0 on
        sui     HIGH*8+1
        jc      ItIsLow
        inr     a
        mov     d,a              ; the last it can begin with
        lda     TileY
        sui     HIGH*4
        jc      FromTheTop
        mov     b,a
        cmp     d
        jc      FromTheTop
        mov     b,d
FromTheTop:
        mvi     a,HIGH*8
        add     b
        mov     e,a
        xra     a
        sub     b
        jmp     KnowRows
ItIsLow:
        mvi     a,HIGH*8
        sub     e
        rar
KnowRows:
        lxi     h,MapDown
        mov     m,a
        inx     h
        mov     m,e
        mov     a,b
        inr     a
        .el
        mvi     a,1
        .fi
        .fi
        sta     MapRow
        lxi     h,Frame
        lxi     b,HIGH*STRIDE
        jmp     ClearBytes

; A frame of it. Any key goes back to the game.
ShowMap:
        call    MapColors
        lda     Pressed
        ora     a
        jnz     EndMap
        mvi     a,MAPROWS
MoreRows:
        push    psw
        lxi     h,MapRow
        .do     MAZE
        lda     MapLast
        .el
        lda     MapHeight
        .fi
        cmp     m
        cnc     DrawMapRow
        pop     psw
        dcr     a
        jnz     MoreRows
        lxi     h,Blink
        inr     m
        mov     a,m
        ani     3
        jnz     SendChanged
        lda     SelfX+1          ; half tiles, from the middle of the first
        inr     a
        ora     a
        rar
        mov     b,a
        lda     SelfY+1
        inr     a
        ora     a
        rar
        mov     c,a
        call    MapDot
        xra     m
        mov     m,a
        jmp     SendChanged
EndMap:
        xra     a
        sta     MapRow
        ret

; Draw row 1 and on, at HL, and count it.
DrawMapRow:
        mov     c,m
        inr     m
        dcr     c
        .do     CHAPTER=1
        mvi     b,0
        .el
        lda     MapFrom
        mov     b,a
        .fi
        call    MapDot
        sta     MapBit
NextDot:
        push    h
        call    AttrAt
        pop     h
        .do     RIVER
        ora     a
        jm      DotDone          ; a current
        .fi
        ani     $13              ; rock is $41 and $43. Of slopes, $50 to $57 and $70 to $77,
        jz      DotDone          ; the tiles that are mostly rock end in 0, 3, 4 and 7
        sui     $11
        cpi     2
        jc      DotDone
        lda     MapBit
        ora     m
        mov     m,a
DotDone:
        inx     h
        inr     b
        .do     CHAPTER=1
        lda     MapWidth
        .el
        lda     MapEnd
        .fi
        cmp     b
        jnz     NextDot
        ret

; HL = where in Frame the dot for the tile at column B, row C is, and A = its bit.
MapDot:
        .do     MAZE
        lda     MapDown
        .el
        lxi     h,MapHeight
        mvi     a,HIGH*8
        sub     m
        ora     a
        rar
        .fi
        add     c
        mov     e,a
        ani     7
        mov     d,a
        inr     d
        mvi     a,$80
DotBit:
        rlc
        dcr     d
        jnz     DotBit
        push    psw
        mov     a,e
        lxi     h,Frame
        lxi     d,STRIDE
DotLine:
        sui     8
        jc      DotAcross
        dad     d
        jmp     DotLine
DotAcross:
        .do     CHAPTER=1
        lda     MapWidth
        cma
        adi     96+1
        ora     a
        rar
        .el
        lda     MapShift
        .fi
        add     b
        mov     e,a
        mvi     d,0
        dad     d
        pop     psw
        ret
