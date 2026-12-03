#ifndef BATTLE_OBJPOOL_H
#define BATTLE_OBJPOOL_H

#include "base.h"
#include "singleton.h"
#include "vector.h"

// Per-frame upload caches for sprite graphics. Each entry maps a source data
// pointer (key) to the VRAM resource it was uploaded to (value), so sprites
// sharing graphics within a frame reuse one upload. The pools are emptied on
// every SysClock tick.
struct PoolElement {
    u16 refCount;  // Amount of times element has been referenced
    u16 value;    // VRAM tile index/OBJ palette slot
    u32 key;      // source data address, kept sorted
};

class ObjChrPool : public Base {
public:
    ObjChrPool();
    virtual ~ObjChrPool();
    virtual void* getRTTI();

    void add(s32 value, u32 key);
    s32 lowerBound(u32 key);
    u16 acquire(u32 key);
    s32 find(u32 key);
    void clear();
    static u32 filterKey(u32 key) { return (key >> 4) & 3; }

    Vector<PoolElement> mPools[4];
};
MANAGER_DECL(ObjChrPool)

class ObjPltPool : public Base {
public:
    ObjPltPool();
    virtual ~ObjPltPool();

    virtual void* getRTTI();

    void add(s32 value, u32 key);
    s32 lowerBound(s32 searchValue);
    u16 acquire(int);
    s32 find(int);
    void clear();

    Vector<PoolElement> mPool;
};
MANAGER_DECL(ObjPltPool)

extern const ClockData callback_clear__10ObjPltPool;
extern const ClockData callback_clear__10ObjChrPool;

#endif  // BATTLE_OBJPOOL_H
