; The end of a chapter is no end of the game: it asks for the first tape of the next chapter, too, as its other parts do for theirs. TapeText and
; TapeLine, what is said then and what BASIC finds among the keys that wait, are at the end of area.inc.
        .do     CHAPTER=2        ; has no room for a second page
        .el
OnPUT:
        lxi     h,TapeText+TAPEPLACE-TapeFile
        shld    TextAt
        ret
        .fi
        .do     RIVER
OnESC:
        call    OnEND
        jmp     ShowTitle
        .fi
        .do     CHAPTER=5        ; it is in the file behind the program, see MovesTape in main.asm
        .el
        .in     game/ontape.inc
        .fi
