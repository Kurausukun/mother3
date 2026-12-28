#include "battle/playerImpl.h"

extern void* (*sPlayerSpawners[])(u16 idx, u16 id);

void PlayerFactory::init() {
    for (u32 i = 0; i <= 0xF; i++) {
        put(i, DefaultPlayerFactory::create);
    }
    put(0x1, FlintFactory::create);
    put(0x2, LucasFactory::create);
    put(0x4, KumatoraFactory::create);
    put(0x3, DusterFactory::create);
    put(0x5, BoneyFactory::create);
    put(0x6, SalsaFactory::create);
    put(0xD, ClausFactory::create);
}

void PlayerFactory::put(u16 id, void* (*spawn)(u16 idx, u16 id)) {
    sPlayerSpawners[id] = spawn;
}

void* PlayerFactory::create(u16 idx, u16 id) {
    return sPlayerSpawners[id](idx, id);
}
