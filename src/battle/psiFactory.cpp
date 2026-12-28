#include "battle/psiImpl.h"

extern void* (*sPsiSpawners[])(u16 id, Unit* user);

void PsiFactory::init() {
    for (u32 i = 0; i <= 0xFF; i++) {
        put(i, DefaultPsiFactory::create);
    }
    put(0xF, PkThunderABFactory::create);
    put(0x10, PkThunderABFactory::create);
    put(0x11, PkThunderGOFactory::create);
    put(0x12, PkThunderGOFactory::create);
    put(0x13, PkGroundFactory::create);
    put(0x1F, PsiMagnetFactory::create);
    put(0x20, PsiMagnetFactory::create);
    put(0x18, LifeupGFactory::create);
    put(0x5, PkFlashFactory::create);
    put(0x22, ShieldFactory::create);
    put(0x23, ShieldFactory::create);
    put(0x24, CounterFactory::create);
    put(0x25, CounterFactory::create);
    put(0x26, PsiShieldFactory::create);
    put(0x27, PsiShieldFactory::create);
    put(0x28, PsiCounterFactory::create);
    put(0x29, PsiCounterFactory::create);
    put(0x1B, HealingAFactory::create);
    put(0x1C, HealingBFactory::create);
    put(0x1D, HealingGOFactory::create);
    put(0x1E, HealingGOFactory::create);
}

void PsiFactory::put(u16 id, void* (*spawn)(u16 id, Unit* user)) {
    sPsiSpawners[id] = spawn;
}

void* PsiFactory::create(u16 id, Unit* user) {
    return sPsiSpawners[id](id, user);
}
