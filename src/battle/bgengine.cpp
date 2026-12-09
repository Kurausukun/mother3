// Auto-generated source file
#include "global.h"
#include "gba/defines.h"
#include "gba/gba.h"
#include "singleton.h"
#include "battle/bgengine.h"

MANAGER_IMPL(BGEngine);

extern "C" ASM_FUNC("asm/non_matching/bgengine/sub_0806B0C4.inc", void __8BGEngine());
extern "C" ASM_FUNC("asm/non_matching/bgengine/sub_0806B258.inc", void dt__8BGEngine());

ASM_FUNC("asm/non_matching/bgengine/sub_0806B2CC.inc", u16 BGEngine::sub_0806B2CC(u16 arg1, Point& point));

u16 BGEngine::getScreenBase(u16 bg) {
    return mLayers[bg].mScreenBase;
}

void BGEngine::markMapDirty(u16 bg) {
    mLayers[bg].mFlags |= BgLayer::FLAG_MAP_DIRTY;
}

s32 BGEngine::getMapIndex(u16 bg, const Point& pixel) {
    s32 x = pixel.x / 8;
    s32 y = pixel.y / 8;
    return y * (mLayers[bg].mMapSize.x / 8) + x;
}

extern "C" ASM_FUNC("asm/non_matching/bgengine/sub_0806B454.inc", void sub_0806B454());
extern "C" ASM_FUNC("asm/non_matching/bgengine/sub_0806B564.inc", void sub_0806B564());

s32 BGEngine::getMapLength(u16 bg) {
    return mLayers[bg].mMap.size();
}

u16* BGEngine::getMapEntry(u16 bg, s32 i) {
    return &mLayers[bg].mMap[i];
}

ASM_FUNC("asm/non_matching/bgengine/sub_0806B698.inc", u16 BGEngine::sub_0806B698(u16 arg1, u16 arg2));

u16 BGEngine::getCharBase(u16 bg) {
    return mLayers[bg].mCharBase;
}

u16 BGEngine::getTileStart(u16 bg) {
    return mLayers[bg].mTileStart;
}

NONMATCH("asm/non_matching/bgengine/sub_0806B758.inc", s32 BGEngine::fillTiles(u16 bg, s32 start, s32 count, const BgTile* tile)) {
    BgLayer& layer = mLayers[bg];
    s32 n = layer.mTileCount;
    if (n > start + count)
        n = start + count;
    n -= start;
    BgTile* tiles = (BgTile*)BG_CHAR_ADDR(layer.mCharBase);
    BgTile* dst = tiles + layer.mTileStart + start;

    for (s32 i = 0; i < n; i++) {
        DmaCopy32(3, tile, dst, sizeof(BgTile));
        dst++;
    }
    return start;
}
END_NONMATCH

s32 BGEngine::copyTiles(u16 bg, s32 start, s32 count, const BgTile* tiles) {
    BgLayer& layer = mLayers[bg];
    s32 sum = start + count;
    
    count = layer.mTileCount;
    if (count > sum)
        count = sum;
    count -= start;
    
    BgTile* dst = (BgTile*)BG_CHAR_ADDR(layer.mCharBase);
    dst += layer.mTileStart;
    dst += start;
    s32 size = count * sizeof(BgTile);

    if (size > 0)
        DmaCopy32(3, tiles, dst, size);
    return start;
}

u16 BGEngine::getTileCount(u16 bg) {
    return mLayers[bg].mTileCount;
}

BgTile* BGEngine::getTileAddr(u16 bg, s32 tile) {
    BgLayer& layer = mLayers[bg];
    BgTile* tiles = (BgTile*)BG_CHAR_ADDR(layer.mCharBase);
    return tiles + layer.mTileStart + tile;
}

ASM_FUNC("asm/non_matching/bgengine/sub_0806B850.inc", void BGEngine::sub_0806B850(u16 arg1, s32 arg2));

u16 BGEngine::getPaletteStart(u16 bg) {
    return mLayers[bg].mPaletteStart;
}

NONMATCH("asm/non_matching/bgengine/sub_0806B970.inc", s32 BGEngine::fillPalettes(u16 bg, s32 start, s32 count, const PaletteBank* palette)) {
    Vector<PaletteBank>& palettes = mLayers[bg].mPalettes;
    s32 sum = start + count;
    
    count = palettes.size();
    if (count > sum)
        count = sum;
    
    count -= start;

    for (s32 i = 0; i < count; i++){
        PaletteBank* dst = &palettes[start + i];
        DmaCopy32(3, palette, dst, sizeof(PaletteBank));
    }
    
    return start;
}
END_NONMATCH

s32 BGEngine::copyPalettes(u16 bg, s32 start, s32 count, const PaletteBank* src) {
    Vector<PaletteBank>& palettes = mLayers[bg].mPalettes;
    s32 sum = start + count;
    
    count = palettes.size();
    if (count > sum)
        count = sum;
    
    count -= start;
    PaletteBank* dst = &palettes[start];
    s32 size = count * sizeof(PaletteBank);

    if (size > 0)
        DmaCopy32(3, src, dst, size);
    
    return start;
}

s32 BGEngine::getPaletteCount(u16 bg) {
    return mLayers[bg].mPalettes.size();
}

PaletteBank* BGEngine::getPalette(u16 bg, s32 i) {
    return &mLayers[bg].mPalettes[i];
}

void BGEngine::setFader(u16 bg, BattleFader* fader) {
    mLayers[bg].mFader = fader;
}

BattleFader* BGEngine::getFader(u16 bg) {
    return mLayers[bg].mFader;
}

void BGEngine::setBackdropColor(const Color& color) {
    mBackdropColor = color;
}

void BGEngine::setBackdropFader(BattleFader* fader) {
    mBackdropFader = fader;
}

void BGEngine::set_28(const Point& p) {
    _28 = p;
}

void BGEngine::setVisible(u16 bg, bool visible) {
    if (visible == true)
        mLayers[bg].mFlags |= BgLayer::FLAG_VISIBLE;
    else
        mLayers[bg].mFlags &= ~BgLayer::FLAG_VISIBLE;
}

void BGEngine::setPosition(u16 bg, const Point& pos) {
    mLayers[bg].mOffset = pos;
}

void BGEngine::setPriority(u16 bg, s32 priority) {
    mLayers[bg].mPriority = priority;
}

Color BGEngine::getBackdropColor() {
    return mBackdropColor;
}

BattleFader* BGEngine::getBackdropFader() {
    return mBackdropFader;
}

Point BGEngine::get_28() {
    return _28;
}

u16 BGEngine::isVisible(u16 bg) {
    return mLayers[bg].mFlags & BgLayer::FLAG_VISIBLE;
}

Point BGEngine::getPosition(u16 bg) {
    return mLayers[bg].mOffset;
}

s32 BGEngine::getPriority(u16 bg) {
    return mLayers[bg].mPriority;
}

Point BGEngine::getMapSize(u16 bg) {
    return mLayers[bg].mMapSize;
}

NONMATCH("asm/non_matching/bgengine/bgengine_updateScrollHorizontal.inc", void BGEngine::update(Clock* clock)) {
    updateRegisters();

    for (s32 i = 0; i < mLayers.mSize; i++) {
        BgLayer& layer = mLayers.mStorage[i];

        if (layer.mFlags & BgLayer::FLAG_MAP_DIRTY) {
            void* dst = BG_SCREEN_ADDR(layer.mScreenBase);
            u16* src = layer.mMap.data();
            s32 size = layer.mMap.size() * 2;
            if (size > 0)
                DmaCopy32(3, src, dst, size);
        }
        layer.mFlags &= ~BgLayer::FLAG_MAP_DIRTY;

        u16* pltt = (u16*)(BG_PLTT + layer.mPaletteStart * sizeof(PaletteBank));
        if (layer.mFader) {
            layer.mFader->sub_0806A67C(layer.mPalettes.size() * 16, (u16*)layer.mPalettes.data(), pltt);
        } else {
            Vector<PaletteBank>* palettes = &layer.mPalettes;
            PaletteBank* src = palettes->data();
            s32 size = palettes->size() * 32;
            if (size > 0)
                DmaCopy32(3, src, pltt, size);
        }
    }

    BattleFader* fader = mBackdropFader;
    if (fader) {
        Color& c = mBackdropColor;
        u16 color = RGB(c.r >> 3, c.g >> 3, c.b >> 3);
        fader->sub_0806A67C(1, &color, (u16*)BG_PLTT);
    } else {
        Color& c = mBackdropColor;
        u16 color = RGB(c.r >> 3, c.g >> 3, c.b >> 3);
        *(vu16*)BG_PLTT = color;
    }
}
END_NONMATCH

void BGEngine::updateRegisters() {
    GEngine* gengine = GEngineManager::get();

    for (s32 i = 0; i < mLayers.mSize; i++) {
        BgLayer& layer = mLayers.mStorage[i];

        if (layer.mFlags & BgLayer::FLAG_VISIBLE) {
            gengine->setDispCnt(gengine->getDispCnt() | (DISPCNT_BG0_ON << i));

            s32 screenSize;
            switch (layer.mMapSize.x) {
            case 256:
                screenSize = layer.mMapSize.y != 256 ? 2 : 0;  // 256x256 or 256x512
                break;
            case 512:
                screenSize = layer.mMapSize.y == 256 ? 1 : 3;  // 512x256 or 512x512
                break;
            default:
                screenSize = 0;
                break;
            }

            s32 priority = layer.mPriority >> 1;
            u16 charBase = layer.mCharBase;
            u16 screenBase = layer.mScreenBase;
            u16 bg = i;

            gengine->setBgCnt(bg, gengine->getBgCnt(bg) & (BGCNT_MOSAIC | BGCNT_256COLOR | BGCNT_WRAP | 0x30));
            gengine->setBgCnt(bg, gengine->getBgCnt(bg) | (screenSize << 14));
            gengine->setBgCnt(bg, gengine->getBgCnt(bg) | priority);
            gengine->setBgCnt(bg, gengine->getBgCnt(bg) | (charBase << 2));
            gengine->setBgCnt(bg, gengine->getBgCnt(bg) | (screenBase << 8));
            gengine->setBgHOfs(bg, -layer.mOffset.x);
            gengine->setBgVOfs(bg, -layer.mOffset.y);
        } else {
            gengine->setDispCnt(gengine->getDispCnt() & ~(DISPCNT_BG0_ON << i));
        }
    }
}