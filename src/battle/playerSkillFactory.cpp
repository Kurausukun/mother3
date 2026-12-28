#include "battle/playerskillImpl.h"

extern void* (*sPlayerSkillSpawners[])(u16 id, Unit* user);

void PlayerSkillFactory::init() {
    for (u32 i = 0; i <= 0x3F; i++) {
        put(i, DefaultPlayerSkillFactory::create);
    }
    put(0x01, BashFactory::create);
    put(0x25, WallStapleFactory::create);
    put(0x26, SirenBeetleFactory::create);
    put(0x27, HypnoPendulumFactory::create);
    put(0x28, SmokeBombFactory::create);
    put(0x29, ScaryMaskFactory::create);
    put(0x2a, TickleStickFactory::create);
    put(0x2e, ApologizeFactory::create);
    put(0x2f, MakeLaughFactory::create);
    put(0x30, DanceFactory::create);
    put(0x03, RunFactory::create);
    put(0x19, CantAttackMaskedManFactory::create);
    put(0x06, QuickFlipFactory::create);
    put(0x2c, SniffFactory::create);
}

void PlayerSkillFactory::put(u16 id, void* (*spawn)(u16 id, Unit* user)) {
    sPlayerSkillSpawners[id] = spawn;
}

void* PlayerSkillFactory::create(u16 id, Unit* user) {
    return sPlayerSkillSpawners[id](id, user);
}
