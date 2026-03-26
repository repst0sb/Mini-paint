proc Mouse.Show
     mov        ax, $0000
     int        33h

     mov        ax, $0007
     mov        cx, 0
     mov        dx, 320
     int        33h

     mov        ax, $0008
     mov        cx, 0
     mov        dx, 200
     int        33h

     ret
endp

proc Mouse.GetCoordinates
     mov        ax, $0003
     int        33h
     xor        ax, ax
     cmp        [wMouse_X], cx
     jne        @F
     cmp        [wMouse_Y], dx
     jne        @F
     mov        ax, 1

@@:
     mov        [wMouse_X], cx
     mov        [wMouse_Y], dx

     ret
endp

proc Mouse.DrawPixel
     push       cs
     pop        es

     mov        ax, $000C
     mov        cx, $0006
     mov        dx, Mouse.Hold
     int        33h

     ret

endp

Mouse.Hold:
     xor        [cs:wMouseHold], TRUE
     mov        ax, [cs:wMouse_X]
     mov        [cs:wMouse_PrevX], ax
     mov        ax, [cs:wMouse_Y]
     mov        [cs:wMouse_PrevY], ax
.EndProc:
     retf

proc Mouse.DrawPointer uses bx
     mov        ax, [wMouse_Y]
     xor        dx, dx
     mul        [ScreenWidth]
     mov        dx, [wMouse_X]
     add        ax, dx
     mov        di, ax
     mov        ax, $00

     mov        al, $00

.Pointer:
     stdcall    DrawPixel, [wMouse_X], [wMouse_Y]

     mov        al, $00

;     add        di, [ScreenWidth]

     mov        cx, 2
     rep  stosb
     sub        di, 2
     add        di, [ScreenWidth]

     stosb
     mov        al, $0F
     stosb
     mov        al, $00
     stosb
     sub        di, 3
     add        di, [ScreenWidth]

     stosb
     mov        al, $0f
     mov        cx, 2
     rep stosb
     mov        al, $00
     stosb
     sub        di, 4
     add        di, [ScreenWidth]

     stosb
     mov        al, $0f
     mov        cx, 3
     rep stosb
     mov        al, $00
     stosb
     sub        di, 5
     add        di, [ScreenWidth]

     stosb
     mov        al, $0f
     mov        cx, 4
     rep stosb
     mov        al, $00
     stosb
     sub        di, 6
     add        di, [ScreenWidth]

     stosb
     mov        al, $0f
     mov        cx, 5
     rep stosb
     mov        al, $00
     stosb
     sub        di, 7
     add        di, [ScreenWidth]

     stosb
     mov        al, $0f
     mov        cx, 6
     rep stosb
     mov        al, $00
     stosb
     sub        di, 8
     add        di, [ScreenWidth]

     stosb
     mov        al, $0f
     mov        cx, 3
     rep stosb
     mov        al, $00
     mov        cx, 4
     rep stosb
     sub        di, 8
     add        di, [ScreenWidth]

     stosb
     mov        al, $0f
     mov        cx, 2
     rep stosb
     mov        al, $00
     stosb
     sub        di, 4
     add        di, [ScreenWidth]

     stosb
     mov        al, $0f
     stosb
     mov        al, $00
     stosb
     sub        di, 3
     add        di, [ScreenWidth]

     mov        cx, 2
     rep  stosb

;     call       DrawPixel

     ret
endp