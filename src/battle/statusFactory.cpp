#include "battle/statusImpl.h"

extern void* (*sStatusSpawners[])(u16 type, Unit* unit);

void StatusFactory::init() {
    for (u32 i = 0; i <= 0x3F; i++) {
        put(i, DefaultStatusFactory::create);
    }
    put(1, StatusPoisonFactory::create);
    put(9, StatusOnFireFactory::create);
    put(0x16, StatusShieldFactory::create);
    put(0x17, StatusCounterFactory::create);
    put(0x18, StatusElectrocutedFactory::create);
    put(0x19, StatusPsiShieldFactory::create);
    put(0x1a, StatusPsiCounterFactory::create);
    put(0x23, StatusTimeBombFactory::create);
    put(0x30, StatusEndureFactory::create);
    put(0x26, StatusRefreshFactory::create);
    put(2, StatusNumbFactory::create);
    put(3, StatusSleepFactory::create);
    put(6, StatusForgetfulFactory::create);
    put(7, StatusNauseousFactory::create);
    put(0xa, StatusFrozenFactory::create);
    put(0xe, StatusApologeticFactory::create);
    put(0xf, StatusLaughingFactory::create);
    put(0x20, StatusDanceFactory::create);
    put(0xc, StatusDCMCFactory::create);
    put(0x27, StatusFellFactory::create);
    put(0xd, StatusStapledFactory::create);
    put(0x33, StatusNoBackSpriteFactory::create);
    put(5, StatusCryingFactory::create);
    put(8, StatusFleasFactory::create);
    put(0x10, StatusDefendFactory::create);
    put(0x12, StatusOffDownWeakFactory::create);
    put(0x21, StatusOffDownMidFactory::create);
    put(0x13, StatusOffDownStrongFactory::create);
    put(0x14, StatusDefDownWeakFactory::create);
    put(0x22, StatusDefDownMidFactory::create);
    put(0x15, StatusDefDownStrongFactory::create);
    put(0x1b, StatusOffUpWeakFactory::create);
    put(0x31, StatusOffUpMidFactory::create);
    put(0x1c, StatusOffUpStrongFactory::create);
    put(0x1d, StatusDefUpWeakFactory::create);
    put(0x32, StatusDefUpMidFactory::create);
    put(0x1e, StatusDefUpStrongFactory::create);
    put(0x24, StatusParamsUpFactory::create);
    put(0x25, StatusParamsDownFactory::create);
    put(0x28, StatusMonkeyDanceOffFactory::create);
    put(0x29, StatusMonkeyDanceDefFactory::create);
    put(0x2a, StatusMonkeyDanceSPFactory::create);
    put(0x2b, StatusMonkeyDanceIQFactory::create);
    put(0x2c, StatusMonkeyDanceOff2Factory::create);
    put(0x2d, StatusMonkeyDanceDef2Factory::create);
    put(0x2e, StatusMonkeyDanceSP2Factory::create);
    put(0x2f, StatusMonkeyDanceIQ2Factory::create);
    put(4, StatusStrangeFactory::create);
    put(0xb, StatusSmellyFactory::create);
    put(0x11, StatusNoExpFactory::create);
}

void StatusFactory::put(u16 type, void* (*spawn)(u16 type, Unit* unit)) {
    sStatusSpawners[type] = spawn;
}

void* StatusFactory::create(u16 type, Unit* unit) {
    return sStatusSpawners[type](type, unit);
}
