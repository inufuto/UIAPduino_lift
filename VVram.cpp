#include "VVram.h"
#include "Sprite.h"
#include "Vram.h"
#include "Stage.h"
#include "Chars.h"

byte VVram[VVramWidth * VVramHeight];

void DrawAll()
{
    DrawBackGround();
    DrawSprites();
    VVramToVram();
}


ptr<byte> VVramPtr(byte x, byte y)
{
    return VVram + y * VVramWidth + x;
}

void DrawBackGround()
{
    auto pVVram = VVram;
    *pVVram++ = Char_Roof_Left;
    repeat (VVramWidth - 2) {
        *pVVram++ = Char_Roof_Center;
    }
    *pVVram++ = Char_Roof_Right;
    repeat (VVramWidth) {
        *pVVram++ = Char_Roof_Center;
    }
    auto pMap = CellMap;
    repeat (FloorCount) {
        repeat (ColumnCount) {
            repeat (FloorHeight - 1) {
                repeat (ColumnWidth) {
                    *pVVram++ = Char_Space;
                }
                pVVram += VVramWidth - ColumnWidth;
            }
            auto b = *pMap++;
            byte c;
            if ((b & Cell_Type_LiftBottom) == Cell_Type_LiftBottom) {
                c = Char_LiftBottom;
            }
            else {
                if ((b & Cell_Type_Floor) != 0) {
                    c = Char_Floor;
                }
                else {
                    c = Char_Space;
                }
            }
            repeat (ColumnWidth) {
                *pVVram++ = c;
            }
            pVVram -= VVramWidth * (FloorHeight - 1);
        }
        pVVram += VVramWidth * FloorHeight - ColumnCount * ColumnWidth;
    }
}