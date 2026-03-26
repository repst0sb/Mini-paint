proc SaveToFile uses ds bx es
     push       cs
     pop        ds

     stdcall    GetFileName
?     mov        ah, $3C
     xor        cx, cx
     mov        dx, FileName
     int        21h

     mov        bx, ax

     mov        ah, $40
     mov        cx, sizeof.BitmapHeader
     mov        dx, BMPHEADER
     int        21h

     mov        ah, $40
     mov        cx, sizeof.DibHeader
     mov        dx, DIBHEADER
     int        21h

     push cs
     pop es
     stdcall    ReadPalette, Palette

     mov        ah, $40
     mov        cx, 256*3
     mov        dx, Palette
     int        21h

     mov        ax, cs
     add        ax, 1000h
     mov        ds, ax

     mov        dx, 320*200
     mov        cx, 200

.Loop:
     push       cx
     mov        cx, 320
     sub        dx, cx
     mov        ah, $40
     int        21h
     pop        cx
     loop       .Loop

     mov        ah, $3e
     int        21h

     ret
endp

proc ReadPalette uses di,\
     ofsPalette

     mov        di, [ofsPalette]
     add        di, 256*3 - 1
     mov        cx, 256
     pushf
     std

.ReadLoop:
     mov        dx, $3C7
     mov        al, cl
     dec        al
     out        dx, al
     mov        dx, $3C9
     insb
     shl        byte[di+1], 2
     insb
     shl        byte[di+1], 2
     insb
     shl        byte[di+1], 2
     loop       .ReadLoop

     popf
     ret
endp

proc GetFileName
     mov        ah, $2C
     int        21h
     movzx      ax, ch
     stdcall    NumToStr, Hours, ax
     movzx      cx, cl
     stdcall    NumToStr, Min, cx

     ret
endp

proc NumToStr uses bx di,\
     str, num

     mov        ax, [num]
     mov        bx, 2
     mov        di, [str]
     mov        dl, 10
.Cycle:
     dec        bx
     div        dl
     add        ah, '0'
     mov        [di+bx], ah
     xor        ah, ah
     test       bx, bx
     jnz        .Cycle

     ret
endp


