proc Keyboard.ReadKey
     mov        ah, $08
     int        21h
     movzx      dx, al
     test       al, al
     jnz        @F
     mov        ah, $08
     int        21h
     mov        dh, al
@@:
     xchg       ax, dx

.Clear:
     cmp        ax, KEY_BACKSPACE
     jne        .IncreasePixel
     stdcall    Screen.Clear
     jmp        .EndProc

.IncreasePixel:
     cmp        ax, KEY_UP
     jne        .DecreasePixel
     mov        cx, [nPixelSize]
     cmp        cx, 64
     je         .EndProc
     inc        cx
     mov        [nPixelSize], cx
     sub        [wMouse_Y], cx
     sub        [wMouse_X], cx
     jmp        .EndProc

.DecreasePixel:
     cmp        ax, KEY_DOWN
     jne        .NextColour
     mov        cx, [nPixelSize]
     cmp        cx, 2
     je         .EndProc
     dec        cx
     mov        [nPixelSize], cx
     add        [wMouse_Y], cx
     add        [wMouse_X], cx
     jmp        .EndProc

.NextColour:
     cmp        ax, KEY_RIGHT
     jne        .PrevColour
     mov        cx, [wPixelColour]
     cmp        cx, $FF
     je         .EndProc
     inc        cx
     mov        [wPixelColour], cx
     jmp        .EndProc

.PrevColour:
     cmp        ax, KEY_LEFT
     jne        .SaveToFile
     mov        cx, [wPixelColour]
     cmp        cx, $00
     je         .EndProc
     dec        cx
     mov        [wPixelColour], cx
     jmp        .EndProc

.SaveToFile:
     cmp        ax, KEY_SHIFTS
     jne        .Exit
     stdcall    SaveToFile
     jmp        .EndProc

.Exit:
     cmp        ax, KEY_ESCAPE
     jne         .EndProc
     mov        ax, FALSE

.EndProc:
     mov        [wInvalidate], TRUE
     ret
endp





