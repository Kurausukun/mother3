// Auto-generated source file
#include "global.h"
#include "singleton.h"
#include "battle/gengine.h"
#include "battle/clock.h"
#include "gba/defines.h"
#include "gba/io_reg.h"

extern const ClockData callback_update__7GEngineP5Clock;

MANAGER_IMPL(GEngine);

GEngine::GEngine() {
    mBlendMode = 0;
    mBlendTarget1 = 0;
    mBlendTarget2 = 0;
    mEva = 0;
    mEvb = 0;
    mBrightenEvy = 0;
    mDarkenEvy = 0;
    mWinOut = 0x3F;
    mWindowOrigin = Point();

    for (int i = 0; i < 2; i++) {
        mWindowEnabled[i] = 0;
        mWinIn[i] = 0x3F;
        mWindowPos[i] = Point();
        mWindowSize[i] = Point();
    }

    mDispCnt = 0;
    for (int i = 0; i < 4; i++) {
        mBgCnt[i] = 0;
        mBgHOfs[i] = 0;
        mBgVOfs[i] = 0;
    }
    for (int i = 0; i < 2; i++) {
        mWinH[i] = 0;
        mWinV[i] = 0;
    }
    mWinInReg = 0;
    mWinOutReg = 0;
    mBldCnt = 0;
    mBldAlpha = 0;
    mBldY = 0;

    listen(ClockManager::get(), SysClock(), callback_update__7GEngineP5Clock);
}

GEngine::~GEngine() {}

void GEngine::setBlendMode(s32 mode) {
    mBlendMode = mode;
}

void GEngine::setBlendTarget1(u16 mask) {
    mBlendTarget1 = mask;
}

void GEngine::setBlendTarget2(u16 mask) {
    mBlendTarget2 = mask;
}

void GEngine::setEva(u16 eva) {
    mEva = eva;
}

void GEngine::setEvb(u16 evb) {
    mEvb = evb;
}

void GEngine::setBrightenEvy(u16 evy) {
    mBrightenEvy = evy;
}

void GEngine::setDarkenEvy(u16 evy) {
    mDarkenEvy = evy;
}

void GEngine::setWinOut(u16 mask) {
    mWinOut = mask;
}

void GEngine::setWindowOrigin(const Point& origin) {
    mWindowOrigin = origin;
}

void GEngine::setWindowEnabled(u16 win, u8 enabled) {
    mWindowEnabled[win] = enabled;
}

void GEngine::setWinIn(u16 win, u16 mask) {
    mWinIn[win] = mask;
}

void GEngine::setWindowPos(u16 win, const Point& pos) {
    mWindowPos[win] = pos;
}

void GEngine::setWindowSize(u16 win, const Point& size) {
    mWindowSize[win] = size;
}

s32 GEngine::getBlendMode() {
    return mBlendMode;
}

u16 GEngine::getBlendTarget1() {
    return mBlendTarget1;
}

u16 GEngine::getBlendTarget2() {
    return mBlendTarget2;
}

u16 GEngine::getEva() {
    return mEva;
}

u16 GEngine::getEvb() {
    return mEvb;
}

u16 GEngine::getBrightenEvy() {
    return mBrightenEvy;
}

u16 GEngine::getDarkenEvy() {
    return mDarkenEvy;
}

u16 GEngine::getWinOut() {
    return mWinOut;
}

Point GEngine::getWindowOrigin() {
    return mWindowOrigin;
}

u8 GEngine::isWindowEnabled(u16 win) {
    return mWindowEnabled[win];
}

u16 GEngine::getWinIn(u16 win) {
    return mWinIn[win];
}

Point GEngine::getWindowSize(u16 win) {
    return mWindowSize[win];
}

Point GEngine::getWindowPos(u16 win) {
    return mWindowPos[win];
}

void GEngine::update(Clock* clock) {
    updateBlend();
    updateWindows();

    REG_DISPCNT = mDispCnt;
    REG_BG0CNT = mBgCnt[0];
    REG_BG1CNT = mBgCnt[1];
    REG_BG2CNT = mBgCnt[2];
    REG_BG3CNT = mBgCnt[3];
    REG_BG0HOFS = mBgHOfs[0];
    REG_BG0VOFS = mBgVOfs[0];
    REG_BG1HOFS = mBgHOfs[1];
    REG_BG1VOFS = mBgVOfs[1];
    REG_BG2HOFS = mBgHOfs[2];
    REG_BG2VOFS = mBgVOfs[2];
    REG_BG3HOFS = mBgHOfs[3];
    REG_BG3VOFS = mBgVOfs[3];
    REG_WIN0H = mWinH[0];
    REG_WIN0V = mWinV[0];
    REG_WIN1H = mWinH[1];
    REG_WIN1V = mWinV[1];
    REG_WININ = mWinInReg;
    REG_WINOUT = mWinOutReg;
    REG_BLDCNT = mBldCnt;
    REG_BLDALPHA = mBldAlpha;
    REG_BLDY = mBldY;
}

void GEngine::updateBlend() {
    switch (mBlendMode) {
    case GENGINE_BLEND_NONE:
        mBldCnt = 0;
        break;
    case GENGINE_BLEND_ALPHA:
        mBldCnt = BLDCNT_EFFECT_BLEND;
        mBldCnt |= mBlendTarget1 & 0x3F;
        mBldCnt |= (mBlendTarget2 << 8) & 0x3F00;
        mBldAlpha = (mEva & 0xFF) | ((mEvb & 0xFF) << 8);
        break;
    case GENGINE_BLEND_BRIGHTEN:
        mBldCnt = BLDCNT_EFFECT_LIGHTEN;
        mBldCnt |= mBlendTarget1 & 0x3F;
        mBldCnt |= (mBlendTarget2 << 8) & 0x3F00;
        mBldY = mBrightenEvy;
        break;
    case GENGINE_BLEND_DARKEN:
        mBldCnt = BLDCNT_EFFECT_DARKEN;
        mBldCnt |= mBlendTarget1 & 0x3F;
        mBldCnt |= (mBlendTarget2 << 8) & 0x3F00;
        mBldY = mDarkenEvy;
        break;
    }
}

NONMATCH("asm/non_matching/gengine/sub_0806ADFC.inc", void GEngine::updateWindows()) {
    mWinOutReg = mWinOut;

    for (int i = 0; i < 2; i++) {
        if (mWindowEnabled[i] == 1)
            mDispCnt |= DISPCNT_WIN0_ON << i;
        else
            mDispCnt &= ~(DISPCNT_WIN0_ON << i);

        mWinInReg &= ~(0x3F << (i * 8));
        mWinInReg |= mWinIn[i] << (i * 8);

        // Clamp each edge to the screen, and keep right/bottom >= left/top.
        s32 v, t;
        u16 left, right, top, bottom;

        v = mWindowOrigin.x + mWindowPos[i].x;
        t = 0;
        if (v >= 0) {
            t = v;
            if (t > DISPLAY_WIDTH)
                t = DISPLAY_WIDTH;
        }
        left = t;

        v = mWindowOrigin.x + mWindowPos[i].x + mWindowSize[i].x;
        t = left;
        if (v >= left) {
            t = v;
            if (t > DISPLAY_WIDTH)
                t = DISPLAY_WIDTH;
        }
        right = t;

        v = mWindowOrigin.y + mWindowPos[i].y;
        t = 0;
        if (v >= 0) {
            t = v;
            if (t > DISPLAY_HEIGHT)
                t = DISPLAY_HEIGHT;
        }
        top = t;

        v = mWindowOrigin.y + mWindowPos[i].y + mWindowSize[i].y;
        t = top;
        if (v >= top) {
            t = v;
            if (t > DISPLAY_HEIGHT)
                t = DISPLAY_HEIGHT;
        }
        bottom = t;

        mWinH[i] = (left << 8) | right;
        mWinV[i] = (top << 8) | bottom;
    }
}
END_NONMATCH

void GEngine::setDispCnt(u16 value) {
    mDispCnt = value;
}

void GEngine::setBgCnt(u16 bg, u16 value) {
    mBgCnt[bg] = value;
}

void GEngine::setBgHOfs(u16 bg, u16 value) {
    mBgHOfs[bg] = value;
}

void GEngine::setBgVOfs(u16 bg, u16 value) {
    mBgVOfs[bg] = value;
}

void GEngine::orDispCnt(u16 bits) {
    mDispCnt |= bits;
}

void GEngine::orBgCnt(u16 bg, u16 bits) {
    mBgCnt[bg] |= bits;
}

void GEngine::orBgHOfs(u16 bg, u16 bits) {
    mBgHOfs[bg] |= bits;
}

void GEngine::orBgVOfs(u16 bg, u16 bits) {
    mBgVOfs[bg] |= bits;
}

void GEngine::andDispCnt(u16 mask) {
    mDispCnt &= mask;
}

void GEngine::andBgCnt(u16 bg, u16 mask) {
    mBgCnt[bg] &= mask;
}

void GEngine::andBgHOfs(u16 bg, u16 mask) {
    mBgHOfs[bg] &= mask;
}

void GEngine::andBgVOfs(u16 bg, u16 mask) {
    mBgVOfs[bg] &= mask;
}

u16 GEngine::getDispCnt() {
    return mDispCnt;
}

u16 GEngine::getBgCnt(u16 bg) {
    return mBgCnt[bg];
}

u16 GEngine::getBgHOfs(u16 bg) {
    return mBgHOfs[bg];
}

u16 GEngine::getBgVOfs(u16 bg) {
    return mBgVOfs[bg];
}
