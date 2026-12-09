#ifndef BATTLE_RAS_SYSTEM
#define BATTLE_RAS_SYSTEM

#include "base.h"
#include "singleton.h"
#include "battle/archive.h"

struct RASLayerEntry {
    u16 gfxEntry;
    u16 arrangementEntry;
    PaletteBank palettes[2];
    u16 palRotDir;
    u16 _46;
    u16 palRotStartIdx;
    u16 palRotEndIdx;
    u16 palRotDelay;
    u8 _4e[0x74 - 0x4e];
    s16 velX;
    s16 velY;
    u8 _78[0x7C - 0x78];
    s16 ampX;
    s16 ampY;
    s16 wavenumX;
    s16 wavenumY;
    s16 freqX;
    s16 freqY;
    u8 _88[0x8F - 0x88];
};

struct RASMasterEntry {
    u16 layerEntry[2];
    u16 layerAlpha[2];
    s32 _8;
};

class RasSystem : public Base {
public:
    RasSystem();
    virtual ~RasSystem();

    virtual void* getRTTI();

    virtual bool32 init(const ResPtrSized& ref, ResPtr& ref2);    
    virtual u16 getMasterEntryCount();
    virtual RASMasterEntry* getMasterEntry(s32 index);
    virtual u16 getLayerEntryCount();
    virtual RASLayerEntry* getLayerEntry(s32 index);
    virtual s32 type();
    virtual ResPtrSized loadEntry(u32 index);

private:
    u16 mMasterEntryCount;
    RASMasterEntry* mMasterEntries;
    u16 mLayerEntryCount;
    RASLayerEntry* mLayerEntries;
    ResPtr mRes;
};
MANAGER_DECL(RasSystem);

#endif  // BATTLE_RAS_SYSTEM