#ifndef BATTLE_GENGINE_H
#define BATTLE_GENGINE_H

#include "base.h"
#include "singleton.h"
#include "structs.h"

// Same as Vector2i, but with a default ctor since GEngine ctor needs it
struct Point {
    Point() : x(0), y(0) {}

    s16 x;
    s16 y;
};

enum GEngineBlendMode {
    GENGINE_BLEND_NONE = 0,
    GENGINE_BLEND_ALPHA = 1,
    GENGINE_BLEND_BRIGHTEN = 2,
    GENGINE_BLEND_DARKEN = 3,
};

class GEngine : public Base {
public:
    GEngine();
    virtual ~GEngine();
    virtual void* getRTTI();

    void setBlendMode(s32 mode);
    void setBlendTarget1(u16 mask);
    void setBlendTarget2(u16 mask);
    void setEva(u16 eva);
    void setEvb(u16 evb);
    void setBrightenEvy(u16 evy);
    void setDarkenEvy(u16 evy);
    void setWinOut(u16 mask);
    void setWindowOrigin(const Point& origin);
    void setWindowEnabled(u16 win, u8 enabled);
    void setWinIn(u16 win, u16 mask);
    void setWindowPos(u16 win, const Point& pos);
    void setWindowSize(u16 win, const Point& size);

    s32 getBlendMode();
    u16 getBlendTarget1();
    u16 getBlendTarget2();
    u16 getEva();
    u16 getEvb();
    u16 getBrightenEvy();
    u16 getDarkenEvy();
    u16 getWinOut();
    Point getWindowOrigin();
    u8 isWindowEnabled(u16 win);
    u16 getWinIn(u16 win);
    Point getWindowSize(u16 win);
    Point getWindowPos(u16 win);

    void setDispCnt(u16 value);
    void setBgCnt(u16 bg, u16 value);
    void setBgHOfs(u16 bg, u16 value);
    void setBgVOfs(u16 bg, u16 value);
    void orDispCnt(u16 bits);
    void orBgCnt(u16 bg, u16 bits);
    void orBgHOfs(u16 bg, u16 bits);
    void orBgVOfs(u16 bg, u16 bits);
    void andDispCnt(u16 mask);
    void andBgCnt(u16 bg, u16 mask);
    void andBgHOfs(u16 bg, u16 mask);
    void andBgVOfs(u16 bg, u16 mask);
    u16 getDispCnt();
    u16 getBgCnt(u16 bg);
    u16 getBgHOfs(u16 bg);
    u16 getBgVOfs(u16 bg);

    void update(Clock* clock);

private:
    void updateBlend();
    void updateWindows();
    
    s32 mBlendMode;            // 0x20 
    u16 mBlendTarget1;         // 0x24 BLDCNT bits 0-5
    u16 mBlendTarget2;         // 0x26 BLDCNT bits 8-13
    u16 mEva;                  // 0x28
    u16 mEvb;                  // 0x2A
    u16 mBrightenEvy;          // 0x2C BLDY in GENGINE_BLEND_BRIGHTEN
    u16 mDarkenEvy;            // 0x2E BLDY in GENGINE_BLEND_DARKEN
    u16 mWinOut;               // 0x30
    Point mWindowOrigin;       // 0x34 added to both window positions
    u8 mWindowEnabled[2];      // 0x38 DISPCNT bit 13 + i
    u16 mWinIn[2];             // 0x3A WININ byte i
    Point mWindowPos[2];       // 0x40
    Point mWindowSize[2];      // 0x48

    // Register shadows
    u16 mDispCnt;              // 0x50
    u16 mBgCnt[4];             // 0x52
    u16 mBgHOfs[4];            // 0x5A
    u16 mBgVOfs[4];            // 0x62
    u16 mWinH[2];              // 0x6A
    u16 mWinV[2];              // 0x6E
    u16 mWinInReg;             // 0x72
    u16 mWinOutReg;            // 0x74
    u16 mBldCnt;               // 0x76
    u16 mBldAlpha;             // 0x78
    u16 mBldY;                 // 0x7A
};
MANAGER_DECL(GEngine);

#endif  // BATTLE_GENGINE_H
