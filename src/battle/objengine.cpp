#include "battle/objengine.h"
#include "battle/objpool.h"
#include "battle/clock.h"
#include "battle/gengine.h"
#include "global.h"
#include "gba/gba.h"

extern const ClockData callback_update__9ObjEngineP5Clock;
extern const ClockData callback_updateFader__9ObjEngineP5Clock;

MANAGER_IMPL(ObjEngine);

ObjEngine::ObjEngine() {
    mTileCount = 0;
    mFader = NULL;

    GEngine* gengine = GEngineManager::makeInstance();
    gengine->andDispCnt(~(DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_HOFF));
    gengine->orDispCnt(DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);

    listen(ClockManager::get(), SysClock(), callback_update__9ObjEngineP5Clock);
    listen(ClockManager::get(), PostSysClock(), callback_updateFader__9ObjEngineP5Clock);

    ObjChrPoolManager::makeInstance();
    ObjPltPoolManager::makeInstance();
}

ObjEngine::~ObjEngine() {
    ObjPltPoolManager::destroy();
    ObjChrPoolManager::destroy();
    GEngineManager::get()->andDispCnt(~(DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_HOFF));
    GEngineManager::destroy();
}

u32 ObjEngine::allocOam(s32 layer, s32 count) {
    s32 start = mOamLayers[layer >> 1].size();
    mOamLayers[layer >> 1].setSize(start + count);
    return start;
}

s32 ObjEngine::addOam(s32 layer, s32 count, const OamData* src) {
    s32 start = mOamLayers[layer >> 1].size();
    mOamLayers[layer >> 1].setSize(start + count);
    
    OamData* dst = &mOamLayers[layer >> 1][start];
    s32 size = count * sizeof(OamData);

    if (size > 0)
        DmaCopy32(3, src, dst, size);

    return start;
}

OamData* ObjEngine::getOam(s32 layer, s32 index) {
    return &mOamLayers[layer >> 1][index];
}

void ObjEngine::setOffset(const Point& offset) {
    mOffset = offset;
}

Point ObjEngine::getOffset() {
    return mOffset;
}

s32 ObjEngine::allocMatrices(s32 count) {
    s32 start = mMatrices.size();
    mMatrices.setSize(start + count);
    return start;
}

s32 ObjEngine::addMatrices(s32 count, const ObjAffineMatrix* src) {
    s32 start = mMatrices.size();
    mMatrices.setSize(start + 1);
    ObjAffineMatrix* dst = &mMatrices[start];
    s32 size = count * sizeof(ObjAffineMatrix);

    if (size > 0)
        DmaCopy32(3, src, dst, size);

    return start;
}

ObjAffineMatrix* ObjEngine::getMatrix(s32 index) {
    return &mMatrices[index];
}

ASM_FUNC("asm/non_matching/objengine/sub_0806C0A0.inc", u16 ObjEngine::allocTiles(s32 count));
ASM_FUNC("asm/non_matching/objengine/sub_0806C0B4.inc", u16 ObjEngine::addTiles(u16 count, const BgTile* src));

BgTile* ObjEngine::getTileAddr(s32 tile) {
    BgTile* obj_vram = (BgTile*)OBJ_VRAM0;
    return &obj_vram[tile];
}

s32 ObjEngine::allocPalettes(s32 count) {
    s32 start = mPalettes.size();
    mPalettes.setSize(start + count);
    return start;
}

s32 ObjEngine::addPalettes(s32 count, const PaletteBank* src) {
    s32 start = mPalettes.size();
    mPalettes.setSize(start + count);
    PaletteBank* dst = &mPalettes[start];
    s32 size = count * sizeof(PaletteBank);

    if (size > 0)
        DmaCopy32(3, src, dst, size);

    return start;
}

PaletteBank* ObjEngine::getPalette(s32 index) {
    return &mPalettes[index];
}

void ObjEngine::setFader(BattleFader* fader) {
    mFader = fader;
}

BattleFader* ObjEngine::getFader() {
    return mFader;
}

ASM_FUNC("asm/non_matching/objengine/sub_0806C1D8.inc", void ObjEngine::update(Clock* clock));

void ObjEngine::updateFader(Clock* clock) {
    mFader->sub_0806A67C(mPalettes.mSize * 16, (u16*)&mPalettes.mStorage, (u16*)&mPalettes.mStorage);
}