#ifndef BATTLE_GRAPHICS_H
#define BATTLE_GRAPHICS_H

#include "base.h"
#include "battle/fader.h"

struct BgTile {
    u32 data[8];
};

struct PaletteBank {
    u16 colors[16];
};

struct ObjAffineMatrix {
    s16 pa;
    s16 pb;
    s16 pc;
    s16 pd;
};

struct ObjTileUpload {
    u16 mCount;
    const BgTile* mSrc;
};

// Same as Vector2i but with a default ctor
struct Point {
    Point() : x(0), y(0) {}
    Point(s16 x, s16 y) : x(x), y(y) {}

    s16 x;
    s16 y;
};

struct BgLayer {
    enum {
        FLAG_VISIBLE = 1,
        FLAG_MAP_DIRTY = 2,
    };

    u16 mScreenBase;                    // 0x00 screen block (BG_SCREEN_ADDR)
    Vector<u16> mMap;                   // 0x04 
    u16 mCharBase;                      // 0x10 char block (BG_CHAR_ADDR)
    u16 mTileStart;                     // 0x12 
    u16 mTileCount;                     // 0x14
    u16 mPaletteStart;                  // 0x16
    Vector<PaletteBank> mPalettes;      // 0x18
    BattleFader* mFader;                // 0x24 if set, palettes are uploaded through here
    Point mOffset;                      // 0x28
    Point mMapSize;                     // 0x2C used for BGCNT screen size
    s32 mPriority;                      // 0x30 
    u16 mFlags;                         // 0x34 
};

#endif  // BATTLE_GRAPHICS_H