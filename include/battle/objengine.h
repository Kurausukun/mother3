#ifndef BATTLE_OBJ_ENGINE
#define BATTLE_OBJ_ENGINE

#include "base.h"
#include "singleton.h"
#include "vector.h"
#include "battle/bgengine.h"
#include "battle/fader.h"
#include "battle/gengine.h"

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

class ObjEngine : public Base {
public:
    ObjEngine();
    virtual ~ObjEngine();
    virtual void* getRTTI();

    u32 allocOam(s32 layer, s32 count);
    s32 addOam(s32 layer, s32 count, const OamData* src);
    OamData* getOam(s32 layer, s32 index);

    void setOffset(const Point& offset);
    Point getOffset();

    s32 allocMatrices(s32 count);
    s32 addMatrices(s32 count, const ObjAffineMatrix* src);
    ObjAffineMatrix* getMatrix(s32 index);

    u16 allocTiles(s32 count);
    u16 addTiles(u16 count, const BgTile* src);
    BgTile* getTileAddr(s32 tile);

    s32 allocPalettes(s32 count);
    s32 addPalettes(s32 count, const PaletteBank* src);
    PaletteBank* getPalette(s32 index);

    void setFader(BattleFader* fader);
    BattleFader* getFader();

    void update(Clock* clock);
    void updateFader(Clock* clock);

private:
    FixedArray<OamData, 64> mOamLayers[4];          // 0x020
    Point mOffset;                                  // 0x830
    FixedArray<ObjAffineMatrix, 32> mMatrices;      // 0x834
    Vector<ObjTileUpload> mTileUploads;             // 0x938
    u16 mTileCount;                                 // 0x944
    FixedArray<PaletteBank, 16> mPalettes;          // 0x948
    BattleFader* mFader;                            // 0xB4C,
};
MANAGER_DECL(ObjEngine);

#endif  // BATTLE_OBJ_ENGINE
