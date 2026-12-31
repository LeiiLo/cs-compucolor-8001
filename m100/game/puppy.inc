; Jenka's puppy, by Curly's bed, and her dogs: it looks at him from 96 pixels on, and wags its tail from 64.
ActPuppy:
        mvi     b,96
        lxi     d,32*256+16
        push    d
        call    HeIsNear
        cc      FaceHim
        pop     d
        mvi     b,64
        call    HeIsNear
        mvi     a,0
        jnc     ShowPicture
        jmp     TakesTurns
