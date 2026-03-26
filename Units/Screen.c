proc Screen.SetMode uses bx,\
     wMode

     mov        ah, $0F
     int        10h
     mov        bl, al

     movzx      ax, byte [wMode]
     int        10h
     mov        ah, $05
     mov        al, byte [wMode + 1]
     int        10h

     xchg       ax, bx
     ret
endp

proc Screen.Clear
     push       es  ds

     mov        ax, cs
     add        ax, 1000h
     mov        es, ax

;     push       ax
     xor        di, di
     mov        cx, Screen_Height * Screen_Width / 2
     mov        ax, $0f0f
     rep stosw

;     push       $A000
;     pop        es
;     pop        ds

;     mov        cx, 32000
;     xor        si, si
;     xor        di, di
;     rep movsw

;     push       cs
;     pop        ds
     pop        ds  es

     ret
endp

