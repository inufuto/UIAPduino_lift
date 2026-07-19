#include "Sprite.h"
#include "Chars.h"
#include "VVram.h"
#include "Vram.h"

constexpr byte InvalidCode = 0xff;
Sprite Sprites[SpriteCount];

void HideAllSprites()
{
    for (auto pSprite = Sprites; pSprite < Sprites + SpriteCount; ++pSprite) {
        pSprite->code = InvalidCode;
    }
}


void ShowSprite(ptr<Movable> pMovable, byte code)
{
    ptr<Sprite> p;
    p = Sprites + pMovable->sprite;
    p->x = pMovable->x;
    p->y = pMovable->y;
    p->code = code;
}


void HideSprite(byte index) 
{
    ptr<Sprite> p;
    p = Sprites + index;
    p->code = InvalidCode;
}


void DrawSprites()
{
    for (auto p = Sprites; p < Sprites + SpriteCount; ++p) {
        if (p->code != InvalidCode) {
            ptr<byte> pVVram;
            byte c;
            pVVram = VVramPtr(p->x, p->y);
            c = p->code;
            pVVram[0] = c; 
            ++c; pVVram[1] = c;
            if (p->y < VVramHeight - 1) {
                ++c; pVVram[VVramWidth] = c;
                ++c; pVVram[VVramWidth + 1] = c;
            }
        }
    }
}
