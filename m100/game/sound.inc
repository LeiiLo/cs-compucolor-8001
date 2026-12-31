; The 8001 has only a bell, so the sounds of the Model 100 are left out.
        .do     CHAPTER=1
SND2     .eq     1
SND3     .eq     2
SND23    .eq     3
SND30    .eq     4
SND28    .eq     5
SND15    .eq     6
SND32    .eq     7
SND56    .eq     8
SND14    .eq     9
SND12    .eq     10
SND1     .eq     11
SND5     .eq     12
SND18    .eq     13
SND70    .eq     14
SND71    .eq     15
SND72    .eq     16
SND50    .eq     17
SND51    .eq     18
SND52    .eq     19
SND34    .eq     20
SND106   .eq     21
SND29    .eq     22
SND21    .eq     23
SND45    .eq     24
SND11    .eq     25
SND22    .eq     26
SND20    .eq     27
SND27    .eq     28
SND16    .eq     29
SND25    .eq     30
SND26    .eq     31
SND17    .eq     32
        .el
SND2    .eq     1
SND3    .eq     2
SND23   .eq     3
SND37   .eq     4
SND30   .eq     5
SND31   .eq     6
SND28   .eq     7
        .do     RUIN+FIELDS
SND39   .eq     37
        .el
SND39   .eq     8
        .fi
SND15   .eq     9
SND4    .eq     10
SND32   .eq     11
SND56   .eq     12
        .do     OUTER
SND42   .eq     26
        .el
SND42   .eq     13
        .fi
SND14   .eq     14
SND12   .eq     15
SND1    .eq     16
SND5    .eq     17
SND18   .eq     18
SND70   .eq     19
SND71   .eq     20
SND72   .eq     21
SND50   .eq     22
SND51   .eq     23
SND52   .eq     24
SND44   .eq     25
SND43   .eq     26
SND21   .eq     27
SND34   .eq     28
SND11   .eq     29
SND22   .eq     30
SND20   .eq     31
SND27   .eq     32
SND16   .eq     33
SND25   .eq     34
SND26   .eq     35
SND17   .eq     36
SND113  .eq     SND4             ; the Booster
SND105  .eq     37               ; from chapter 4 on
        .do     VILLAGE
SND106  .eq     SND105           ; the gravekeeper
        .fi
        .do     OUTER
SND59   .eq     8                ; the Spur loads, as 59 to 61. These are heard nowhere else in this part
SND62   .eq     13               ; and its beams, as 62 to 64
SND65   .eq     SND21            ; it is full
        .fi
        .do     HASBLADE
SND29   .eq     38
SND101  .eq     SND44            ; lightning strikes
        .fi
        .do     RUIN
SND33   .eq     39               ; flames
SND35   .eq     SND44            ; a flash
        .fi
        .do     FALLING
SND35   .eq     SND44            ; the island bursts
        .fi
        .do     DEPTHS+BALLOS+ORB    ; the nearest that there are
SND54   .eq     SND51            ; a Mesa falls
SND117  .eq     SND32            ; Curly shoots
        .fi
        .do     BALLOS+ORB
SND103  .eq     SND29            ; where lightning will strike
        .fi
        .do     ORB
SND35   .eq     SND44            ; he bursts
        .fi
        .do     UNDEAD           ; the nearest that there are
SND33   .eq     SND34            ; Misery's bolts
SND35   .eq     SND44            ; the Core bursts
SND103  .eq     SND29            ; Misery calls something
SND109  .eq     SND34            ; Sue strikes
SND115  .eq     SND22            ; the Core opens
SND116  .eq     SND65            ; and will throw its great balls
        .fi
        .fi
TIMER   .eq     $b8              ; what the 81C55 should do
TIMERLOW .eq    $bc              ; the timer's count, 14 bits
TIMERHIGH .eq   $bd              ; and how it runs
STOPTIMER .eq   $43
RUNTIMER .eq    $c3
SQUARE  .eq     $40
CLOCKBACK .eq   $6e83            ; in the ROM: sets the timer for the serial port again
HISS    .eq     $8000
