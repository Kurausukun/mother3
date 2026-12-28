#ifndef BATTLE_MONSTERSKILL_IMPL_H
#define BATTLE_MONSTERSKILL_IMPL_H

#include "battle.h"
#include "battle/monsterSkill.h"
#include "factory.h"

s32 sub_08072DFC();
extern const s32 gUnknown_080F9558[];

class DefaultMonsterSkill : public MonsterSkill {
public:
    DefaultMonsterSkill(u16 id, Unit* user);
    virtual ~DefaultMonsterSkill() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/hitChance__C19DefaultMonsterSkill.inc", s32 hitChance() const override);
};

class ShootFlames : public DefaultMonsterSkill {
public:
    ShootFlames(u16 id, Unit* user);
    virtual ~ShootFlames() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/playAnim__11ShootFlames.inc", void playAnim() override);
};

class BloodSuck : public DefaultMonsterSkill {
public:
    BloodSuck(u16 id, Unit* user);
    virtual ~BloodSuck() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onDamage__9BloodSuckP4Unit.inc", void onDamage(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onPlayAnim__9BloodSuckP4Unitb.inc", void onPlayAnim(Unit* target, bool crit) override);

private:
    s32 _4c;
};

class SpinSomethingAround : public DefaultMonsterSkill {
public:
    SpinSomethingAround(u16 id, Unit* user);
    virtual ~SpinSomethingAround() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/isResisted__19SpinSomethingAroundP4Unit.inc", bool isResisted(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellResisted__19SpinSomethingAroundP4Unit.inc", void tellResisted(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__19SpinSomethingAroundP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onDamage__19SpinSomethingAroundP4Unit.inc", void onDamage(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onPlayAnim__19SpinSomethingAroundP4Unitb.inc", void onPlayAnim(Unit* target, bool crit) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__19SpinSomethingAroundP4Unit.inc", void tellMissed(Unit* target) override);

private:
    s32 _4c;
};

class OhSoSnakeDiveWater : public DefaultMonsterSkill {
public:
    OhSoSnakeDiveWater(u16 id, Unit* user);
    virtual ~OhSoSnakeDiveWater() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/playAnim__18OhSoSnakeDiveWater.inc", void playAnim() override);
};

class PorkTankFireCannon : public DefaultMonsterSkill {
public:
    PorkTankFireCannon(u16 id, Unit* user);
    virtual ~PorkTankFireCannon() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/playAnim__18PorkTankFireCannon.inc", void playAnim() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/sub_080B4B44__18PorkTankFireCannon.inc", virtual void sub_080B4B44());
};

class MechaTurtleMachineGun : public DefaultMonsterSkill {
public:
    MechaTurtleMachineGun(u16 id, Unit* user);
    virtual ~MechaTurtleMachineGun() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/action_a0__21MechaTurtleMachineGunP4Unit.inc", void action_a0(Unit* target) override);
};

class HPSucker : public DefaultMonsterSkill {
public:
    HPSucker(u16 id, Unit* user);
    virtual ~HPSucker() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__8HPSuckerP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onDamage__8HPSuckerP4Unit.inc", void onDamage(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onPlayAnim__8HPSuckerP4Unitb.inc", void onPlayAnim(Unit* target, bool crit) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__8HPSuckerP4Unit.inc", void tellMissed(Unit* target) override);
};

class MrGenetorDischargeZap : public DefaultMonsterSkill {
public:
    MrGenetorDischargeZap(u16 id, Unit* user);
    virtual ~MrGenetorDischargeZap() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/action_150__21MrGenetorDischargeZap.inc", void action_150() override);
};

class FishRoeManLeapMouth : public DefaultMonsterSkill {
public:
    FishRoeManLeapMouth(u16 id, Unit* user);
    virtual ~FishRoeManLeapMouth() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/playAnim__19FishRoeManLeapMouth.inc", void playAnim() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onDamage__19FishRoeManLeapMouthP4Unit.inc", void onDamage(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/action_150__19FishRoeManLeapMouth.inc", void action_150() override);
};

class MasterEddyWhirlpool : public DefaultMonsterSkill {
public:
    MasterEddyWhirlpool(u16 id, Unit* user);
    virtual ~MasterEddyWhirlpool() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onDamage__19MasterEddyWhirlpoolP4Unit.inc", void onDamage(Unit* target) override);
};

class ExplosiveBlast : public DefaultMonsterSkill {
public:
    ExplosiveBlast(u16 id, Unit* user);
    virtual ~ExplosiveBlast() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/action_150__14ExplosiveBlast.inc", void action_150() override);
};

class PigmaskMajorThrowBomb : public DefaultMonsterSkill {
public:
    PigmaskMajorThrowBomb(u16 id, Unit* user);
    virtual ~PigmaskMajorThrowBomb() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/action_150__21PigmaskMajorThrowBomb.inc", void action_150() override);
};

class NKCyborgEndOfCenturyBeam : public DefaultMonsterSkill {
public:
    NKCyborgEndOfCenturyBeam(u16 id, Unit* user);
    virtual ~NKCyborgEndOfCenturyBeam() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/playAnim__24NKCyborgEndOfCenturyBeam.inc", void playAnim() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/action_150__24NKCyborgEndOfCenturyBeam.inc", void action_150() override);
};

class MonsterComboAttack : public DefaultMonsterSkill {
public:
    MonsterComboAttack(u16 id, Unit* user);
    virtual ~MonsterComboAttack() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/action_a0__18MonsterComboAttackP4Unit.inc", void action_a0(Unit* target) override);
};

class LordPassionThrowEverything : public DefaultMonsterSkill {
public:
    LordPassionThrowEverything(u16 id, Unit* user);
    virtual ~LordPassionThrowEverything() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/action_a0__26LordPassionThrowEverythingP4Unit.inc", void action_a0(Unit* target) override);
};

class ClaymanCrashDown : public DefaultMonsterSkill {
public:
    ClaymanCrashDown(u16 id, Unit* user);
    virtual ~ClaymanCrashDown() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onAttack__16ClaymanCrashDownP4Unit.inc", void onAttack(Unit* target) override);
};

class JealousBassJamSessionA : public DefaultMonsterSkill {
public:
    JealousBassJamSessionA(u16 id, Unit* user);
    virtual ~JealousBassJamSessionA() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onAttack__22JealousBassJamSessionAP4Unit.inc", void onAttack(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/userAttackSfx__C22JealousBassJamSessionA.inc", u16 userAttackSfx() const override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/userCritSfx__C22JealousBassJamSessionA.inc", u16 userCritSfx() const override);

private:
    s32 _4c;
};

class JealousBassJamSessionB : public DefaultMonsterSkill {
public:
    JealousBassJamSessionB(u16 id, Unit* user);
    virtual ~JealousBassJamSessionB() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onAttack__22JealousBassJamSessionBP4Unit.inc", void onAttack(Unit* target) override);

private:
    s32 _4c;
};

class FiercePorkTrooperJump : public DefaultMonsterSkill {
public:
    FiercePorkTrooperJump(u16 id, Unit* user);
    virtual ~FiercePorkTrooperJump() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onAttack__21FiercePorkTrooperJumpP4Unit.inc", void onAttack(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onPlayAnim__21FiercePorkTrooperJumpP4Unitb.inc", void onPlayAnim(Unit* target, bool crit) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/action_150__21FiercePorkTrooperJump.inc", void action_150() override);
};

class RhinocerocketCharge : public DefaultMonsterSkill {
public:
    RhinocerocketCharge(u16 id, Unit* user);
    virtual ~RhinocerocketCharge() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/fire__19RhinocerocketCharge.inc", bool fire() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/playSfx__19RhinocerocketCharge.inc", void playSfx() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellUseMessage__19RhinocerocketCharge.inc", void tellUseMessage() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/action_150__19RhinocerocketCharge.inc", void action_150() override);

private:
    s32 _4c;
};

class MonsterAttack : public DefaultMonsterSkill {
public:
    MonsterAttack(u16 id, Unit* user);
    virtual ~MonsterAttack() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onAttack__13MonsterAttackP4Unit.inc", void onAttack(Unit* target) override);
};

class MaskedManLightningBolt : public DefaultMonsterSkill {
public:
    MaskedManLightningBolt(u16 id, Unit* user);
    virtual ~MaskedManLightningBolt() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/playAnim__22MaskedManLightningBolt.inc", void playAnim() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onAttack__22MaskedManLightningBoltP4Unit.inc", void onAttack(Unit* target) override);
};

class NewFassadMusicalHornAttack : public DefaultMonsterSkill {
public:
    NewFassadMusicalHornAttack(u16 id, Unit* user);
    virtual ~NewFassadMusicalHornAttack() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/userAttackSfx__C26NewFassadMusicalHornAttack.inc", u16 userAttackSfx() const override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/userCritSfx__C26NewFassadMusicalHornAttack.inc", u16 userCritSfx() const override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/userMissSfx__C26NewFassadMusicalHornAttack.inc", u16 userMissSfx() const override);
};

class MonsterPsiMagnetA : public DefaultMonsterSkill {
public:
    MonsterPsiMagnetA(u16 id, Unit* user);
    virtual ~MonsterPsiMagnetA() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/isResisted__17MonsterPsiMagnetAP4Unit.inc", bool isResisted(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellResisted__17MonsterPsiMagnetAP4Unit.inc", void tellResisted(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__17MonsterPsiMagnetAP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onPsiDamage__17MonsterPsiMagnetAP4Unit.inc", void onPsiDamage(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onPlayAnim__17MonsterPsiMagnetAP4Unitb.inc", void onPlayAnim(Unit* target, bool crit) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__17MonsterPsiMagnetAP4Unit.inc", void tellMissed(Unit* target) override);

private:
    s32 _4c;
};

class MonsterPkThunderA : public DefaultMonsterSkill {
public:
    MonsterPkThunderA(u16 id, Unit* user);
    virtual ~MonsterPkThunderA() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__17MonsterPkThunderAP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/playAnim__17MonsterPkThunderA.inc", void playAnim() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/action_a0__17MonsterPkThunderAP4Unit.inc", void action_a0(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__17MonsterPkThunderAP4Unit.inc", void tellMissed(Unit* target) override);
};

class MonsterPkLoveA : public DefaultMonsterSkill {
public:
    MonsterPkLoveA(u16 id, Unit* user);
    virtual ~MonsterPkLoveA() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/name__C14MonsterPkLoveA.inc", Msg name() const override);
};

class MonsterPkLoveO : public MonsterPkLoveA {
public:
    MonsterPkLoveO(u16 id, Unit* user);
    virtual ~MonsterPkLoveO() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/playAnim__14MonsterPkLoveO.inc", void playAnim() override);
};

class BatteryManJump : public DefaultMonsterSkill {
public:
    BatteryManJump(u16 id, Unit* user);
    virtual ~BatteryManJump() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/action_70__14BatteryManJump.inc", void action_70() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellUseMessage__14BatteryManJump.inc", void tellUseMessage() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/action_f8__14BatteryManJumpP4Unit.inc", void action_f8(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/action_150__14BatteryManJump.inc", void action_150() override);
};

class CarpetMonsterYankCarpet : public DefaultMonsterSkill {
public:
    CarpetMonsterYankCarpet(u16 id, Unit* user);
    virtual ~CarpetMonsterYankCarpet() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/isResisted__23CarpetMonsterYankCarpetP4Unit.inc", bool isResisted(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onInflictStatus__23CarpetMonsterYankCarpetP4Unit.inc", void onInflictStatus(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__23CarpetMonsterYankCarpetP4Unit.inc", void tellMissed(Unit* target) override);
};

class MonsterShieldA : public DefaultMonsterSkill {
public:
    MonsterShieldA(u16 id, Unit* user);
    virtual ~MonsterShieldA() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onInflictStatus__14MonsterShieldAP4Unit.inc", void onInflictStatus(Unit* target) override);
};

class MonsterPkFlash : public DefaultMonsterSkill {
public:
    MonsterPkFlash(u16 id, Unit* user);
    virtual ~MonsterPkFlash() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onInflictStatus__14MonsterPkFlashP4Unit.inc", void onInflictStatus(Unit* target) override);
};

class MonsterCounterA : public DefaultMonsterSkill {
public:
    MonsterCounterA(u16 id, Unit* user);
    virtual ~MonsterCounterA() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onInflictStatus__15MonsterCounterAP4Unit.inc", void onInflictStatus(Unit* target) override);
};

class MonsterPsiShieldA : public DefaultMonsterSkill {
public:
    MonsterPsiShieldA(u16 id, Unit* user);
    virtual ~MonsterPsiShieldA() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onInflictStatus__17MonsterPsiShieldAP4Unit.inc", void onInflictStatus(Unit* target) override);
};

class MonsterPsiCounterA : public DefaultMonsterSkill {
public:
    MonsterPsiCounterA(u16 id, Unit* user);
    virtual ~MonsterPsiCounterA() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onInflictStatus__18MonsterPsiCounterAP4Unit.inc", void onInflictStatus(Unit* target) override);
};

class MonsterPkFlash2nd : public DefaultMonsterSkill {
public:
    MonsterPkFlash2nd(u16 id, Unit* user);
    virtual ~MonsterPkFlash2nd() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onInflictStatus__17MonsterPkFlash2ndP4Unit.inc", void onInflictStatus(Unit* target) override);
};

class PowerUpSystem : public DefaultMonsterSkill {
public:
    PowerUpSystem(u16 id, Unit* user);
    virtual ~PowerUpSystem() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onInflictStatus__13PowerUpSystemP4Unit.inc", void onInflictStatus(Unit* target) override);
};

class PorkyCough : public DefaultMonsterSkill {
public:
    PorkyCough(u16 id, Unit* user);
    virtual ~PorkyCough() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onInflictStatus__10PorkyCoughP4Unit.inc", void onInflictStatus(Unit* target) override);
};

class PigmaskMajorTimeBomb : public DefaultMonsterSkill {
public:
    PigmaskMajorTimeBomb(u16 id, Unit* user);
    virtual ~PigmaskMajorTimeBomb() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__20PigmaskMajorTimeBombP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__20PigmaskMajorTimeBombP4Unit.inc", void tellMissed(Unit* target) override);
};

class MonsterHealingA : public DefaultMonsterSkill {
public:
    MonsterHealingA(u16 id, Unit* user);
    virtual ~MonsterHealingA() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onFail__15MonsterHealingAP4Unit.inc", void onFail(Unit* target) override);
};

class PaleGreenLight : public DefaultMonsterSkill {
public:
    PaleGreenLight(u16 id, Unit* user);
    virtual ~PaleGreenLight() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/isResisted__14PaleGreenLightP4Unit.inc", bool isResisted(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellResisted__14PaleGreenLightP4Unit.inc", void tellResisted(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onFail__14PaleGreenLightP4Unit.inc", void onFail(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/sub_080B2F94__14PaleGreenLight.inc", virtual void sub_080B2F94());
    ASM_FUNC("asm/non_matching/monsterskillImpl/sub_080B2F84__14PaleGreenLight.inc", virtual void sub_080B2F84());
};

class ShieldKiller : public DefaultMonsterSkill {
public:
    ShieldKiller(u16 id, Unit* user);
    virtual ~ShieldKiller() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onFail__12ShieldKillerP4Unit.inc", void onFail(Unit* target) override);
};

class MonsterTurnAround : public DefaultMonsterSkill {
public:
    MonsterTurnAround(u16 id, Unit* user);
    virtual ~MonsterTurnAround() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__17MonsterTurnAroundP4Unit.inc", void onSuccess(Unit* target) override);
};

class MonsterSkillF1 : public DefaultMonsterSkill {
public:
    MonsterSkillF1(u16 id, Unit* user);
    virtual ~MonsterSkillF1() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__14MonsterSkillF1P4Unit.inc", void onSuccess(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/action_150__14MonsterSkillF1.inc", void action_150() override);
};

class CallForHelp2nd : public DefaultMonsterSkill {
public:
    CallForHelp2nd(u16 id, Unit* user);
    virtual ~CallForHelp2nd() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/tellUseMessage__14CallForHelp2nd.inc", void tellUseMessage() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__14CallForHelp2ndP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__14CallForHelp2ndP4Unit.inc", void onSuccess(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__14CallForHelp2ndP4Unit.inc", void tellMissed(Unit* target) override);
};

class WalkingBushieGreeting : public DefaultMonsterSkill {
public:
    WalkingBushieGreeting(u16 id, Unit* user);
    virtual ~WalkingBushieGreeting() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__21WalkingBushieGreetingP4Unit.inc", void onSuccess(Unit* target) override);
};

class CallForHelp : public DefaultMonsterSkill {
public:
    CallForHelp(u16 id, Unit* user);
    virtual ~CallForHelp() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/tellUseMessage__11CallForHelp.inc", void tellUseMessage() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__11CallForHelpP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__11CallForHelpP4Unit.inc", void onSuccess(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__11CallForHelpP4Unit.inc", void tellMissed(Unit* target) override);
};

class DropFromCeiling : public DefaultMonsterSkill {
public:
    DropFromCeiling(u16 id, Unit* user);
    virtual ~DropFromCeiling() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/tellUseMessage__15DropFromCeiling.inc", void tellUseMessage() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__15DropFromCeilingP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__15DropFromCeilingP4Unit.inc", void onSuccess(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__15DropFromCeilingP4Unit.inc", void tellMissed(Unit* target) override);

private:
    bool _4c;
};

class PseudoorShutDoors : public DefaultMonsterSkill {
public:
    PseudoorShutDoors(u16 id, Unit* user);
    virtual ~PseudoorShutDoors() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__17PseudoorShutDoorsP4Unit.inc", void onSuccess(Unit* target) override);
};

class MonsterGetUp : public DefaultMonsterSkill {
public:
    MonsterGetUp(u16 id, Unit* user);
    virtual ~MonsterGetUp() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__12MonsterGetUpP4Unit.inc", void onSuccess(Unit* target) override);
};

class SoundAlarm : public DefaultMonsterSkill {
public:
    SoundAlarm(u16 id, Unit* user);
    virtual ~SoundAlarm() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/tellUseMessage__10SoundAlarm.inc", void tellUseMessage() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__10SoundAlarmP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__10SoundAlarmP4Unit.inc", void onSuccess(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__10SoundAlarmP4Unit.inc", void tellMissed(Unit* target) override);
};

class OhSoSnakeEmerge : public DefaultMonsterSkill {
public:
    OhSoSnakeEmerge(u16 id, Unit* user);
    virtual ~OhSoSnakeEmerge() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/tellUseMessage__15OhSoSnakeEmerge.inc", void tellUseMessage() override);
};

class SandLizardEatDungBeetle : public DefaultMonsterSkill {
public:
    SandLizardEatDungBeetle(u16 id, Unit* user);
    virtual ~SandLizardEatDungBeetle() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__23SandLizardEatDungBeetleP4Unit.inc", void onSuccess(Unit* target) override);
};

class GooeyGooSplit : public DefaultMonsterSkill {
public:
    GooeyGooSplit(u16 id, Unit* user);
    virtual ~GooeyGooSplit() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__13GooeyGooSplitP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__13GooeyGooSplitP4Unit.inc", void onSuccess(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__13GooeyGooSplitP4Unit.inc", void tellMissed(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/sub_080B231C__13GooeyGooSplit.inc", virtual void sub_080B231C());
};

class MonsterSkill156 : public DefaultMonsterSkill {
public:
    MonsterSkill156(u16 id, Unit* user);
    virtual ~MonsterSkill156() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__15MonsterSkill156P4Unit.inc", void onSuccess(Unit* target) override);
};

class SquawkingStickSqueak : public DefaultMonsterSkill {
public:
    SquawkingStickSqueak(u16 id, Unit* user);
    virtual ~SquawkingStickSqueak() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/tellUseMessage__20SquawkingStickSqueak.inc", void tellUseMessage() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__20SquawkingStickSqueakP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__20SquawkingStickSqueakP4Unit.inc", void onSuccess(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__20SquawkingStickSqueakP4Unit.inc", void tellMissed(Unit* target) override);
};

class CallForHelp3rd : public DefaultMonsterSkill {
public:
    CallForHelp3rd(u16 id, Unit* user);
    virtual ~CallForHelp3rd() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/tellUseMessage__14CallForHelp3rd.inc", void tellUseMessage() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__14CallForHelp3rdP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__14CallForHelp3rdP4Unit.inc", void onSuccess(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__14CallForHelp3rdP4Unit.inc", void tellMissed(Unit* target) override);
};

class PigtuniaSowSeeds : public DefaultMonsterSkill {
public:
    PigtuniaSowSeeds(u16 id, Unit* user);
    virtual ~PigtuniaSowSeeds() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/tellUseMessage__16PigtuniaSowSeeds.inc", void tellUseMessage() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__16PigtuniaSowSeedsP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__16PigtuniaSowSeedsP4Unit.inc", void onSuccess(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__16PigtuniaSowSeedsP4Unit.inc", void tellMissed(Unit* target) override);
};

class MonsterPkFreezeG : public DefaultMonsterSkill {
public:
    MonsterPkFreezeG(u16 id, Unit* user);
    virtual ~MonsterPkFreezeG() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/isResisted__16MonsterPkFreezeGP4Unit.inc", bool isResisted(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__16MonsterPkFreezeGP4Unit.inc", void onSuccess(Unit* target) override);
};

class MonsterLookOtherWay : public DefaultMonsterSkill {
public:
    MonsterLookOtherWay(u16 id, Unit* user);
    virtual ~MonsterLookOtherWay() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__19MonsterLookOtherWayP4Unit.inc", void onSuccess(Unit* target) override);
};

class MonsterSkill94 : public DefaultMonsterSkill {
public:
    MonsterSkill94(u16 id, Unit* user);
    virtual ~MonsterSkill94() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__14MonsterSkill94P4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__14MonsterSkill94P4Unit.inc", void onSuccess(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__14MonsterSkill94P4Unit.inc", void tellMissed(Unit* target) override);
};

class MonsterSixteenBeatAttack : public DefaultMonsterSkill {
public:
    MonsterSixteenBeatAttack(u16 id, Unit* user);
    virtual ~MonsterSixteenBeatAttack() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__24MonsterSixteenBeatAttackP4Unit.inc", void onSuccess(Unit* target) override);
};

class MarchingAttack : public DefaultMonsterSkill {
public:
    MarchingAttack(u16 id, Unit* user);
    virtual ~MarchingAttack() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__14MarchingAttackP4Unit.inc", void onSuccess(Unit* target) override);
};

class CallForHelp4th : public DefaultMonsterSkill {
public:
    CallForHelp4th(u16 id, Unit* user);
    virtual ~CallForHelp4th() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/tellUseMessage__14CallForHelp4th.inc", void tellUseMessage() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__14CallForHelp4thP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__14CallForHelp4thP4Unit.inc", void onSuccess(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__14CallForHelp4thP4Unit.inc", void tellMissed(Unit* target) override);
};

class CallForHelp5th : public DefaultMonsterSkill {
public:
    CallForHelp5th(u16 id, Unit* user);
    virtual ~CallForHelp5th() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/tellUseMessage__14CallForHelp5th.inc", void tellUseMessage() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__14CallForHelp5thP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__14CallForHelp5thP4Unit.inc", void onSuccess(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__14CallForHelp5thP4Unit.inc", void tellMissed(Unit* target) override);
};

class FiercePorkTrooperAngerMax : public DefaultMonsterSkill {
public:
    FiercePorkTrooperAngerMax(u16 id, Unit* user);
    virtual ~FiercePorkTrooperAngerMax() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__25FiercePorkTrooperAngerMaxP4Unit.inc", void onSuccess(Unit* target) override);
};

class MissMarshmallowTickedOff : public DefaultMonsterSkill {
public:
    MissMarshmallowTickedOff(u16 id, Unit* user);
    virtual ~MissMarshmallowTickedOff() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__24MissMarshmallowTickedOffP4Unit.inc", void onSuccess(Unit* target) override);
};

class MrGenetorFinishCharging : public DefaultMonsterSkill {
public:
    MrGenetorFinishCharging(u16 id, Unit* user);
    virtual ~MrGenetorFinishCharging() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/playAnim__23MrGenetorFinishCharging.inc", void playAnim() override);
};

class SoundAlarm2nd : public DefaultMonsterSkill {
public:
    SoundAlarm2nd(u16 id, Unit* user);
    virtual ~SoundAlarm2nd() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/tellUseMessage__13SoundAlarm2nd.inc", void tellUseMessage() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__13SoundAlarm2ndP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__13SoundAlarm2ndP4Unit.inc", void onSuccess(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__13SoundAlarm2ndP4Unit.inc", void tellMissed(Unit* target) override);
};

class ShortCircuited : public DefaultMonsterSkill {
public:
    ShortCircuited(u16 id, Unit* user);
    virtual ~ShortCircuited() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/playAnim__14ShortCircuited.inc", void playAnim() override);
};

class PigmaskCaptainRunOff : public DefaultMonsterSkill {
public:
    PigmaskCaptainRunOff(u16 id, Unit* user);
    virtual ~PigmaskCaptainRunOff() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__20PigmaskCaptainRunOffP4Unit.inc", void onSuccess(Unit* target) override);
};

class MagmanEruptPyreflies : public DefaultMonsterSkill {
public:
    MagmanEruptPyreflies(u16 id, Unit* user);
    virtual ~MagmanEruptPyreflies() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__20MagmanEruptPyrefliesP4Unit.inc", void onSuccess(Unit* target) override);
};

class BarrierPoseCrushed : public DefaultMonsterSkill {
public:
    BarrierPoseCrushed(u16 id, Unit* user);
    virtual ~BarrierPoseCrushed() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/tellUseMessage__18BarrierPoseCrushed.inc", void tellUseMessage() override);
};

class BarrierTrioDropPose : public DefaultMonsterSkill {
public:
    BarrierTrioDropPose(u16 id, Unit* user);
    virtual ~BarrierTrioDropPose() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/tellUseMessage__19BarrierTrioDropPose.inc", void tellUseMessage() override);
};

class StrikeBarrierPose : public DefaultMonsterSkill {
public:
    StrikeBarrierPose(u16 id, Unit* user);
    virtual ~StrikeBarrierPose() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__17StrikeBarrierPoseP4Unit.inc", void onSuccess(Unit* target) override);
};

class TLCTreeBabyBirds : public DefaultMonsterSkill {
public:
    TLCTreeBabyBirds(u16 id, Unit* user);
    virtual ~TLCTreeBabyBirds() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/tellUseMessage__16TLCTreeBabyBirds.inc", void tellUseMessage() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__16TLCTreeBabyBirdsP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__16TLCTreeBabyBirdsP4Unit.inc", void onSuccess(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__16TLCTreeBabyBirdsP4Unit.inc", void tellMissed(Unit* target) override);
};

class MechaStartBeeping : public DefaultMonsterSkill {
public:
    MechaStartBeeping(u16 id, Unit* user);
    virtual ~MechaStartBeeping() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__17MechaStartBeepingP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__17MechaStartBeepingP4Unit.inc", void onSuccess(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__17MechaStartBeepingP4Unit.inc", void tellMissed(Unit* target) override);
};

class MonsterSkill237 : public DefaultMonsterSkill {
public:
    MonsterSkill237(u16 id, Unit* user);
    virtual ~MonsterSkill237() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__15MonsterSkill237P4Unit.inc", void onSuccess(Unit* target) override);
};

class MiracleFassadEmitLight : public DefaultMonsterSkill {
public:
    MiracleFassadEmitLight(u16 id, Unit* user);
    virtual ~MiracleFassadEmitLight() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__22MiracleFassadEmitLightP4Unit.inc", void onSuccess(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__22MiracleFassadEmitLightP4Unit.inc", void tellMissed(Unit* target) override);
};

class SoundAlarm3rd : public DefaultMonsterSkill {
public:
    SoundAlarm3rd(u16 id, Unit* user);
    virtual ~SoundAlarm3rd() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/tellUseMessage__13SoundAlarm3rd.inc", void tellUseMessage() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/calcDidHit__13SoundAlarm3rdP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__13SoundAlarm3rdP4Unit.inc", void onSuccess(Unit* target) override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/tellMissed__13SoundAlarm3rdP4Unit.inc", void tellMissed(Unit* target) override);
};

class FireflyBuzzAround : public DefaultMonsterSkill {
public:
    FireflyBuzzAround(u16 id, Unit* user);
    virtual ~FireflyBuzzAround() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/tellUseMessage__17FireflyBuzzAround.inc", void tellUseMessage() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__17FireflyBuzzAroundP4Unit.inc", void onSuccess(Unit* target) override);
};

class CallForHelp6th : public DefaultMonsterSkill {
public:
    CallForHelp6th(u16 id, Unit* user);
    virtual ~CallForHelp6th() {}

    ASM_FUNC("asm/non_matching/monsterskillImpl/tellUseMessage__14CallForHelp6th.inc", void tellUseMessage() override);
    ASM_FUNC("asm/non_matching/monsterskillImpl/onSuccess__14CallForHelp6thP4Unit.inc", void onSuccess(Unit* target) override);
};

class MonsterSkillFactory {
public:
    static void init();
    static void put(u16 id, void* (*spawn)(u16 id, Unit* user));
    static void* create(u16 id, Unit* user);
};

FACTORY(DefaultMonsterSkill, (u16 id, Unit* user), (id, user));
FACTORY(ShootFlames, (u16 id, Unit* user), (id, user));
FACTORY(BloodSuck, (u16 id, Unit* user), (id, user));
FACTORY(SpinSomethingAround, (u16 id, Unit* user), (id, user));
FACTORY(OhSoSnakeDiveWater, (u16 id, Unit* user), (id, user));
FACTORY(PorkTankFireCannon, (u16 id, Unit* user), (id, user));
FACTORY(MechaTurtleMachineGun, (u16 id, Unit* user), (id, user));
FACTORY(HPSucker, (u16 id, Unit* user), (id, user));
FACTORY(MrGenetorDischargeZap, (u16 id, Unit* user), (id, user));
FACTORY(FishRoeManLeapMouth, (u16 id, Unit* user), (id, user));
FACTORY(MasterEddyWhirlpool, (u16 id, Unit* user), (id, user));
FACTORY(ExplosiveBlast, (u16 id, Unit* user), (id, user));
FACTORY(PigmaskMajorThrowBomb, (u16 id, Unit* user), (id, user));
FACTORY(NKCyborgEndOfCenturyBeam, (u16 id, Unit* user), (id, user));
FACTORY(MonsterComboAttack, (u16 id, Unit* user), (id, user));
FACTORY(LordPassionThrowEverything, (u16 id, Unit* user), (id, user));
FACTORY(ClaymanCrashDown, (u16 id, Unit* user), (id, user));
FACTORY(JealousBassJamSessionA, (u16 id, Unit* user), (id, user));
FACTORY(JealousBassJamSessionB, (u16 id, Unit* user), (id, user));
FACTORY(FiercePorkTrooperJump, (u16 id, Unit* user), (id, user));
FACTORY(RhinocerocketCharge, (u16 id, Unit* user), (id, user));
FACTORY(MonsterAttack, (u16 id, Unit* user), (id, user));
FACTORY(MaskedManLightningBolt, (u16 id, Unit* user), (id, user));
FACTORY(NewFassadMusicalHornAttack, (u16 id, Unit* user), (id, user));
FACTORY(MonsterPsiMagnetA, (u16 id, Unit* user), (id, user));
FACTORY(MonsterPkThunderA, (u16 id, Unit* user), (id, user));
FACTORY(MonsterPkLoveA, (u16 id, Unit* user), (id, user));
FACTORY(MonsterPkLoveO, (u16 id, Unit* user), (id, user));
FACTORY(BatteryManJump, (u16 id, Unit* user), (id, user));
FACTORY(CarpetMonsterYankCarpet, (u16 id, Unit* user), (id, user));
FACTORY(MonsterShieldA, (u16 id, Unit* user), (id, user));
FACTORY(MonsterPkFlash, (u16 id, Unit* user), (id, user));
FACTORY(MonsterCounterA, (u16 id, Unit* user), (id, user));
FACTORY(MonsterPsiShieldA, (u16 id, Unit* user), (id, user));
FACTORY(MonsterPsiCounterA, (u16 id, Unit* user), (id, user));
FACTORY(MonsterPkFlash2nd, (u16 id, Unit* user), (id, user));
FACTORY(PowerUpSystem, (u16 id, Unit* user), (id, user));
FACTORY(PorkyCough, (u16 id, Unit* user), (id, user));
FACTORY(PigmaskMajorTimeBomb, (u16 id, Unit* user), (id, user));
FACTORY(MonsterHealingA, (u16 id, Unit* user), (id, user));
FACTORY(PaleGreenLight, (u16 id, Unit* user), (id, user));
FACTORY(ShieldKiller, (u16 id, Unit* user), (id, user));
FACTORY(MonsterTurnAround, (u16 id, Unit* user), (id, user));
FACTORY(MonsterSkillF1, (u16 id, Unit* user), (id, user));
FACTORY(CallForHelp2nd, (u16 id, Unit* user), (id, user));
FACTORY(WalkingBushieGreeting, (u16 id, Unit* user), (id, user));
FACTORY(CallForHelp, (u16 id, Unit* user), (id, user));
FACTORY(DropFromCeiling, (u16 id, Unit* user), (id, user));
FACTORY(PseudoorShutDoors, (u16 id, Unit* user), (id, user));
FACTORY(MonsterGetUp, (u16 id, Unit* user), (id, user));
FACTORY(SoundAlarm, (u16 id, Unit* user), (id, user));
FACTORY(OhSoSnakeEmerge, (u16 id, Unit* user), (id, user));
FACTORY(SandLizardEatDungBeetle, (u16 id, Unit* user), (id, user));
FACTORY(GooeyGooSplit, (u16 id, Unit* user), (id, user));
FACTORY(MonsterSkill156, (u16 id, Unit* user), (id, user));
FACTORY(SquawkingStickSqueak, (u16 id, Unit* user), (id, user));
FACTORY(CallForHelp3rd, (u16 id, Unit* user), (id, user));
FACTORY(PigtuniaSowSeeds, (u16 id, Unit* user), (id, user));
FACTORY(MonsterPkFreezeG, (u16 id, Unit* user), (id, user));
FACTORY(MonsterLookOtherWay, (u16 id, Unit* user), (id, user));
FACTORY(MonsterSkill94, (u16 id, Unit* user), (id, user));
FACTORY(MonsterSixteenBeatAttack, (u16 id, Unit* user), (id, user));
FACTORY(MarchingAttack, (u16 id, Unit* user), (id, user));
FACTORY(CallForHelp4th, (u16 id, Unit* user), (id, user));
FACTORY(CallForHelp5th, (u16 id, Unit* user), (id, user));
FACTORY(FiercePorkTrooperAngerMax, (u16 id, Unit* user), (id, user));
FACTORY(MissMarshmallowTickedOff, (u16 id, Unit* user), (id, user));
FACTORY(MrGenetorFinishCharging, (u16 id, Unit* user), (id, user));
FACTORY(SoundAlarm2nd, (u16 id, Unit* user), (id, user));
FACTORY(ShortCircuited, (u16 id, Unit* user), (id, user));
FACTORY(PigmaskCaptainRunOff, (u16 id, Unit* user), (id, user));
FACTORY(MagmanEruptPyreflies, (u16 id, Unit* user), (id, user));
FACTORY(BarrierPoseCrushed, (u16 id, Unit* user), (id, user));
FACTORY(BarrierTrioDropPose, (u16 id, Unit* user), (id, user));
FACTORY(StrikeBarrierPose, (u16 id, Unit* user), (id, user));
FACTORY(TLCTreeBabyBirds, (u16 id, Unit* user), (id, user));
FACTORY(MechaStartBeeping, (u16 id, Unit* user), (id, user));
FACTORY(MonsterSkill237, (u16 id, Unit* user), (id, user));
FACTORY(MiracleFassadEmitLight, (u16 id, Unit* user), (id, user));
FACTORY(SoundAlarm3rd, (u16 id, Unit* user), (id, user));
FACTORY(FireflyBuzzAround, (u16 id, Unit* user), (id, user));
FACTORY(CallForHelp6th, (u16 id, Unit* user), (id, user));

inline DefaultMonsterSkill::DefaultMonsterSkill(u16 id, Unit* user) : MonsterSkill(id, user) {}
inline ShootFlames::ShootFlames(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline BloodSuck::BloodSuck(u16 id, Unit* user) : DefaultMonsterSkill(id, user), _4c(0) {}
inline SpinSomethingAround::SpinSomethingAround(u16 id, Unit* user) : DefaultMonsterSkill(id, user), _4c(0) {}
inline OhSoSnakeDiveWater::OhSoSnakeDiveWater(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline PorkTankFireCannon::PorkTankFireCannon(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MechaTurtleMachineGun::MechaTurtleMachineGun(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline HPSucker::HPSucker(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MrGenetorDischargeZap::MrGenetorDischargeZap(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline FishRoeManLeapMouth::FishRoeManLeapMouth(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MasterEddyWhirlpool::MasterEddyWhirlpool(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline ExplosiveBlast::ExplosiveBlast(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline PigmaskMajorThrowBomb::PigmaskMajorThrowBomb(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline NKCyborgEndOfCenturyBeam::NKCyborgEndOfCenturyBeam(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterComboAttack::MonsterComboAttack(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline LordPassionThrowEverything::LordPassionThrowEverything(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline ClaymanCrashDown::ClaymanCrashDown(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline JealousBassJamSessionA::JealousBassJamSessionA(u16 id, Unit* user) : DefaultMonsterSkill(id, user), _4c(0) {}
inline JealousBassJamSessionB::JealousBassJamSessionB(u16 id, Unit* user) : DefaultMonsterSkill(id, user), _4c(0) {}
inline FiercePorkTrooperJump::FiercePorkTrooperJump(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline RhinocerocketCharge::RhinocerocketCharge(u16 id, Unit* user) : DefaultMonsterSkill(id, user), _4c(0) {}
inline MonsterAttack::MonsterAttack(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MaskedManLightningBolt::MaskedManLightningBolt(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline NewFassadMusicalHornAttack::NewFassadMusicalHornAttack(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterPsiMagnetA::MonsterPsiMagnetA(u16 id, Unit* user) : DefaultMonsterSkill(id, user), _4c(0) {}
inline MonsterPkThunderA::MonsterPkThunderA(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterPkLoveA::MonsterPkLoveA(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterPkLoveO::MonsterPkLoveO(u16 id, Unit* user) : MonsterPkLoveA(id, user) {}
inline BatteryManJump::BatteryManJump(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline CarpetMonsterYankCarpet::CarpetMonsterYankCarpet(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterShieldA::MonsterShieldA(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterPkFlash::MonsterPkFlash(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterCounterA::MonsterCounterA(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterPsiShieldA::MonsterPsiShieldA(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterPsiCounterA::MonsterPsiCounterA(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterPkFlash2nd::MonsterPkFlash2nd(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline PowerUpSystem::PowerUpSystem(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline PorkyCough::PorkyCough(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline PigmaskMajorTimeBomb::PigmaskMajorTimeBomb(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterHealingA::MonsterHealingA(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline PaleGreenLight::PaleGreenLight(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline ShieldKiller::ShieldKiller(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterTurnAround::MonsterTurnAround(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterSkillF1::MonsterSkillF1(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline CallForHelp2nd::CallForHelp2nd(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline WalkingBushieGreeting::WalkingBushieGreeting(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline CallForHelp::CallForHelp(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline DropFromCeiling::DropFromCeiling(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {
    _4c = randS32(0, 99) < gUnknown_080F9558[sub_08072DFC()];
}
inline PseudoorShutDoors::PseudoorShutDoors(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterGetUp::MonsterGetUp(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline SoundAlarm::SoundAlarm(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline OhSoSnakeEmerge::OhSoSnakeEmerge(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline SandLizardEatDungBeetle::SandLizardEatDungBeetle(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline GooeyGooSplit::GooeyGooSplit(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterSkill156::MonsterSkill156(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline SquawkingStickSqueak::SquawkingStickSqueak(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline CallForHelp3rd::CallForHelp3rd(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline PigtuniaSowSeeds::PigtuniaSowSeeds(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterPkFreezeG::MonsterPkFreezeG(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterLookOtherWay::MonsterLookOtherWay(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterSkill94::MonsterSkill94(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterSixteenBeatAttack::MonsterSixteenBeatAttack(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MarchingAttack::MarchingAttack(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline CallForHelp4th::CallForHelp4th(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline CallForHelp5th::CallForHelp5th(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline FiercePorkTrooperAngerMax::FiercePorkTrooperAngerMax(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MissMarshmallowTickedOff::MissMarshmallowTickedOff(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MrGenetorFinishCharging::MrGenetorFinishCharging(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline SoundAlarm2nd::SoundAlarm2nd(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline ShortCircuited::ShortCircuited(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline PigmaskCaptainRunOff::PigmaskCaptainRunOff(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MagmanEruptPyreflies::MagmanEruptPyreflies(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline BarrierPoseCrushed::BarrierPoseCrushed(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline BarrierTrioDropPose::BarrierTrioDropPose(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline StrikeBarrierPose::StrikeBarrierPose(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline TLCTreeBabyBirds::TLCTreeBabyBirds(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MechaStartBeeping::MechaStartBeeping(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MonsterSkill237::MonsterSkill237(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline MiracleFassadEmitLight::MiracleFassadEmitLight(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline SoundAlarm3rd::SoundAlarm3rd(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline FireflyBuzzAround::FireflyBuzzAround(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}
inline CallForHelp6th::CallForHelp6th(u16 id, Unit* user) : DefaultMonsterSkill(id, user) {}

#endif  // BATTLE_MONSTERSKILL_IMPL_H
