#include "battle/objpool.h"
#include "battle/clock.h"

MANAGER_IMPL(ObjChrPool)

ObjChrPool::ObjChrPool() {
    listen(ClockManager::get(), SysClock(), callback_clear__10ObjChrPool);
}

ObjChrPool::~ObjChrPool() {}

void ObjChrPool::add(s32 value, u32 key) {
    s32 index = lowerBound(key);

    PoolElement element;
    element.refCount = 1;
    element.value = value;
    element.key = key;

    mPools[filterKey(key)].insert(index, element);
}

s32 ObjChrPool::lowerBound(u32 key) {
    u32 pool = filterKey(key);
    s32 count = mPools[pool].size();
    
    if (count <= 0)
        return count;

    s32 left = 0;
    s32 right = count;
    
    while (left < right) {
        s32 mid = (left + right) / 2;
        
        if (mPools[pool][mid].key < key)
            left = mid + 1;
        else
            right = mid;
    }
    
    return left;
}

u16 ObjChrPool::acquire(u32 key) {
    u32 pool = filterKey(key);
    s32 index = find(key);

    if (index < mPools[pool].size()) {
        mPools[pool][index].refCount++;
        return mPools[pool][index].value;
    }
    
    return 0xFFFF;
}

s32 ObjChrPool::find(u32 key) {
    u32 pool = filterKey(key);
    s32 count = mPools[pool].size();
    
    if (count <= 0)
        return count;

    s32 left = 0;
    s32 right = count - 1;
    
    while (left < right) {
        s32 mid = (left + right) / 2;
        
        if (mPools[pool][mid].key < key)
            left = mid + 1;
        else
            right = mid;
    }
    
    return mPools[pool][left].key == key ? left : count;
}

void ObjChrPool::clear() {
    for (int pool = 0; pool < 4; pool++)
        mPools[pool].clear();
}
