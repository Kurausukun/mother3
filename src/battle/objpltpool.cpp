#include "battle/objpool.h"
#include "battle/clock.h"

MANAGER_IMPL(ObjPltPool)

ObjPltPool::ObjPltPool() {
    listen(ClockManager::get(), SysClock(), callback_clear__10ObjPltPool);
}

ObjPltPool::~ObjPltPool() {}

void ObjPltPool::add(s32 value, u32 key) {
    PoolElement element;
    element.refCount = 1;
    element.value = value;
    element.key = key;

    mPool.insert(lowerBound(key), element);
}

s32 ObjPltPool::lowerBound(s32 searchValue) {
    s32 count = mPool.size();
    
    if (count <= 0)
        return count;

    s32 left = 0;
    s32 right = count;

    while (left < right) {
        s32 mid = (left + right) / 2;

        if (mPool[mid].key < searchValue)
            left = mid + 1;
        else
            right = mid;
    }

    return left;
}

u16 ObjPltPool::acquire(int key) {
    s32 index = find(key);

    if (index < mPool.size()) {
        mPool[index].refCount++;
        return mPool[index].value;
    }

    return 0xFFFF;
}

s32 ObjPltPool::find(int searchValue) {
    s32 count = mPool.size();
    
    if (count <= 0)
        return count;

    s32 left = 0;
    s32 right = mPool.size() - 1;

    while (left < right) {
        s32 mid = (left + right) / 2;

        if (mPool[mid].key < searchValue)
            left = mid + 1;
        else
            right = mid;
    }

    return mPool[left].key == searchValue ? left : count;
}

void ObjPltPool::clear() {
    mPool.clear();
}
