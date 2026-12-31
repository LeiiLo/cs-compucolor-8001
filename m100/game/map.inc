; Maps are stored as 2x2-tile blocks. Unpacked, MapCells holds the block numbers
; row by row, and Blocks four 256-byte tables with each block's top left, top
; right, bottom left and bottom right tile.

; Load the map of stage A and its record from StageTable.
LoadStage:
        call    StageColors
        sta     Stage
        mov     l,a              ; HL = StageTable + 11 * A
        mvi     h,0
        mov     d,h
        mov     e,l
        .do     FIELDS
        dad     h                ; 16
        dad     h
        dad     h
        dad     h
        .el
        .do     CLIFF
        dad     h                ; 14
        dad     d
        dad     h
        dad     d
        dad     h
        .el
        .do     EAST
        dad     h                ; 13
        dad     d
        dad     h
        dad     h
        dad     d
        .el
        dad     h
        dad     h
        dad     d
        dad     h
        dad     d
        .fi
        .fi
        .fi
        lxi     d,StageTable
        dad     d
        lxi     d,MapWidth
        mvi     b,STAGESIZE
        call    CopyBytes
        .do     CHAPTER<4
        lhld    StageMap
        lxi     d,MapCells
        call    Unpack           ; BC = end of the unpacked bytes

; The four tables came out end to end. Move each to its page, last byte first.
        mvi     d,BLOCKS/256+3
SpreadTable:
        lda     MapBlocks        ; 0 for 256
        mov     e,a
SpreadByte:
        .do     CHAPTER=1
        dcr     e
        dcx     b
        ldax    b
        stax    d
        mov     a,e
        ora     a
        .el
        dcx     b
        ldax    b
        dcr     e
        stax    d
        .fi
        jnz     SpreadByte
        dcr     d
        mov     a,d
        cpi     BLOCKS/256-1
        jnz     SpreadTable
        .fi

        .do     DEEP
; The strips of the zone are all as deep as it is, so a part of it skips in each column what is above its first row and below its
; last. For those, the record has that row and 1 in the place of the 0.
        lxi     h,MapBlocks
        mov     c,m
        mvi     m,0
        mov     a,c
        ani     $fe
        sta     MapTop
        mov     b,a
        add     a                ; four bytes for two rows
        sta     SkipAbove+1
        lda     MapHeight
        mov     e,a
        sub     b
        inr     a
        rar                      ; there is no carry
        sta     BlocksDown+1
        mov     a,c
        rar
        sbb     a
        mov     c,a
        mvi     a,ALLROWS
        sub     e
        add     a
        ana     c
        sta     SkipBelow+1
        .fi
; The address of each row of blocks: low bytes, and high bytes a page further.
        .do     FIELDS
        lhld    MapLeft          ; how much of its first chunk is not on it, to the left and above
        mov     a,l
        sta     SkipLeft+1
        mov     a,h
        sta     SkipTop+1
        .fi
        .do     HASPIECES
        lxi     h,MapBlocks      ; the record has the first block there
        mov     c,m
        mvi     m,0
        lda     MapAcross
        mov     e,a
        mvi     d,0
        lxi     h,MapLeft
        mov     m,c
        add     c
        dcr     a
        inx     h
        mov     m,a
        mvi     a,#MapCells      ; as if a row began with block 0
        sub     c
        mov     l,a
        mvi     a,/MapCells
        sbi     0
        mov     h,a
        lxi     b,RowLow
        .el
        lda     MapWidth
        inr     a
        ora     a
        rar
        mov     e,a
        mvi     d,0
        sta     MapAcross
        lxi     b,RowLow
        lxi     h,MapCells
        .fi
NextRowAddress:
        mov     a,l
        stax    b
        inr     b
        mov     a,h
        stax    b
        dcr     b
        .do     DEEP             ; those above the first are like that
        lda     MapTop
        ora     a
        rar
        adi     #RowLow-1
        cmp     c
        jnc     AboveFirst
        .fi
        dad     d
AboveFirst:
        inr     c
        mov     a,c
        .do     CHAPTER=1
        cpi     #RowLow+30
        jnz     NextRowAddress
        jmp     ForgetAround
        .el
        cpi     #RowLow+MOSTROWS
        jnz     NextRowAddress

        .do     CHAPTER=2
; Some rooms have the map of another, but for one tile.
        lxi     h,TwinTiles
        mvi     e,TWINCOUNT
IsTwin:
        lda     Stage
        cmp     m
        inx     h
        mov     b,m
        inx     h
        mov     c,m
        inx     h
        mov     a,m
        inx     h
        jz      SetTile
        dcr     e
        jnz     IsTwin
        .fi

        .do     CHAPTER>3
; The map itself: strips next to one another, which it can share with another room. Each is how many blocks
; it is across, and packed, the four tiles of every block, column by column. That is less than numbered blocks take.
; So number them here, from 1 on. Kept helps to find each again: in the page is the number of a block at or
; after the sum of its tiles. That sum is one for which no two blocks are taken for each other if just their
; second and third tiles are compared. The exporter makes sure of it. For part C and the Sand Zone none was found, so there it is three, and a shorter sum.
NumbersAt .eq   WITHHER+RIVER*-$100+BLOCKS-$500 ; that page of Kept. No number in it is an address of a picture
        call    ClearKept
        .do     FIELDS
; Here it is chunks, and those of a wide room are four beside one another. Each is packed by itself, the four tiles of its blocks row by row. A piece takes
; what it needs of those that it is on.
        lda     MapHeight
        inr     a
        ora     a
        rar
        sta     RowsWanted+1
        lhld    StageMap
        lxi     d,MapCells
NextChunks:
        push    h
        push    d
        shld    ChunkAt+1
SkipTop:
        mvi     a,0
        mov     b,a
        mvi     a,CHUNKHIGH
        sub     b
        mov     b,a
RowsWanted:
        mvi     a,0
        cmp     b
        jnc     AllItsRows
        mov     b,a
AllItsRows:
        sub     b
        sta     RowsWanted+1
        mov     a,b
        sta     ChunkRows+1
        lda     MapAcross
        mov     c,a              ; blocks across that are still to do
SkipLeft:
        mvi     b,0
NextChunk:
        push    d
        push    b
ChunkAt:
        lxi     h,0
        mov     e,m
        inx     h
        mov     d,m
        inx     h
        shld    ChunkAt+1
        xchg
        .do     CAVERN+THRONE           ; that takes up to 40 ms
        push    h
        call    PeekKeys
        pop     h
        .fi
        lxi     d,Frame
        call    Unpack
        pop     b
        lda     MapWidth
        inr     a
        ora     a
        rar
        cpi     CHUNKWIDE
        jc      KnowWide
        mvi     a,CHUNKWIDE
KnowWide:
        mov     e,a
        sub     b
        cmp     c
        jc      KnowMany
        mov     a,c
KnowMany:
        mov     d,a              ; so many blocks of each of its rows
        sta     ChunkAcross+1
        mov     a,c
        sub     d
        mov     c,a
        mov     a,e
        sub     d
        add     a
        add     a
        sta     PastChunk+1
        lda     MapAcross
        sub     d
        sta     PastRow+1
        mov     a,b
        push    b
        add     a
        add     a
        mov     c,a
        mvi     b,0
        lxi     h,Frame
        dad     b
        mov     a,e
        add     a
        add     a
        mov     e,a
        mov     d,b
        lda     SkipTop+1
        inr     a
SkipRow:
        dcr     a
        jz      SkippedRows
        dad     d
        jmp     SkipRow
SkippedRows:
        pop     b
        pop     d
        push    d
        push    b
ChunkRows:
        mvi     b,0
NextRowAcross:
        push    b
        push    d
        push    h
        call    PeekKeys
        pop     h
        pop     d
ChunkAcross:
        mvi     a,0
        jmp     NextDown
        .el
        .do     CLIFF
; Here it is bands, one above the other, since the pieces of the Outer Wall are. Each is how many blocks it is high, its first
; block, how many more it has in a row, and packed, their tiles row by row. What is before a row's first block is like that, and what is behind its last like that.
        lda     MapHeight
        inr     a
        ora     a
        rar
        mov     b,a              ; the rows that are still to do
        lhld    StageMap
        lxi     d,MapCells
UnpackBand:
        mov     c,m
        inx     h
        mov     a,b
        sub     c
        mov     b,a
        lda     MapEnds
        sub     m
        sta     BandAt+1
        inx     h
        mov     a,m
        sta     BandWide+1
        inx     h
        push    d
        push    b
        lxi     d,Frame
        call    Unpack
        shld    StageMap         ; where the next one begins
        pop     b
        pop     d                ; the place of its first block in MapCells
        lxi     h,Frame
NextRowAcross:
        push    b
        push    d
        push    h
        call    PeekKeys
        pop     h
        pop     d
        lda     MapAcross
        jmp     NextDown
        .el
        lda     MapAcross
        sta     OneDown+1
        lhld    StageMap
        lxi     d,MapCells
UnpackStrip:
        mov     c,m
        inx     h
        push    d
        push    b
        lxi     d,Frame
        call    Unpack
        shld    StageMap         ; where the next one begins
        pop     b
        pop     d                ; the place of its first block in MapCells
        lxi     h,Frame
NextColumnDown:
        push    b
        push    d
        push    h
        call    PeekKeys
        pop     h
        pop     d
        push    d
        .do     DEEP
SkipAbove:
        lxi     b,0
        dad     b
BlocksDown:
        mvi     a,0
        .el
        lda     MapHeight
        inr     a
        ora     a
        rar
        .fi
        .fi
        .fi
NextDown:
        push    psw
        push    d
        mov     c,m
        inx     h
        mov     b,m
        inx     h
        mov     e,m
        inx     h
        mov     d,m
        inx     h
        push    h
        mov     a,c
        rlc
        .do     CHAPTER>6
        xra     b
        sub     e
        rlc
        add     d
        .el
        .do     CHAPTER=4
        rlc
        .fi
        add     b
        rlc
        sub     e
        .do     CHAPTER=4
        rlc
        .fi
        xra     d
        .fi
        mov     l,a
        mvi     h,/NumbersAt
IsItThis:
        mov     a,m
        ora     a
        jz      NewBlock
        push    h
        mov     l,a
        .do     RIVER+OUTER      ; so many that the other three are not enough
        mvi     h,/BLOCKS
        mov     a,m
        cmp     c
        jnz     IsNotThis
        inr     h
        .el
        mvi     h,BLOCKS/256+1
        .fi
        mov     a,m
        cmp     b
        jnz     IsNotThis
        inr     h
        mov     a,m
        cmp     e
        .do     CHAPTER>4
        jnz     IsNotThis
        inr     h
        mov     a,m
        cmp     d
        .fi
IsNotThis:
        mov     a,l
        pop     h
        jz      ThisBlock
        inr     l
        jmp     IsItThis
NewBlock:
        lda     MapBlocks        ; 0 in StageTable
        inr     a
        sta     MapBlocks
        mov     m,a
        mov     l,a
        mvi     h,/BLOCKS
        mov     m,c
        inr     h
        mov     m,b
        inr     h
        mov     m,e
        inr     h
        mov     m,d
ThisBlock:
        pop     b
        pop     h
        mov     m,a
        .do     FIELDS
        inx     h
        xchg
        mov     h,b
        mov     l,c
        pop     psw
        dcr     a
        jnz     NextDown
PastChunk:
        lxi     b,0
        dad     b
        xchg
PastRow:
        lxi     b,0
        dad     b
        xchg
        pop     b
        dcr     b
        jnz     NextRowAcross
        pop     b
        pop     h                ; where this chunk began in MapCells
        lda     ChunkAcross+1
        mov     e,a
        mvi     d,0
        dad     d
        xchg
        mvi     b,0
        mov     a,c
        ora     a
        jnz     NextChunk
        sta     SkipTop+1
        pop     h
        lda     MapAcross
        mov     e,a
        mvi     d,0
        lda     ChunkRows+1
NextRowsDown:
        dad     d
        dcr     a
        jnz     NextRowsDown
        xchg
        pop     h
        lxi     b,CHUNKSINROW+CHUNKSINROW
        dad     b
        lda     RowsWanted+1
        ora     a
        jnz     NextChunks
        .el
        .do     CLIFF
        inx     h
        xchg
        mov     h,b
        mov     l,c
        pop     psw
        dcr     a                ; so many are still to come in this row
        jz      RowIsDone
        mov     c,a
BandAt:
        mvi     a,0
        sub     c
BandWide:
        cpi     0
        mov     a,c
        jc      NextDown
        lxi     b,-4             ; before the first one or behind the last: once more the same
        dad     b
        jmp     NextDown
RowIsDone:
        pop     b
        dcr     c
        jnz     NextRowAcross
        ora     b
        lhld    StageMap
        jnz     UnpackBand
        .el
OneDown:
        lxi     d,0
        dad     d
        xchg
        mov     h,b
        mov     l,c
        pop     psw
        dcr     a
        jnz     NextDown
        pop     d
        .do     DEEP
SkipBelow:
        lxi     b,0
        dad     b
        .fi
        inx     d
        pop     b
        dcr     c
        jnz     NextColumnDown
        lda     MapAcross
        adi     #MapCells
        cmp     e
        lhld    StageMap
        jnz     UnpackStrip
        .fi
        .fi
        .do     NEST
        call    ClearKept
        jmp     OpenShafts
        .fi
ClearKept:
        lxi     h,NumbersAt
        lxi     b,256
        call    ClearBytes
        .fi
        jmp     ForgetAround
        .fi

; HL = where the tile at column B, row C is kept, or carry if that is off the
; map. BC is kept.
FindTile:
        lxi     h,MapWidth
        mov     a,b
        cmp     m
        cmc
        rc
        inx     h
        mov     a,c
        cmp     m
        cmc
        rc
        ora     a
        rar
        adi     #RowLow
        mov     l,a
        mvi     h,/RowLow
        mov     e,m
        inr     h
        mov     d,m
        mov     a,b
        ora     a
        rar
        .do     CLIFF
        lxi     h,MapEnds
        cmp     m
        jc      IsKept
        mov     a,m
IsKept:
        .fi
        .do     FIELDS           ; beside a piece all is as at its edge
        lxi     h,MapEnds
        cmp     m
        jc      NotBeyond
        mov     a,m
NotBeyond:
        dcx     h                ; MapLeft
        cmp     m
        jnc     NotBefore
        mov     a,m
NotBefore:
        .fi
        mov     l,a
        mvi     h,0
        dad     d
        mov     l,m              ; the block
        mov     a,c
        ani     1
        add     a
        mov     h,a
        mov     a,b
        ani     1
        ora     h
        adi     BLOCKS/256
        mov     h,a
        ora     a                ; no carry
        ret

; A = the tile at column B, row C, 0 off the map.
TileAt:
        call    FindTile
        mvi     a,0
        rc
        mov     a,m
        ret

; A = the attribute of the tile at column B, row C, 0 off the map. But below the nest there is rock, and beside its pieces it does no harm.
AttrAt:
        .do     NEST
        call    FindTile
        mvi     a,SOLID
        rc
        mov     l,m
        mvi     h,0
        .el
        .do     CAVERN           ; over the shaft's first row there is rock: he can fly up to it
        mov     a,c
        inr     a
        mvi     a,SOLID
        rz
        .fi
        call    TileAt
        mvi     h,0
        mov     l,a
        .fi
        lxi     d,TileAttributes
        dad     d
        mov     a,m
        ret

; Make the tile at column B, row C tile A. It must be on the map, and one that
; the exporter gave a block of its own.
        .do     CHAPTER<6
SetTile:
        push    psw
        call    FindTile
        pop     psw
        mov     m,a
        .el
; There are hundreds of star blocks in the Sand Zone, too many for that. So put together what the block will be
; under the first number that is free, and give the cell the lowest number that has the same four tiles. It may be this one.
SetTile:
        push    psw
        call    FindTile
        mov     a,b
        rar                      ; FindTile leaves no carry
        add     e
        mov     e,a
        mov     a,d
        aci     0
        mov     d,a
        push    d                ; the cell
        mov     c,h
        mov     d,l
        lda     MapBlocks
        inr     a
        mov     e,a
        mvi     h,/BLOCKS
CopyTile:
        mov     l,d
        mov     a,m
        mov     l,e
        mov     m,a
        inr     h
        mov     a,h
        cpi     BLOCKS/256+4
        jnz     CopyTile
        mov     h,c
        pop     b
        pop     psw
        mov     m,a
        mvi     d,0
NextNumber:
        inr     d
        mvi     h,/BLOCKS
IsAlike:
        mov     l,e
        mov     a,m
        mov     l,d
        cmp     m
        jnz     NextNumber
        inr     h
        mov     a,h
        cpi     BLOCKS/256+4
        jnz     IsAlike
        mov     a,d
        stax    b
        cmp     e
        jnz     ForgetAround
        sta     MapBlocks
        .fi
ForgetAround:
        mvi     a,$ff
        sta     AroundX
        ret

; Draw the part of the map at CameraX (pixels) and CameraY (tiles) in Frame.
; Rows go top to bottom, each 13 or 14 whole tiles from up to 7 pixels left of
; the view. What sticks out goes in the spare columns, or is drawn over.
PaintMap:
        lhld    CameraX
        mov     a,l
        ani     7
        mov     c,a
        mvi     a,#Frame
        sub     c
        mov     e,a
        mvi     a,/Frame
        sbi     0
        mov     d,a              ; DE = where the first tile goes
        dad     h                ; H = CameraX / 8
        dad     h
        dad     h
        dad     h
        dad     h
        mov     a,h
        ora     a
        rar
        mov     c,a              ; block column, and in carry which half
        lxi     h,PaintLeft
        jnc     PaintFrom
        lxi     h,PaintRight
PaintFrom:
        shld    PaintEntry+1
        .do     CLIFF
        lda     MapEnds          ; where that ends all are alike
        sui     6
        cmp     c
        jnc     PaintsKept
        mov     c,a
PaintsKept:
        .fi
        lda     CameraY
        mov     b,a              ; tile row
        push    d
        ora     a
        rar
        adi     #RowLow
        mov     l,a
        mvi     h,/RowLow
        mov     e,m
        inr     h
        mov     d,m
        mov     l,c
        mvi     h,0
        dad     d
        pop     d                ; HL = the first block
        mvi     a,8
PaintRow:
        sta     RowsLeft
        call    PeekSafe
        push    h
        push    b
        push    d
        mov     a,b              ; which two tables this row uses
        ani     1
        add     a
        adi     BLOCKS/256
        sta     PaintLeft+3
        inr     a
        sta     PaintRight+3
        mov     b,h
        mov     c,l
        mvi     a,7
        sta     PairsLeft
PaintEntry:
        jmp     PaintLeft        ; or PaintRight

; Draw one half of the block at BC. The picture of tile n is at LOAD + 8n.
HALF    .ma
        ldax    b
        mov     l,a
        mvi     h,0              ; set for each row
        mov     a,m
        .do     BRISK+ORB
        cpi     BLANKTILE
        jz      PaintNothing
        .fi
        adi     #LOAD/8
        mov     l,a
        mvi     h,/LOAD/8
        dad     h
        dad     h
        dad     h
        mov     a,m
        stax    d
        inr     l
        inx     d
        mov     a,m
        stax    d
        inr     l
        inx     d
        mov     a,m
        stax    d
        inr     l
        inx     d
        mov     a,m
        stax    d
        inr     l
        inx     d
        mov     a,m
        stax    d
        inr     l
        inx     d
        mov     a,m
        stax    d
        inr     l
        inx     d
        mov     a,m
        stax    d
        inr     l
        inx     d
        mov     a,m
        stax    d
        inx     d
        .em

PaintLeft:
        >HALF
PaintRight:
        >HALF
PaintedBoth:
        inx     b
        lxi     h,PairsLeft
        dcr     m
        jnz     PaintLeft

        pop     h                ; next row of the frame
        lxi     d,STRIDE
        dad     d
        xchg
        pop     b
        pop     h
        inr     b
        mov     a,b
        rar
        jc      SameBlocks       ; odd: the lower half of the same blocks
        lda     MapAcross
        add     l
        mov     l,a
        jnc     SameBlocks
        inr     h
SameBlocks:
        lda     RowsLeft
        dcr     a
        jnz     PaintRow
        ret

        .do     BRISK+ORB        ; half of what is seen is empty, or more
BLANKTILE .eq   1
PaintNothing:
        xra     a
        stax    d
        inx     d
        stax    d
        inx     d
        stax    d
        inx     d
        stax    d
        inx     d
        stax    d
        inx     d
        stax    d
        inx     d
        stax    d
        inx     d
        stax    d
        inx     d
        mov     a,h              ; which half was it? That of the left one is odd
        rrc
        jnc     PaintedBoth
        jmp     PaintRight
        .fi

; Unpack ZX0 version 2 data from HL to DE. BC ends one past the last byte.
; From z88dk's dzx0_standard.asm: decoder by Ivan Gorodetsky, based on the Z80
; one by Einar Saukas. See docs/THIRD-PARTY.md.
Unpack:
        mov     b,d
        mov     c,e
        lxi     d,$ffff          ; the last offset starts as -1
        push    d
        inx     d
        mvi     a,$80
UnpackLiterals:
        call    ReadLength
        call    CopyRun
        add     a
        jc      NewOffset
        call    ReadLength
CopyBack:
        xthl                     ; keep the source, take the offset
        push    h
        dad     b
        call    CopyRun
        pop     h
        xthl
        add     a
        jnc     UnpackLiterals
NewOffset:
        pop     d
        mvi     e,$fe
        call    ReadBits
        inr     e
        rz                       ; the end
        mov     d,e
        push    b
        mov     b,a
        mov     a,d
        rar
        mov     d,a
        mov     a,m
        rar
        mov     e,a
        mov     a,b
        pop     b
        inx     h
        push    d
        lxi     d,1
        cnc     MoreBits
        inx     d
        jmp     CopyBack

ReadLength:
        inr     e
ReadBits:
        add     a
        jnz     HaveBit
        mov     a,m
        inx     h
        ral
HaveBit:
        rc
MoreBits:
        xchg
        dad     h
        xchg
        add     a
        jnc     ReadBits
        inr     e
        jmp     ReadBits

; Copy DE bytes from HL to BC. DE ends as 0.
CopyRun:
        push    psw
        dcx     d
        inr     d
        inr     e
CopyByte:
        mov     a,m
        inx     h
        stax    b
        inx     b
        dcr     e
        jnz     CopyByte
        dcr     d
        jnz     CopyByte
        pop     psw
        ret
