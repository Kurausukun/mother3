#ifndef BATTLE_PSI_IMPL_H
#define BATTLE_PSI_IMPL_H

#include "battle/monster.h"
#include "battle/psi.h"
#include "enums.h"
#include "factory.h"

extern "C" s32 sub_0807066C(s32, s32);
extern "C" void playSound(u16);
extern "C" bool isMonsterVariant(Unit*, u16);
extern "C" void PlayAnimation(u16, Unit*, Unit*);

class DefaultPsi : public Psi {
public:
    DefaultPsi(u16 id, Unit* user);
    virtual ~DefaultPsi() {}

    void tellResisted(Unit* target) override {
        if (isMonsterVariant(target, Monster::BarrierTrio) == true &&
            target->getElementWeakness(element()) <= 0) {
            playSound(0x50A);
            PlayAnimation(Animation::WhiteFlash, target, target);

            // The Barrier Pose made the [FMT_ARG0] dissipate![END]
            action_160(0x4F3, name()).print(Color::Black(), true);
            return;
        }

        Action::tellResisted(target);
    }

    s32 hitChance() const override {
        s32 chance = Psi::hitChance();

        if (chance < 100) {
            if (getUser()->hasStatus(Status::Crying) == true) {
                if (effect() == EffectType::Damage || effect() == EffectType::Attack) {
                    chance = sub_0807066C(chance * 60, 100);
                }
            }
        }
        return chance;
    }
};

class PkThunderAB : public DefaultPsi {
public:
    PkThunderAB(u16 id, Unit* user);
    virtual ~PkThunderAB() {}

    ASM_FUNC("asm/non_matching/psiImpl/playAnim__11PkThunderAB.inc", void playAnim() override);
    ASM_FUNC("asm/non_matching/psiImpl/action_a0__11PkThunderABP4Unit.inc", void action_a0(Unit* target) override);
    ASM_FUNC("asm/non_matching/psiImpl/calcDidHit__11PkThunderABP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/psiImpl/tellMissed__11PkThunderABP4Unit.inc", void tellMissed(Unit* target) override);
    ASM_FUNC("asm/non_matching/psiImpl/onPlayAnim__11PkThunderABP4Unitb.inc", void onPlayAnim(Unit* target, bool crit) override);
};

class PkThunderGO : public DefaultPsi {
public:
    PkThunderGO(u16 id, Unit* user);
    virtual ~PkThunderGO() {}

    ASM_FUNC("asm/non_matching/psiImpl/playAnim__11PkThunderGO.inc", void playAnim() override);
    ASM_FUNC("asm/non_matching/psiImpl/action_a0__11PkThunderGOP4Unit.inc", void action_a0(Unit* target) override);
    ASM_FUNC("asm/non_matching/psiImpl/calcDidHit__11PkThunderGOP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/psiImpl/tellMissed__11PkThunderGOP4Unit.inc", void tellMissed(Unit* target) override);
    ASM_FUNC("asm/non_matching/psiImpl/onPlayAnim__11PkThunderGOP4Unitb.inc", void onPlayAnim(Unit* target, bool crit) override);
};

class PkGround : public DefaultPsi {
public:
    PkGround(u16 id, Unit* user);
    virtual ~PkGround() {}

    ASM_FUNC("asm/non_matching/psiImpl/playAnim__8PkGround.inc", void playAnim() override);
    ASM_FUNC("asm/non_matching/psiImpl/calcDidHit__8PkGroundP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/psiImpl/onPsiDamage__8PkGroundP4Unit.inc", void onPsiDamage(Unit* target) override);
};

class PsiMagnet : public DefaultPsi {
public:
    PsiMagnet(u16 id, Unit* user);
    virtual ~PsiMagnet() {}

    ASM_FUNC("asm/non_matching/psiImpl/isResisted__9PsiMagnetP4Unit.inc", bool isResisted(Unit* target) override);
    ASM_FUNC("asm/non_matching/psiImpl/tellResisted__9PsiMagnetP4Unit.inc", void tellResisted(Unit* target) override);
    ASM_FUNC("asm/non_matching/psiImpl/calcDidHit__9PsiMagnetP4Unit.inc", u8 calcDidHit(Unit* target) override);
    ASM_FUNC("asm/non_matching/psiImpl/onPsiDamage__9PsiMagnetP4Unit.inc", void onPsiDamage(Unit* target) override);
    ASM_FUNC("asm/non_matching/psiImpl/tellMissed__9PsiMagnetP4Unit.inc", void tellMissed(Unit* target) override);
    ASM_FUNC("asm/non_matching/psiImpl/onPlayAnim__9PsiMagnetP4Unitb.inc", void onPlayAnim(Unit* target, bool crit) override);
    ASM_FUNC("asm/non_matching/psiImpl/action_150__9PsiMagnet.inc", void action_150() override);

private:
    s32 _4c;
};

class LifeupG : public DefaultPsi {
public:
    LifeupG(u16 id, Unit* user);
    virtual ~LifeupG() {}

    ASM_FUNC("asm/non_matching/psiImpl/onNoEffect__7LifeupGP4Unit.inc", void onNoEffect(Unit* target) override);
};

class PkFlash : public DefaultPsi {
public:
    PkFlash(u16 id, Unit* user);
    virtual ~PkFlash() {}

    ASM_FUNC("asm/non_matching/psiImpl/onInflictStatus__7PkFlashP4Unit.inc", void onInflictStatus(Unit* target) override);
    ASM_FUNC("asm/non_matching/psiImpl/sub_080BCA88__7PkFlashP4Unit.inc", virtual void sub_080BCA88(Unit* target));
};

class Shield : public DefaultPsi {
public:
    Shield(u16 id, Unit* user);
    virtual ~Shield() {}

    ASM_FUNC("asm/non_matching/psiImpl/onInflictStatus__6ShieldP4Unit.inc", void onInflictStatus(Unit* target) override);
};

class Counter : public DefaultPsi {
public:
    Counter(u16 id, Unit* user);
    virtual ~Counter() {}

    ASM_FUNC("asm/non_matching/psiImpl/onInflictStatus__7CounterP4Unit.inc", void onInflictStatus(Unit* target) override);
};

class PsiShield : public DefaultPsi {
public:
    PsiShield(u16 id, Unit* user);
    virtual ~PsiShield() {}

    ASM_FUNC("asm/non_matching/psiImpl/onInflictStatus__9PsiShieldP4Unit.inc", void onInflictStatus(Unit* target) override);
};

class PsiCounter : public DefaultPsi {
public:
    PsiCounter(u16 id, Unit* user);
    virtual ~PsiCounter() {}

    ASM_FUNC("asm/non_matching/psiImpl/onInflictStatus__10PsiCounterP4Unit.inc", void onInflictStatus(Unit* target) override);
};

class HealingA : public DefaultPsi {
public:
    HealingA(u16 id, Unit* user);
    virtual ~HealingA() {}

    ASM_FUNC("asm/non_matching/psiImpl/onFail__8HealingAP4Unit.inc", void onFail(Unit* target) override);
};

class HealingB : public DefaultPsi {
public:
    HealingB(u16 id, Unit* user);
    virtual ~HealingB() {}

    ASM_FUNC("asm/non_matching/psiImpl/onFail__8HealingBP4Unit.inc", void onFail(Unit* target) override);
};

class HealingGO : public DefaultPsi {
public:
    HealingGO(u16 id, Unit* user);
    virtual ~HealingGO() {}

    ASM_FUNC("asm/non_matching/psiImpl/onFail__9HealingGOP4Unit.inc", void onFail(Unit* target) override);
};

class PsiFactory {
public:
    static void init();
    static void put(u16 id, void* (*spawn)(u16 id, Unit* user));
    static void* create(u16 id, Unit* user);
};

FACTORY(DefaultPsi, (u16 id, Unit* user), (id, user));
FACTORY(PkThunderAB, (u16 id, Unit* user), (id, user));
FACTORY(PkThunderGO, (u16 id, Unit* user), (id, user));
FACTORY(PkGround, (u16 id, Unit* user), (id, user));
FACTORY(PsiMagnet, (u16 id, Unit* user), (id, user));
FACTORY(LifeupG, (u16 id, Unit* user), (id, user));
FACTORY(PkFlash, (u16 id, Unit* user), (id, user));
FACTORY(Shield, (u16 id, Unit* user), (id, user));
FACTORY(Counter, (u16 id, Unit* user), (id, user));
FACTORY(PsiShield, (u16 id, Unit* user), (id, user));
FACTORY(PsiCounter, (u16 id, Unit* user), (id, user));
FACTORY(HealingA, (u16 id, Unit* user), (id, user));
FACTORY(HealingB, (u16 id, Unit* user), (id, user));
FACTORY(HealingGO, (u16 id, Unit* user), (id, user));

inline DefaultPsi::DefaultPsi(u16 id, Unit* user) : Psi(id, user) {}
inline PkThunderAB::PkThunderAB(u16 id, Unit* user) : DefaultPsi(id, user) {}
inline PkThunderGO::PkThunderGO(u16 id, Unit* user) : DefaultPsi(id, user) {}
inline PkGround::PkGround(u16 id, Unit* user) : DefaultPsi(id, user) {}
inline PsiMagnet::PsiMagnet(u16 id, Unit* user) : DefaultPsi(id, user), _4c(0) {}
inline LifeupG::LifeupG(u16 id, Unit* user) : DefaultPsi(id, user) {}
inline PkFlash::PkFlash(u16 id, Unit* user) : DefaultPsi(id, user) {}
inline Shield::Shield(u16 id, Unit* user) : DefaultPsi(id, user) {}
inline Counter::Counter(u16 id, Unit* user) : DefaultPsi(id, user) {}
inline PsiShield::PsiShield(u16 id, Unit* user) : DefaultPsi(id, user) {}
inline PsiCounter::PsiCounter(u16 id, Unit* user) : DefaultPsi(id, user) {}
inline HealingA::HealingA(u16 id, Unit* user) : DefaultPsi(id, user) {}
inline HealingB::HealingB(u16 id, Unit* user) : DefaultPsi(id, user) {}
inline HealingGO::HealingGO(u16 id, Unit* user) : DefaultPsi(id, user) {}

#endif  // BATTLE_PSI_IMPL_H
