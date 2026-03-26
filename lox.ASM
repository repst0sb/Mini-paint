     include    '..\..\include\win32a.inc'
     include    '..\..\include\macro\proc16.inc'

macro ? Params&
{
  local ..a
  ..a:
    Params
  display '0' + $ - ..a, ' byte(s)'
}

FALSE           = 0
TRUE            = 1
     org        100h

     include    'Units\Screen.h'
     include    'Units\Keyboard.h'
     include    'Units\Mouse.h'
     include    'Units\SaveToFile.h'

EntryPoint:
     stdcall    Screen.SetMode, $0013
     push       ax

     stdcall    Screen.Clear
     stdcall    Mouse.Show
     stdcall    Mouse.DrawPixel

.GameLoop:

     stdcall    Mouse.GetCoordinates
     test       ax, ax
     jnz        @F
     mov        [wInvalidate], TRUE

@@:
     cmp        [wMouseHold], TRUE
     jne        @F
     stdcall    DrawLine, [wMouse_PrevX],[wMouse_PrevY], [wMouse_X], [wMouse_Y]
     mov        ax, [wMouse_X]
     mov        [wMouse_PrevX], ax
     mov        ax, [wMouse_Y]
     mov        [wMouse_PrevY], ax

@@:
     cmp        [wInvalidate], TRUE
     jne        @F
     call       Invalidate

@@:

     mov        ah, $0b
     int        21h
     test       al, al
     jz         .GameLoop

     stdcall    Keyboard.ReadKey
     test       ax, ax
     jne        .GameLoop

     stdcall    Screen.SetMode
     ret

Invalidate:
     mov        ax, cs
     add        ax, 1000h
     mov        ds, ax
     push       ax
     add        ax, 1000h
     push       ax

     pop        es
     pop        ds

     mov        cx, 32000
     xor        si, si
     xor        di, di
     rep movsw

     call       DrawMousePointer

     mov        ax, cs
     add        ax, 2000h
     mov        ds, ax

     push       $A000
     pop        es

      mov        cx, 32000
     xor        si, si
     xor        di, di
     rep movsw

     push       cs
     pop        ds

     mov        [wInvalidate], FALSE
     ret

DrawMousePointer:
     push       es  ds

     mov        ax, cs
     mov        ds, ax
     add        ax, 2000h
     mov        es, ax

     stdcall    Mouse.DrawPointer

.EndProc:
     pop        ds  es
     ret

proc DrawPixel uses di ax dx,\
     x, y

     mov        cx, [nPixelSize]
     mov        ax, [y]
     sub        ax, cx
     mul        [ScreenWidth]
     mov        dx, [x]
     sub        dx, cx
     add        ax, dx
     mov        di, ax
     mov        ax, [wPixelColour]
     rep stosb

     mov        dx, [nPixelSize]
     dec        dx

.DrawSquare:
     mov        cx, [nPixelSize]
     add        di, [ScreenWidth]
     sub        di, [nPixelSize]
     rep stosb
     dec        dx
     test       dx, dx
     jnz        .DrawSquare

     ret
endp

proc DrawLine uses bx es ds,\
     x1, y1,\
     x2, y2

     locals
     sx         dw      1
     sy         dw      1
     endl

     mov        ax, cs
     mov        ds, ax
     add        ax, 1000h
     mov        es, ax

     mov        ax, [x2]
     sub        ax, [x1]
     jge        @F
     neg        ax
     neg        [sx]
; ax=dx
@@:
     mov        dx, [y2]
     sub        dx, [y1]
     jge        @F
     neg        dx
     neg        [sy]
; dx = dy
@@:
     stdcall    DrawPixel, [x1], [y1]
     mov        cx, ax
     or         cx, dx
     jz         .EndProc

.If:
     cmp        ax, dx
     jle        .Else
     mov        bx, dx; bx=d
     sal        bx, 1
     sub        bx, ax
     mov        si, [x1]; si=x
     add        si, [sx]
     mov        di, [y1]; di=y
     mov        cx, ax


.Loop1:
     push       cx
     cmp        bx, 0
     jle        @F
     mov        cx, dx
     sub        cx, ax
     sal        cx, 1
     add        bx, cx
     add        di, [sy]
     jmp        .EndLoop1

@@:
     mov        cx, dx
     sal        cx, 1
     add        bx, cx

.EndLoop1:
     stdcall    DrawPixel, si, di
     add        si, [sx]
     pop        cx
     loop       .Loop1
     jmp        .EndProc

.Else:
     mov        bx, ax
     sal        bx, 1
     sub        bx, dx
     mov        si, [x1]
     mov        di, [y1]
     add        di, [sy]
     mov        cx, dx


.Loop2:
     push       cx
     cmp        bx, 0
     jle        @F
     mov        cx, ax
     sub        cx, dx
     sal        cx, 1
     add        bx, cx
     add        si, [sx]
     jmp        .EndLoop2

@@:
     mov        cx, ax
     sal        cx, 1
     add        bx, cx

.EndLoop2:
     stdcall    DrawPixel, si, di
     add        di, [sy]
     pop        cx
     loop       .Loop2

.EndProc:
     mov        [wInvalidate], TRUE
     ret
endp

     include    'Units\SaveToFile.c'
     include    'Units\Screen.c'
     include    'Units\Keyboard.c'
     include    'Units\Mouse.c'

nPixelSize              dw              2
wPixelColour            dw              0
wInvalidate             dw              TRUE
wDirection_X            dw              ?
wDirection_Y            dw              ?

     include    'Units\Screen.di'
     include    'Units\Keyboard.di'
     include    'Units\Mouse.di'
     include    'Units\SaveToFile.di'

     include    'Units\Screen.du'
     include    'Units\Keyboard.du'
     include    'Units\Mouse.du'
     include    'Units\SaveToFile.du'