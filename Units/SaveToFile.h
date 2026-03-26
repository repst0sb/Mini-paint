struct BitmapHeader
 Type             dw       'BM'
 Size             dd       sizeof.BitmapHeader + sizeof.DibHeader + 256*3 + 320*200
 Res1             dw       0
 Res2             dw       0
 OffSet           dd       sizeof.BitmapHeader + sizeof.DibHeader + 256*3
ends

struct DibHeader
 SizeHead         dd       12
 BitmapWidth      dw       320
 BitmapHeight     dw       200
 NumClrPlanes     dw       1
 NumBitPixel      dw       8
ends
