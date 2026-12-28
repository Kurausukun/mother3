#include "battle/monsterImpl.h"

extern void* (*sMonsterSpawners[])(u16 idx, u16 id);

void MonsterFactory::init() {
    for (u32 i = 0; i <= 0xFF; i++) {
        put(i, DefaultMonsterFactory::create);
    }
    put(0x1, ReconstructedCaribouFactory::create);
    put(0x5, MechaDragoFactory::create);
    put(0x32, BakedYammonsterFactory::create);
    put(0x31, SootDumplingFactory::create);
    put(0x37, PotatoBugFactory::create);
    put(0x33, WalkingBushieFactory::create);
    put(0x41, BaldingEagleFactory::create);
    put(0x42, TreeFactory::create);
    put(0x2, MrPassionFactory::create);
    put(0x4, ClaymanFactory::create);
    put(0x3, OhSoSnakeFactory::create);
    put(0x4A, MobileGraveFactory::create);
    put(0x52, ArachnidFactory::create);
    put(0x5A, RockingGhostFactory::create);
    put(0x5B, PseudoorFactory::create);
    put(0x95, PorkSoldierFactory::create);
    put(0x6, PorkTankFactory::create);
    put(0x60, SandLizardFactory::create);
    put(0x62, StickyGlopFactory::create);
    put(0x6F, CattlesnakeFactory::create);
    put(0x69, PigtuniaFactory::create);
    put(0x3A, StickySlugFactory::create);
    put(0x9B, WailingGuitarFactory::create);
    put(0x9C, BeatenDrumFactory::create);
    put(0x10, JealousBassFactory::create);
    put(0x75, MechaTurtleFactory::create);
    put(0x7F, WoundupBearFactory::create);
    put(0xE, WomanizingPigMask1stFactory::create);
    put(0xF, WomanizingPigMask2ndFactory::create);
    put(0x25, BarricadeFactory::create);
    put(0x86, AtomicRobotFactory::create);
    put(0xA2, SadJunkHeapFactory::create);
    put(0x83, MinorRoboFactory::create);
    put(0xA4, BatteryManFactory::create);
    put(0xA3, SurpriseBoxFactory::create);
    put(0x7C, MissMarshmallowFactory::create);
    put(0x7, MrGenetorFactory::create);
    put(0x76, BroTeamFactory::create);
    put(0x7D, AlmostMechaLionFactory::create);
    put(0xAC, PorkCommanderFactory::create);
    put(0x39, ChillyDogFactory::create);
    put(0x38, TenYetiFactory::create);
    put(0x8E, SteelGorillaFactory::create);
    put(0x21, ScaredyBotFactory::create);
    put(0x23, BlazeflyFactory::create);
    put(0x46, HotheadFactory::create);
    put(0x16, NewFassadFactory::create);
    put(0xAD, NavySquealFactory::create);
    put(0x90, FishRoeManFactory::create);
    put(0xAE, MasterEddyFactory::create);
    put(0x65, ZombieshroomFactory::create);
    put(0x5C, EerieSmile3rdFactory::create);
    put(0x9, EerieSmile1stFactory::create);
    put(0x7A, MonkalrusFactory::create);
    put(0x17, EerieSmile2ndFactory::create);
    put(0xB6, TitanianFactory::create);
    put(0x85, EerieSmile4thFactory::create);
    put(0x72, DragonflyFactory::create);
    put(0x54, BarrierTrioFactory::create);
    put(0xA6, HuggyBombFactory::create);
    put(0x19, TLCTreeFactory::create);
    put(0xD, MaskedMan1stFactory::create);
    put(0x1C, MiracleFassadFactory::create);
    put(0xAA, PorkLieutenantFactory::create);
    put(0x87, NuclearRobotFactory::create);
    put(0xB7, UpgradedRoboFactory::create);
    put(0xAB, PorkColonel2ndFactory::create);
    put(0xC, NaturalKillerCyborgFactory::create);
    put(0x2E, MechaPorkyFactory::create);
    put(0x2E, MechaPorkyFactory::create);
    put(0x13, MechaPorkyFactory::create);
    put(0x1A, MechaPorkyFactory::create);
    put(0xBB, MechaPorkyFactory::create);
    put(0xBC, MechaPorkyFactory::create);
    put(0xA9, MechaPorky0607Factory::create);
    put(0x91, MechaPorky0607Factory::create);
    put(0x1B, MechaPorkyFactory::create);
    put(0xB4, MechaPorkyFactory::create);
    put(0xB5, MechaPorkyFactory::create);
    put(0xB, PorkyFactory::create);
    put(0x11, AbsolutelySafeCapsuleFactory::create);
    put(0xBD, MaskedMan2ndFactory::create);
    put(0xBE, MaskedMan3rdFactory::create);
}

void MonsterFactory::put(u16 id, void* (*spawn)(u16 idx, u16 id)) {
    sMonsterSpawners[id] = spawn;
}

void* MonsterFactory::create(u16 idx, u16 id) {
    return sMonsterSpawners[id](idx, id);
}
