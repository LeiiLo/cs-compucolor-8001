; Where the tables lie from chapter 3 on: in what the blocks leave of their four pages, as in chapter 2.
; But the map of the village is twice as large as any other. Nothing is big there or can be shot, so what
; those need is where only the village has blocks and cells. LoadStage unpacks tiles over WideUpper, and
; they are no address of a picture, so nothing takes that for one.
RowLow  .eq     BLOCKS+MOSTBLOCKS
RowHigh .eq     RowLow+$100
Word    .eq     RowHigh+MOSTROWS
        .do     DIVIDED-RUIN
Origins .eq     RowLow+$200
        .fi
Padded  .eq     RowLow+$300
Turned  .eq     Padded+12
STARSAROUND .eq 12*8             ; blocks around him in which SharedStars looks
        .do     CHAPTER=4
        .el
PACKEDFROM .eq  0                ; there is no frog, but the assembler looks at each condition
PACKEDSIZE .eq  0
        .fi
        .do     OUTER
        .el
TARGETCELLS .eq 0                ; as with PACKEDFROM
        .fi
        .do     CHAPTER=3
Targets .eq     BLOCKS+$300+TARGETBLOCKS
BigRow  .eq     MapCells+BIGCELLS
        .el
; In the east the largest maps are those with the creatures, but no map is as large as the village.
        .do     VILLAGE          ; this is the village, where nobody is left that can be shot, or is wide
Targets .eq     MapCells+TARGETCELLS
        .do     2*MOSTTHINGS+TARGETCELLS>MAPCELLSUSED
        .er     F,"Targets does not fit into the largest map"
        .fi
        .el
        .do     RIVER+HASPIECES
        .el
Targets .eq     PanelKept
        .fi
        .fi
        .do     CHAPTER<6        ; else it is in the second gap
BigRow  .eq     Targets+MOSTTHINGS+MOSTTHINGS
        .fi
        .fi
        .do     CHAPTER<6
WideUpper .eq   BigRow+WIDEST
        .el
        .do     VILLAGE          ; its first bytes are an address if there is a picture, and blocks are none of those
WideUpper .eq   MapCells+BIGCELLS
        .do     WIDESIZE+WIDESIZE+BIGCELLS>MAPCELLSUSED
        .er     F,"WideLower does not fit into the largest map"
        .fi
        .do     $101*MOSTBLOCKS>BigColumns
        .er     F,"Blocks could be the address of a wide picture"
        .fi
        .el
        .do     RIVER+HASPIECES
        .do     FIELDS
        .el
WideUpper .eq   PanelKept
        .fi
        .el
WideUpper .eq   Targets+MOSTTHINGS+MOSTTHINGS
        .fi
        .fi
        .fi
        .do     HASPIECES
        .do     WideUpper+WIDESIZE*CLIFF>Shots
        .er     F,"WideUpper is on the first gap"
        .fi
        .el
WideLower .eq   WideUpper+WIDESIZE
        .fi
        .do     MOSTBLOCKS+MOSTTHINGS>256
        .er     F,"There are more blocks than leave room for Origins"
        .fi
        .do     MOSTBLOCKS+MOSTROWS+WIDE>255
        .er     F,"There are more blocks than leave room for Word"
        .fi
        .do     CHAPTER=3
        .do     2*MOSTTHINGS+TARGETBLOCKS>MOSTBLOCKS
        .er     F,"Targets does not fit into the largest map"
        .fi
        .do     BIGCELLS+WIDEST+WIDESIZE+WIDESIZE>MAPCELLSUSED
        .er     F,"WideLower does not fit into the largest map"
        .fi
        .do     BIGCELLS+WIDEST+WIDESIZE+WIDESIZE>BIGUNPACKED
        .er     F,"WideLower keeps cells of the largest map"
        .fi
        .el
        .do     CHAPTER=4
; The frog's room is small: its pictures lie where only a larger map has cells.
FrogColumns .eq MapCells+PACKEDFROM
        .do     PACKEDFROM+PACKEDSIZE>MAPCELLSUSED
        .er     F,"The frog is on the tables"
        .fi
        .fi
        .do     VILLAGE
        .el
        .do     RIVER
        .do     WideLower+WIDESIZE>MapCells
        .er     F,"WideLower is on the map"
        .fi
StarsKept .eq   WideUpper        ; as below
        .el
        .do     HASPIECES
        .el
        .do     WideLower+WIDESIZE>Shots
        .er     F,"WideLower is on the first gap"
        .fi
        .do     CHAPTER=5
        .do     WideLower+WIDESIZE>Saved
        .er     F,"WideLower is on what a save keeps"
        .fi
        .fi
        .do     CHAPTER>5
; Which star blocks there are around him, while the next part of a room is loaded. It is where the last wide picture was turned. Each byte
; is 0 or at least $f0, so nobody takes it for the address of a wide picture that is ready.
StarsKept .eq   WideUpper
        .do     WideUpper+STARSAROUND>Shots
        .er     F,"The stars around him are on his shots"
        .fi
        .fi
        .fi
        .fi
        .fi
        .fi
        .do     FIRSTTAKEN+THINGSPLACED>256
        .er     F,"A thing's number is no byte"
        .fi
        .do     FIELDS-MANYTHINGS-ORB-FILM ; each has a second one, see seam.inc
        .do     FIRSTTAKEN+THINGSPLACED+THINGSPLACED>256
        .er     F,"A thing's second number is no byte"
        .fi
        .do     FLAGCOUNT>FIRSTTAKEN
        .er     F,"A flag has the number of a thing"
        .fi
        .fi
