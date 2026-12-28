#ifndef BATTLE_BGENGINE_H
#define BATTLE_BGENGINE_H

#include "base.h"
#include "singleton.h"
#include "vector.h"
#include "battle/fader.h"
#include "battle/gengine.h"

class BGEngine : public Base {
public:
    BGEngine();
    virtual ~BGEngine();
    virtual void* getRTTI();

    u16 sub_0806B2CC(u16 arg1, Point& point);
    
    u16 getScreenBase(u16 bg);
    void markMapDirty(u16 bg);
    s32 getMapIndex(u16 bg, const Point& pixel);
    s32 getMapLength(u16 bg);
    u16* getMapEntry(u16 bg, s32 i);

    u16 sub_0806B698(u16 arg1, u16 arg2);
    
    u16 getCharBase(u16 bg);
    u16 getTileStart(u16 bg);
    s32 fillTiles(u16 bg, s32 start, s32 count, const BgTile* tile);
    s32 copyTiles(u16 bg, s32 start, s32 count, const BgTile* tiles);
    u16 getTileCount(u16 bg);
    BgTile* getTileAddr(u16 bg, s32 tile);
    
    void sub_0806B850(u16 arg1, s32 arg2);
    
    u16 getPaletteStart(u16 bg);
    s32 fillPalettes(u16 bg, s32 start, s32 count, const PaletteBank* palette);
    s32 copyPalettes(u16 bg, s32 start, s32 count, const PaletteBank* src);
    s32 getPaletteCount(u16 bg);
    PaletteBank* getPalette(u16 bg, s32 i);

    void setFader(u16 bg, BattleFader* fader);
    BattleFader* getFader(u16 bg);
    void setBackdropColor(const Color& color);
    void setBackdropFader(BattleFader* fader);
    void set_28(const Point& p);
    void setVisible(u16 bg, bool visible);
    void setPosition(u16 bg, const Point& pos);
    void setPriority(u16 bg, s32 priority);
    Color getBackdropColor();
    BattleFader* getBackdropFader();
    Point get_28();
    u16 isVisible(u16 bg);
    Point getPosition(u16 bg);
    s32 getPriority(u16 bg);
    Point getMapSize(u16 bg);

    void update(Clock* clock);

private:
    void updateRegisters();

    Color mBackdropColor;             // 0x20
    BattleFader* mBackdropFader;      // 0x24
    Point _28;                        // 0x28
    FixedArray<BgLayer, 4> mLayers;   // 0x2C
};
MANAGER_DECL_INLINE(BGEngine);

#endif  // BATTLE_BGENGINE_H
