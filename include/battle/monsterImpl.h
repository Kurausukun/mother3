#ifndef BATTLE_MONSTER_IMPL_H
#define BATTLE_MONSTER_IMPL_H

#include "battle.h"
#include "battle/action.h"
#include "battle/monster.h"
#include "battle/player.h"
#include "enums.h"
#include "factory.h"

extern const ClockData callback_unitturnbegin_DefaultMonster;
extern const ClockData callback_unitturnend_DefaultMonster;

extern "C" Action* getMonsterSkill(u32, Unit*);
extern s32 gUnknown_080F8E6C[];
extern "C" s32 sub_0807066C(s32, s32);
extern "C" void sub_0805CD30(u16, u16, u16);
extern "C" void playSound(u16);
extern "C" void hitPlayer(Unit*, u32, u32);
extern "C" bool triggerMonsterSkill(Action*);
s32 sub_08072DFC();
Monster* sub_08072E18(s32);
extern "C" bool sub_080742EC(Action*, Monster*);
extern "C" u8 IsMonsterSkillAndType(Action*, u32);
extern "C" bool IsGoodsAndType(Action*, u32);
extern "C" s32 GetMonsterCount();
extern "C" Unit* GetMonster(s32);
extern "C" bool sub_08073E3C(Unit*, u32, u32);

class DefaultMonster : public Monster {
public:
    DefaultMonster(u16 idx, u16 id);
    virtual ~DefaultMonster() override {}

    NAKED virtual void monster_3c8() {}
    NAKED virtual void monster_3d0() {}
    NAKED virtual void monster_3d8() {}
    NAKED virtual void monster_3e0() {}
    NAKED virtual void monster_3e8() {}

    virtual void monster_3f0(Unit* unit) {}
    virtual void monster_3f8(Unit* unit) {}

    Action* calcAction() override {
        if (numSkills() > 0) {
            return getMonsterSkill(getSkill(randS32(0, numSkills() - 1)), this);
        }
        return NULL;
    }

    bool onAction(Action* a) override {
        if (isBackTurned() == true) {
            return false;
        }
        if (isFriendlyFire() == true) {
            return false;
        }
        if (isStrangeStatus() == true) {
            return false;
        }
        if (Unit::onAction(a) == true) {
            mLastAction = a->id();
            mActionCount++;
            return true;
        }
        return false;
    }

    virtual bool isBackTurned() {
        if (hasBackSprite() == true && surprised() == true) {
            return triggerMonsterSkill(getMonsterSkill(0x1, this));
        }
        return false;
    }

    virtual bool isFriendlyFire() {
        for (int i = 0; i < sub_08072DFC(); i++) {
            Monster* m = sub_08072E18(i);
            if (m != this && m->hasStatus(Status::Smelly) == true) {
                return sub_080742EC(getMonsterSkill(0xb3, this), m);
            }
        }
        return false;
    }

    virtual bool isStrangeStatus() {
        if (randS32(0, 99) < gUnknown_080F8E6C[getStatusTypeCount(Status::Strange)]) {
            findStatus(Status::Strange)->activeMsg().print(Color::Black(), true);
            if (level() < 20) {
                triggerMonsterSkill(getMonsterSkill(0x1b6, this));
            } else if (level() < 40) {
                triggerMonsterSkill(getMonsterSkill(0x1b7, this));
            } else {
                triggerMonsterSkill(getMonsterSkill(0x1b8, this));
            }
            return true;
        }
        return false;
    }

    void unit_f0(Action* a1) override {
        if (sub_080726B8() != true) {
            Unit::unit_f0(a1);
        }
    }

    void alertActionReceive(Action* a1) override {
        if (sub_080726B8() != true) {
            Unit::alertActionReceive(a1);
        }
    }

    void onActionReceive(Action* a1) override {
        Unit::onActionReceive(a1);

        if (hpReal() > 0 && a1->effect() == EffectType::Attack &&
            hasStatus(Status::Electrocuted) == true) {
            setsleep(20);
            findStatus(Status::Electrocuted)->activeMsg().print(Color::Black(), true);
            playSound(0x64e);
            PlayAnimation(Animation::YellowFlash, this, this);
            hitPlayer(a1->getUser(), 0x14, 1);
            PlayAnimation(Animation::NoEffect, a1->getUser(), a1->getUser());
            // [FMT_ARG0] received an electric shock!
            ROMStrFmt(0x27c, a1->getUser()->name(), Msg(), Msg()).print(Color::Black(), true);
        }
    }

    void unit_100(Action* a1) override {
        if (sub_080726B8() != true) {
            Unit::unit_100(a1);
        }
    }

    u32 scaledExperience() override {
        s32 base = Monster::scaledExperience();
        if (hasStatus(Status::NoExp) == true) {
            base = 0;
        }
        if (hasStatus(Status::ParamsUp) == true) {
            base *= 2;
        }
        if (hasStatus(Status::ParamsDown) == true) {
            base /= 2;
        }
        return base;
    }

    void monster_300(s32 a1) override {
        Monster::monster_300(a1);
        sub_0805CD30(id(), surprised() != 0, true);
    }

    virtual void setActionCount(u32 value) { mActionCount = value; }

    virtual s32 numActionsDone() { return mActionCount; }

    virtual u16 lastAction() { return mLastAction; }

    virtual s32 getHealthPercent(s32 value) { return sub_0807066C(maxHP() * value, 100); }

    /*{
        s32 rand = randS32_(0, 99);
        s32 prob = 50;
        return getMonsterSkill(rand < prob ? 0x27E : 0x27F, this);
    }*/

    /*{
        (void)max(1, value); // WHAT THE F BRO
        Monster::setHP(max(1, value));
    }*/

    u16 mLastAction;
    u32 mActionCount;
};

class ReconstructedCaribou : public DefaultMonster {
public:
    ReconstructedCaribou(u16 idx, u16 id);
    virtual ~ReconstructedCaribou() override {}

    Action* calcAction() override {
        if (lastAction() == 0x12f) {
            return getMonsterSkill(0x12d, this);
        }
        s32 chance = 50;
        return getMonsterSkill(randS32_(0, 99) < chance ? 0x12c : 0x12f, this);
    }
};

class MechaDrago : public DefaultMonster {
public:
    MechaDrago(u16 idx, u16 id);
    virtual ~MechaDrago() override {}

    void onKill() override {
        triggerMonsterSkill(getMonsterSkill(0x96, this));
        sub_08080F54();
    }

    Action* calcAction() override {
        s32 prob1 = 50;
        s32 prob2 = 33;
        s32 prob3 = 66;
        s32 val;

        if (hpReal() < getHealthPercent(70) && mFlameShotCount == 0) {
            return getMonsterSkill(0x132, this);
        }
        if (hpReal() < getHealthPercent(30) && mFlameShotCount < 2) {
            return getMonsterSkill(0x132, this);
        }

        if (mWarCryCount != 0) {
            s32 chance = randS32_(0, 99);
            return getMonsterSkill(chance < prob1 ? 0x130 : 0x131, this);
        }

        s32 chance = randS32_(0, 99);
        val = 0x130;
        if (chance >= prob2) {
            val = chance < prob3 ? 0x131 : 0x133;
        }
        return getMonsterSkill(val, this);
    }

    bool onAction(Action* a1) override {
        if (DefaultMonster::onAction(a1) == false) {
            return false;
        }
        if (IsMonsterSkillAndType(a1, 0x133) == true) {
            mWarCryCount++;
        }
        if (IsMonsterSkillAndType(a1, 0x132) == true) {
            mFlameShotCount++;
        }
        return true;
    }

    void onActionReceive(Action* a1) override {
        DefaultMonster::onActionReceive(a1);
        if (hpReal() > 0 && IsGoodsAndType(a1, ItemDragoFang) == true) {
            onUseFang(1, false);
        }
    }

    virtual bool onUseFang(u32 value, bool force) {
        if (mPlayerUsedFang != value || force == true) {
            mPlayerUsedFang = value;
            setActionCount(0);
            return true;
        }
        return false;
    }

    s32 getElementWeakness(u32 idx) const override {
        if (mPlayerUsedFang != 0) {
            return DefaultMonster::getElementWeakness(idx);
        }
        return 0;
    }

    u8 mWarCryCount;
    u8 mFlameShotCount;
    u32 mPlayerUsedFang;
};

class BakedYammonster : public DefaultMonster {
public:
    BakedYammonster(u16 idx, u16 id);
    virtual ~BakedYammonster() override {}

    Action* calcAction() override {
        s32 prob1 = 50;
        s32 prob2 = 33;
        s32 prob3 = 66;
        s32 val;

        if (lastAction() == 0xc2) {
            return getMonsterSkill(0x1d, this);
        }

        if (mScaryFaceCount > 0) {
            s32 chance = randS32_(0, 99);
            return getMonsterSkill(chance < prob1 ? 2 : 0xc2, this);
        }
        s32 chance = randS32_(0, 99);
        val = 2;
        if (chance >= prob2) {
            val = chance < prob3 ? 0x84 : 0xc2;
        }
        return getMonsterSkill(val, this);
    }

    bool onAction(Action* a1) override {
        if (DefaultMonster::onAction(a1) == false) {
            return false;
        }
        if (IsMonsterSkillAndType(a1, 0x84) == true) {
            mScaryFaceCount++;
        }
        return true;
    }

    s32 mScaryFaceCount;
};

class SootDumpling : public DefaultMonster {
public:
    SootDumpling(u16 idx, u16 id);
    virtual ~SootDumpling() override {}

    Action* calcAction() override {
        s32 prob1 = 65;
        s32 prob2 = 40;
        s32 prob3 = 70;
        s32 v4;

        if (numActionsDone() < 1) {
            s32 chance = randS32_(0, 99);
            return getMonsterSkill(chance < prob1 ? 2 : 55, this);
        }

        s32 chance = randS32_(0, 99);
        v4 = 2;
        if (chance >= prob2) {
            v4 = chance < prob3 ? 55 : 241;
        }
        return getMonsterSkill(v4, this);
    }
};

class PotatoBug : public DefaultMonster {
public:
    PotatoBug(u16 idx, u16 id);
    virtual ~PotatoBug() override {}

    Action* calcAction() override {
        s32 prob2 = 70;
        s32 prob3 = 85;
        s32 rand;

        for (int i = 0; i < GetMonsterCount(); i++) {
            if (GetMonster(i)->hpReal() < GetMonster(i)->maxHP() / 2 && randS32(0, 99) < 30) {
                return getMonsterSkill(0x9f, this);
            }
        }
        if (GetMonsterCount() > 2 || (rand = randS32_(0, 99)) < prob2) {
            return getMonsterSkill(2, this);
        }
        if (rand >= prob3) {
            return getMonsterSkill(0x22, this);
        }
        return getMonsterSkill(0x20e, this);
    }
};

class WalkingBushie : public DefaultMonster {
public:
    WalkingBushie(u16 idx, u16 id);
    virtual ~WalkingBushie() override {}

    Action* calcAction() override {
        s32 prob1 = 40;

        for (int i = 0; i < sub_08072A88(); i++) {
            Unit* m = sub_08072AA4(i);
            if (m->hasStatus(Status::Poison) == true || m->hasStatus(Status::Numb) == true ||
                m->hasStatus(Status::Sleep) == true || m->hasStatus(Status::Strange) == true ||
                m->hasStatus(Status::Crying) == true || m->hasStatus(Status::Forgetful) == true ||
                m->hasStatus(Status::Nauseous) == true || m->hasStatus(Status::Fleas) == true) {
                return getMonsterSkill(0x208, this);
            }
        }
        for (int i = 0; i < sub_08072A88(); i++) {
            Unit* m = sub_08072AA4(i);
            if (m->hpReal() < m->maxHP()) {
                return getMonsterSkill(0x207, this);
            }
        }
        if (numActionsDone() > 1) {
            return getMonsterSkill(0x209, this);
        }
        s32 chance = randS32_(0, 99);
        if (chance >= prob1) {
            return getMonsterSkill(0xe1, this);
        }
        return getMonsterSkill(0x7f, this);
    }

    bool monster_2c8(Action* a) override {
        if (IsMonsterSkillAndType(a, 0x208) == true) {
            for (int i = 0; i < sub_08072A88(); i++) {
                Unit* m = sub_08072AA4(i);
                if (m->hasStatus(Status::Poison) == true || m->hasStatus(Status::Numb) == true ||
                    m->hasStatus(Status::Sleep) == true || m->hasStatus(Status::Strange) == true ||
                    m->hasStatus(Status::Crying) == true ||
                    m->hasStatus(Status::Forgetful) == true ||
                    m->hasStatus(Status::Nauseous) == true || m->hasStatus(Status::Fleas) == true) {
                    a->addTarget(m);
                    return true;
                }
            }
        } else if (IsMonsterSkillAndType(a, 0x207) == true) {
            for (int i = 0; i < sub_08072A88(); i++) {
                Unit* m = sub_08072AA4(i);
                if (m->hpReal() < m->maxHP()) {
                    a->addTarget(m);
                    return true;
                }
            }
        }
        return Monster::monster_2c8(a);
    }

    bool onAction(Action* a) override {
        if (DefaultMonster::onAction(a) != true) {
            return false;
        }
        if (IsMonsterSkillAndType(a, 0x208) == true) {
            setActionCount(0);
        }
        if (IsMonsterSkillAndType(a, 0x207) == true) {
            setActionCount(0);
        }
        return true;
    }
};

class BaldingEagle : public DefaultMonster {
public:
    BaldingEagle(u16 idx, u16 id);
    virtual ~BaldingEagle() override {}

    NONMATCH("asm/non_matching/monster/sub_080AE118.inc", Action* calcAction() override) {
        s32 prob1 = 35;
        s32 prob2 = 55;
        s32 prob3 = 85;
        s32 prob4 = 20;
        s32 prob5 = 60;

        s32 val;

        if (hpReal() < getHealthPercent(50)) {
            if (mActionCount > 0) {
                s32 chance = randS32_(0, 99);
                val = 9;
                if (chance >= prob4) {
                    val = 153;
                    if (chance < prob2) {
                        val = 17;
                    }
                }
                return getMonsterSkill(val, this);
            }
            s32 chance = randS32_(0, 99);
            val = 9;
            if (chance >= prob4) {
                val = 17;
                if (chance >= prob2) {
                    val = 153;
                    if (chance < prob5) {
                        val = 227;
                    }
                }
            }
            return getMonsterSkill(val, this);
        }

        if (mActionCount > 0) {
            s32 chance = randS32_(0, 99);
            val = 16;
            if (chance < prob1) {
                val = 9;
            }
            return getMonsterSkill(val, this);
        }

        s32 chance = randS32_(0, 99);
        ;
        val = 9;
        if (chance >= prob1) {
            val = 227;
            if (chance < prob3) {
                val = 17;
            }
        }
        return getMonsterSkill(val, this);
    }
    END_NONMATCH

    bool onAction(Action* a) override {
        if (DefaultMonster::onAction(a) != true) {
            return false;
        }
        if (IsMonsterSkillAndType(a, 0xe3) == true) {
            _148++;
        }
        return true;
    }

    u32 _148;
};

class Tree : public DefaultMonster {
public:
    Tree(u16 idx, u16 id);
    virtual ~Tree() override {}

    void onKill() override {
        triggerMonsterSkill(getMonsterSkill(0x2d, this));
        sub_08080F54();
    }

    Action* calcAction() override {
        Vector<u16> skills;
        skills.append(2);

        if (mVacuumAttackCount < 2) {
            skills.append(0x8c);
        }
        if (mSpreadRootsCount < 1) {
            skills.append(0x107);
        }
        if (mCalledForHelpCount < 1) {
            skills.append(0xf0);
        }
        return getMonsterSkill(skills[randS32(0, skills.size() - 1)], this);
    }

    bool onAction(Action* a) override {
        if (DefaultMonster::onAction(a) != true) {
            return false;
        }
        if (IsMonsterSkillAndType(a, 0x8c) == true) {
            mVacuumAttackCount++;
        }
        if (IsMonsterSkillAndType(a, 0x107) == true) {
            mSpreadRootsCount++;
        }
        if (IsMonsterSkillAndType(a, 0xf0) == true) {
            mCalledForHelpCount++;
        }
        return true;
    }

    s32 mVacuumAttackCount;
    s32 mSpreadRootsCount;
    s32 mCalledForHelpCount;
};

class MrPassion : public DefaultMonster {
public:
    MrPassion(u16 idx, u16 id);
    virtual ~MrPassion() override {}

    void monster_3f0(Unit* unit) override {
        if (hpReal() < getHealthPercent(50)) {
            setPhase(1, false);
        }
    }

    virtual bool setPhase(s32 val, bool force) {
        if (mPhase != val || force == true) {
            mPhase = val;
            setActionCount(0);
            return true;
        }
        return false;
    }

    NONMATCH("asm/non_matching/monster/sub_080ADBE8.inc", Action* calcAction() override) {
        if (mPhase == 0) {
            return calcActionPhaseOne();
        }
        if (mPhase == 1) {
            return calcActionPhaseTwo();
        }
        if (numSkills() > 0) {
            return getMonsterSkill(getSkill(randS32(0, numSkills() - 1)), this);
        }
        return NULL;
    }
    END_NONMATCH

    NONMATCH("asm/non_matching/monster/sub_080ADB54.inc", virtual Action* calcActionPhaseOne()) {
        u16 skills[5];  // = { 0x13B, 0x13C, 0x13E, 0x13F, 0x13D };
        s32 prob1 = 30;
        s32 prob2 = 55;
        s32 prob3 = 85;
        s32 prob4 = 90;

        if (mLostInMusicCount > 2) {
            skills[4] = 0x13C;
        }
        if (mMouseSentFlyingCount > 0) {
            skills[3] = 0x13E;
        }
        s32 rand = randS32_(0, 99);
        if (rand < prob1) {
            return getMonsterSkill(skills[0], this);
        }
        if (rand < prob2) {
            return getMonsterSkill(skills[1], this);
        }
        if (rand < prob3) {
            return getMonsterSkill(skills[2], this);
        }
        if (rand < prob4) {
            return getMonsterSkill(skills[3], this);
        }
        return getMonsterSkill(skills[4], this);
    }
    END_NONMATCH

    ASM_FUNC("asm/non_matching/monster/sub_080ADA9C.inc", virtual Action* calcActionPhaseTwo());

    bool onAction(Action* a) override {
        if (DefaultMonster::onAction(a) != true) {
            return false;
        }
        if (IsMonsterSkillAndType(a, 0x13d) == true) {
            mLostInMusicCount++;
        }
        if (IsMonsterSkillAndType(a, 0x13f) == true) {
            mMouseSentFlyingCount++;
        }
        return true;
    }

    s32 mLostInMusicCount;
    s32 mMouseSentFlyingCount;
    s32 mPhase;
};

class Clayman : public DefaultMonster {
public:
    Clayman(u16 idx, u16 id);
    virtual ~Clayman() override {}

    void monster_3f0(Unit* unit) override {
        if (hpReal() < getHealthPercent(40) && mPhase == 0) {
            m_450(1, false);
        }
    }

    Action* calcAction() override {
        switch (mPhase) {
        case 0:
            return m_438();
        case 1:
            return m_440();
        case 2:
            return m_448();
        default:
            return DefaultMonster::calcAction();
        }
    }

    virtual Action* m_438() {
        s32 prob1 = 45;
        s32 prob2 = 80;
        s32 val;

        s32 chance = randS32_(0, 99);
        val = 0x145;
        if (chance >= prob1) {
            val = 0x148;
            if (chance < prob2) {
                val = 0x146;
            }
        }
        return getMonsterSkill(val, this);
    }

    virtual Action* m_440() { return getMonsterSkill(0x147, this); }

    virtual Action* m_448() {
        s32 prob1 = 35;
        s32 prob2 = 65;
        s32 prob3 = 80;
        s32 val;

        if (numActionsDone() < 1) {
            return getMonsterSkill(0x149, this);
        } else if (numActionsDone() < 2) {
            return getMonsterSkill(0x14a, this);
        }

        s32 chance = randS32_(0, 99);
        val = 0x145;
        if (chance >= prob1) {
            val = 0x146;
            if (chance >= prob2) {
                val = chance < prob3 ? 0x148 : 0x147;
            }
        }
        return getMonsterSkill(val, this);
    }

    bool onAction(Action* a) override {
        if (DefaultMonster::onAction(a) != true) {
            return false;
        }
        if (IsMonsterSkillAndType(a, 0x147) == true) {
            m_450(2, true);
        }
        return true;
    }

    virtual bool m_450(s32 val, bool force) {
        if (force == true || mPhase != val) {
            mPhase = val;
            setActionCount(0);
            return true;
        }
        return false;
    }

private:
    s32 mPhase;
};

class OhSoSnake : public DefaultMonster {
public:
    OhSoSnake(u16 idx, u16 id);
    virtual ~OhSoSnake() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AD5D0.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AD568.inc", virtual void sub_080AD568());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AD51C.inc", virtual void sub_080AD51C());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AD4E8.inc", virtual void sub_080AD4E8());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AD3E4.inc", bool onAction(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AD3A4.inc", virtual void sub_080AD3A4());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AD380.inc", s32 getElementWeakness(u32 idx) const override);

private:
    s32 _148;
};

class MobileGrave : public DefaultMonster {
public:
    MobileGrave(u16 idx, u16 id);
    virtual ~MobileGrave() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AD320.inc", Action* calcAction() override);
};

class Arachnid : public DefaultMonster {
public:
    Arachnid(u16 idx, u16 id);
    virtual ~Arachnid() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AD2C8.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AD204.inc", bool onAction(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AD1B4.inc", void onRoundEnd() override);

private:
    s32 _148;
};

class RockingGhost : public DefaultMonster {
public:
    RockingGhost(u16 idx, u16 id);
    virtual ~RockingGhost() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AD10C.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AD090.inc", bool monster_2c8(Action* a) override);
};

class Pseudoor : public DefaultMonster {
public:
    Pseudoor(u16 idx, u16 id);
    virtual ~Pseudoor() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AD004.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ACF3C.inc", bool onAction(Action* a) override);

private:
    s32 _148;
};

class PorkSoldier : public DefaultMonster {
public:
    PorkSoldier(u16 idx, u16 id);
    virtual ~PorkSoldier() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ACE64.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ACD84.inc", bool onAction(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ACD00.inc", void unit_a0(Action* a) override);

private:
    s32 _148;
    s32 _14c;
};

class PorkTank : public DefaultMonster {
public:
    PorkTank(u16 idx, u16 id);
    virtual ~PorkTank() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ACCA4.inc", virtual void sub_080ACCA4());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ACC04.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ACBD4.inc", virtual void sub_080ACBD4());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ACB58.inc", virtual void sub_080ACB58());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ACAEC.inc", void monster_3f8(Unit* unit) override);

private:
    s32 _148;
};

class SandLizard : public DefaultMonster {
public:
    SandLizard(u16 idx, u16 id);
    virtual ~SandLizard() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ACA90.inc", Action* calcAction() override);
};

class StickyGlop : public DefaultMonster {
public:
    StickyGlop(u16 idx, u16 id);
    virtual ~StickyGlop() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC9D4.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC9A8.inc", virtual void sub_080AC9A8());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC954.inc", virtual void sub_080AC954());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC928.inc", void monster_3f8(Unit* unit) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC8E8.inc", virtual void sub_080AC8E8());

private:
    s32 _148;
};

class Cattlesnake : public DefaultMonster {
public:
    Cattlesnake(u16 idx, u16 id);
    virtual ~Cattlesnake() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC850.inc", Action* calcAction() override);
};

class Pigtunia : public DefaultMonster {
public:
    Pigtunia(u16 idx, u16 id);
    virtual ~Pigtunia() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC7E4.inc", Action* calcAction() override);
};

class StickySlug : public DefaultMonster {
public:
    StickySlug(u16 idx, u16 id);
    virtual ~StickySlug() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC7A0.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC750.inc", void onRoundEnd() override);
};

class WailingGuitar : public DefaultMonster {
public:
    WailingGuitar(u16 idx, u16 id);
    virtual ~WailingGuitar() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC704.inc", Action* calcAction() override);
};

class BeatenDrum : public DefaultMonster {
public:
    BeatenDrum(u16 idx, u16 id);
    virtual ~BeatenDrum() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC678.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC590.inc", bool onAction(Action* a) override);

private:
    s32 _148;
    s32 _14c;
};

class JealousBass : public DefaultMonster {
public:
    JealousBass(u16 idx, u16 id);
    virtual ~JealousBass() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC548.inc", void monster_3f0(Unit* unit) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC4A8.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC408.inc", virtual void sub_080AC408());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC3BC.inc", virtual void sub_080AC3BC());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC37C.inc", virtual void sub_080AC37C());

private:
    s32 _148;
};

class MechaTurtle : public DefaultMonster {
public:
    MechaTurtle(u16 idx, u16 id);
    virtual ~MechaTurtle() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC2FC.inc", void monster_3f0(Unit* unit) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC2A0.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC260.inc", u32 calcItemDrop() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC22C.inc", s32 getElementWeakness(u32 idx) const override);
};

class WoundupBear : public DefaultMonster {
public:
    WoundupBear(u16 idx, u16 id);
    virtual ~WoundupBear() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC1D0.inc", Action* calcAction() override);
};

class WomanizingPigMask1st : public DefaultMonster {
public:
    WomanizingPigMask1st(u16 idx, u16 id);
    virtual ~WomanizingPigMask1st() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AC044.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ABF7C.inc", bool onAction(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ABE88.inc", void setHP(s32 value) override);

private:
    s32 _148;
    s32 _14c;
    s32 _150;
    s32 _154;
};

class WomanizingPigMask2nd : public DefaultMonster {
public:
    WomanizingPigMask2nd(u16 idx, u16 id);
    virtual ~WomanizingPigMask2nd() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ABE0C.inc", void monster_3f0(Unit* unit) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ABDBC.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ABD3C.inc", virtual void sub_080ABD3C());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ABD28.inc", virtual void sub_080ABD28());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ABCD4.inc", virtual void sub_080ABCD4());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ABC00.inc", bool onAction(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ABBC0.inc", virtual void sub_080ABBC0());

private:
    s32 _148;
};

class Barricade : public DefaultMonster {
public:
    Barricade(u16 idx, u16 id);
    virtual ~Barricade() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ABB40.inc", Action* calcAction() override);
};

class AtomicRobot : public DefaultMonster {
public:
    AtomicRobot(u16 idx, u16 id);
    virtual ~AtomicRobot() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ABAFC.inc", void onKill() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ABAD8.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ABAAC.inc", void unit_88(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080ABA38.inc", void unit_a0(Action* a) override);

private:
    u8 _148;
};

class SadJunkHeap : public DefaultMonster {
public:
    SadJunkHeap(u16 idx, u16 id);
    virtual ~SadJunkHeap() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AB98C.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AB924.inc", virtual void sub_080AB924());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AB824.inc", bool onAction(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AB7C4.inc", bool removeOneStatus(Status::Type type) override);

private:
    s32 _148;
    s32 _14c;
};

class MinorRobo : public DefaultMonster {
public:
    MinorRobo(u16 idx, u16 id);
    virtual ~MinorRobo() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AB758.inc", void monster_3f0(Unit* unit) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AB6B8.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AB660.inc", virtual void sub_080AB660());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AB650.inc", virtual void sub_080AB650());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AB478.inc", void onActionReceive(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AB438.inc", virtual void sub_080AB438());

private:
    s32 _148;
};

class BatteryMan : public DefaultMonster {
public:
    BatteryMan(u16 idx, u16 id);
    virtual ~BatteryMan() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AB3C4.inc", Action* calcAction() override);
};

class SurpriseBox : public DefaultMonster {
public:
    SurpriseBox(u16 idx, u16 id);
    virtual ~SurpriseBox() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AB348.inc", Action* calcAction() override);
};

class MissMarshmallow : public DefaultMonster {
public:
    MissMarshmallow(u16 idx, u16 id);
    virtual ~MissMarshmallow() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AB2C4.inc", void monster_3f0(Unit* unit) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AB284.inc", virtual void sub_080AB284());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AB1E4.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AB1B0.inc", virtual void sub_080AB1B0());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AB184.inc", virtual void sub_080AB184());

private:
    s32 _148;
};

class MrGenetor : public DefaultMonster {
public:
    MrGenetor(u16 idx, u16 id);
    virtual ~MrGenetor() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AB100.inc", void monster_3f0(Unit* unit) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AB03C.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AAFD8.inc", virtual void sub_080AAFD8());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AAFA4.inc", virtual void sub_080AAFA4());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AAF94.inc", virtual void sub_080AAF94());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AAE94.inc", bool onAction(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AAE54.inc", virtual void sub_080AAE54());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AADD4.inc", void monster_300(s32 a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AADB0.inc", void setHP(s32 value) override);

private:
    s32 _148;
};

class BroTeam : public DefaultMonster {
public:
    BroTeam(u16 idx, u16 id);
    virtual ~BroTeam() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AAD64.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AAC9C.inc", bool onAction(Action* a) override);
};

class AlmostMechaLion : public DefaultMonster {
public:
    AlmostMechaLion(u16 idx, u16 id);
    virtual ~AlmostMechaLion() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AAB98.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AAB38.inc", bool monster_2c8(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AAAF4.inc", virtual void sub_080AAAF4());
};

class PorkCommander : public DefaultMonster {
public:
    PorkCommander(u16 idx, u16 id);
    virtual ~PorkCommander() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AAA5C.inc", Action* calcAction() override);
};

class ChillyDog : public DefaultMonster {
public:
    ChillyDog(u16 idx, u16 id);
    virtual ~ChillyDog() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AA9FC.inc", Action* calcAction() override);
};

class TenYeti : public DefaultMonster {
public:
    TenYeti(u16 idx, u16 id);
    virtual ~TenYeti() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AA990.inc", Action* calcAction() override);
};

class SteelGorilla : public DefaultMonster {
public:
    SteelGorilla(u16 idx, u16 id);
    virtual ~SteelGorilla() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AA8D4.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AA82C.inc", virtual void sub_080AA82C());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AA818.inc", virtual void sub_080AA818());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AA618.inc", void onActionReceive(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AA5D8.inc", virtual void sub_080AA5D8());

private:
    s32 _148;
    s32 _14c;
};

class ScaredyBot : public DefaultMonster {
public:
    ScaredyBot(u16 idx, u16 id);
    virtual ~ScaredyBot() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AA50C.inc", Action* calcAction() override);
};

class Blazefly : public DefaultMonster {
public:
    Blazefly(u16 idx, u16 id);
    virtual ~Blazefly() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AA4A4.inc", Action* calcAction() override);
};

class Hothead : public DefaultMonster {
public:
    Hothead(u16 idx, u16 id);
    virtual ~Hothead() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AA434.inc", Action* calcAction() override);
};

class NewFassad : public DefaultMonster {
public:
    NewFassad(u16 idx, u16 id);
    virtual ~NewFassad() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AA314.inc", void monster_3f0(Unit* unit) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AA2D4.inc", virtual void sub_080AA2D4());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AA1F8.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AA19C.inc", virtual void sub_080AA19C());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AA11C.inc", virtual void sub_080AA11C());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AA09C.inc", virtual void sub_080AA09C());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080AA080.inc", virtual void sub_080AA080());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9F3C.inc", bool onAction(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9EE8.inc", bool removeOneStatus(Status::Type type) override);

private:
    s32 _148;
    s32 _14c;
};

class NavySqueal : public DefaultMonster {
public:
    NavySqueal(u16 idx, u16 id);
    virtual ~NavySqueal() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9E54.inc", Action* calcAction() override);
};

class FishRoeMan : public DefaultMonster {
public:
    FishRoeMan(u16 idx, u16 id);
    virtual ~FishRoeMan() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9E18.inc", void onKill() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9DEC.inc", Action* calcAction() override);
};

class MasterEddy : public DefaultMonster {
public:
    MasterEddy(u16 idx, u16 id);
    virtual ~MasterEddy() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9D98.inc", void onKill() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9D64.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9C50.inc", bool onAction(Action* a) override);
};

class Zombieshroom : public DefaultMonster {
public:
    Zombieshroom(u16 idx, u16 id);
    virtual ~Zombieshroom() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9B98.inc", Action* calcAction() override);
};

class EerieSmile3rd : public DefaultMonster {
public:
    EerieSmile3rd(u16 idx, u16 id);
    virtual ~EerieSmile3rd() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9B14.inc", void monster_3f0(Unit* unit) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9A90.inc", Action* calcAction() override);
};

class EerieSmile1st : public DefaultMonster {
public:
    EerieSmile1st(u16 idx, u16 id);
    virtual ~EerieSmile1st() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9A0C.inc", void monster_3f0(Unit* unit) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A99AC.inc", Action* calcAction() override);
};

class Monkalrus : public DefaultMonster {
public:
    Monkalrus(u16 idx, u16 id);
    virtual ~Monkalrus() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9964.inc", Action* calcAction() override);
};

class EerieSmile2nd : public DefaultMonster {
public:
    EerieSmile2nd(u16 idx, u16 id);
    virtual ~EerieSmile2nd() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A98E0.inc", void monster_3f0(Unit* unit) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9890.inc", Action* calcAction() override);
};

class Titanian : public DefaultMonster {
public:
    Titanian(u16 idx, u16 id);
    virtual ~Titanian() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9850.inc", Action* calcAction() override);
};

class EerieSmile4th : public DefaultMonster {
public:
    EerieSmile4th(u16 idx, u16 id);
    virtual ~EerieSmile4th() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A97CC.inc", void monster_3f0(Unit* unit) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9748.inc", Action* calcAction() override);
};

class Dragonfly : public DefaultMonster {
public:
    Dragonfly(u16 idx, u16 id);
    virtual ~Dragonfly() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A96D8.inc", Action* calcAction() override);
};

class BarrierTrio : public DefaultMonster {
public:
    BarrierTrio(u16 idx, u16 id);
    virtual ~BarrierTrio() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9648.inc", void monster_3f0(Unit* unit) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9544.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9518.inc", virtual void sub_080A9518());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9424.inc", virtual void sub_080A9424());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9408.inc", virtual void sub_080A9408());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A93EC.inc", virtual void sub_080A93EC());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9360.inc", virtual void sub_080A9360());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A9234.inc", void unit_88(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A900C.inc", void onActionReceive(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A8FDC.inc", virtual void sub_080A8FDC());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A8E18.inc", virtual void sub_080A8E18());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A8E04.inc", void setHP(s32 value) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A8DB0.inc", u16 getWeakness(s32 a) const override);

private:
    s32 _148;
    s32 _14c;
    s32 _150;
    s32 _154;
    s32 _158;
};

class TLCTree : public DefaultMonster {
public:
    TLCTree(u16 idx, u16 id);
    virtual ~TLCTree() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A8D78.inc", void onKill() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A8D14.inc", Action* calcAction() override);
};

class HuggyBomb : public DefaultMonster {
public:
    HuggyBomb(u16 idx, u16 id);
    virtual ~HuggyBomb() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A8BF4.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A8BB4.inc", virtual void sub_080A8BB4());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A8B38.inc", virtual void sub_080A8B38());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A8ABC.inc", virtual void sub_080A8ABC());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A8A44.inc", virtual void sub_080A8A44());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A89C8.inc", virtual void sub_080A89C8());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A8854.inc", bool onAction(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A8814.inc", virtual void sub_080A8814());

private:
    s32 _148;
};

class MaskedMan1st : public DefaultMonster {
public:
    MaskedMan1st(u16 idx, u16 id);
    virtual ~MaskedMan1st() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A86F0.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A8660.inc", virtual void sub_080A8660());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A84C8.inc", bool onAction(Action* a) override);

private:
    s32 _148;
    s32 _14c;
};

class MiracleFassad : public DefaultMonster {
public:
    MiracleFassad(u16 idx, u16 id);
    virtual ~MiracleFassad() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A83E8.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A8318.inc", virtual void sub_080A8318());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A820C.inc", virtual void sub_080A820C());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A80B4.inc", virtual void sub_080A80B4());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A7EFC.inc", bool onAction(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A7DE0.inc", void monster_3f8(Unit* unit) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A7DA0.inc", virtual void sub_080A7DA0());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A7D14.inc", bool removeOneStatus(Status::Type type) override);

private:
    s32 _148;
    s32 _14c;
    s32 _150;
    s32 _154;
};

class PorkLieutenant : public DefaultMonster {
public:
    PorkLieutenant(u16 idx, u16 id);
    virtual ~PorkLieutenant() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A7BF4.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A7B30.inc", bool onAction(Action* a) override);

private:
    s32 _148;
};

class UpgradedRobo : public DefaultMonster {
public:
    UpgradedRobo(u16 idx, u16 id);
    virtual ~UpgradedRobo() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A7AC4.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A79FC.inc", bool onAction(Action* a) override);

private:
    s32 _148;
};

class NuclearRobot : public DefaultMonster {
public:
    NuclearRobot(u16 idx, u16 id);
    virtual ~NuclearRobot() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A79B4.inc", void onKill() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A798C.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A792C.inc", bool monster_2c8(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A78D0.inc", virtual void sub_080A78D0());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A78A4.inc", void unit_88(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A7830.inc", void unit_a0(Action* a) override);

private:
    u8 _148;
};

class PorkColonel2nd : public DefaultMonster {
public:
    PorkColonel2nd(u16 idx, u16 id);
    virtual ~PorkColonel2nd() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A777C.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A76B8.inc", bool onAction(Action* a) override);

private:
    s32 _148;
};

class NaturalKillerCyborg : public DefaultMonster {
public:
    NaturalKillerCyborg(u16 idx, u16 id);
    virtual ~NaturalKillerCyborg() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A7648.inc", void monster_3f0(Unit* unit) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A7608.inc", virtual void sub_080A7608());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A751C.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A74E4.inc", virtual void sub_080A74E4());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A7448.inc", virtual void sub_080A7448());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A7298.inc", virtual void sub_080A7298());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A7238.inc", virtual void sub_080A7238());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A71D8.inc", virtual void sub_080A71D8());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A7114.inc", virtual void sub_080A7114());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A7064.inc", virtual void sub_080A7064());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6F4C.inc", bool onAction(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6D04.inc", void onActionReceive(Action* a) override);

private:
    s32 _148;
    s32 _14c[7];
    s32 _168;
};

class MechaPorky : public DefaultMonster {
public:
    MechaPorky(u16 idx, u16 id);
    virtual ~MechaPorky() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6CB0.inc", void onKill() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6C40.inc", void monster_3f0(Unit* unit) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6C00.inc", virtual void sub_080A6C00());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6BC4.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6B9C.inc", virtual void sub_080A6B9C());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6B6C.inc", virtual void sub_080A6B6C());

private:
    s32 _148;
    s32 _14c;
    u8 _150;
};

class MechaPorky0607 : public DefaultMonster {
public:
    MechaPorky0607(u16 idx, u16 id);
    virtual ~MechaPorky0607() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6B18.inc", void onKill() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6AA8.inc", void monster_3f0(Unit* unit) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6A68.inc", virtual void sub_080A6A68());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6A2C.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A69E8.inc", virtual void sub_080A69E8());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6998.inc", virtual void sub_080A6998());

private:
    s32 _148;
    s32 _14c;
    u8 _150;
};

class Porky : public DefaultMonster {
public:
    Porky(u16 idx, u16 id);
    virtual ~Porky() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6908.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6890.inc", virtual void sub_080A6890());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A67A0.inc", virtual void sub_080A67A0());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A66BC.inc", virtual void sub_080A66BC());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6620.inc", virtual void sub_080A6620());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A658C.inc", virtual void sub_080A658C());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A647C.inc", bool onAction(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6478.inc", virtual void sub_080A6478());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6418.inc", virtual void sub_080A6418());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A63B8.inc", virtual void sub_080A63B8());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6358.inc", virtual void sub_080A6358());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A62FC.inc", virtual void sub_080A62FC());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6238.inc", void unit_a0(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A61E4.inc", virtual void sub_080A61E4());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6190.inc", virtual void sub_080A6190());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A613C.inc", virtual void sub_080A613C());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A60E8.inc", virtual void sub_080A60E8());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A60E4.inc", virtual void sub_080A60E4());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A60A4.inc", virtual void sub_080A60A4());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6090.inc", void setHP(s32 value) override);

private:
    s32 _148;
};

class AbsolutelySafeCapsule : public DefaultMonster {
public:
    AbsolutelySafeCapsule(u16 idx, u16 id);
    virtual ~AbsolutelySafeCapsule() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A6040.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A602C.inc", void setHP(s32 value) override);
};

class MaskedMan2nd : public DefaultMonster {
public:
    MaskedMan2nd(u16 idx, u16 id);
    virtual ~MaskedMan2nd() override {}

    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A5FC8.inc", void monster_3f0(Unit* unit) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A5F8C.inc", Action* calcAction() override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A5F3C.inc", virtual void sub_080A5F3C());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A5EA4.inc", virtual void sub_080A5EA4());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A5E14.inc", virtual void sub_080A5E14());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A5DD4.inc", bool onAction(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A5C88.inc", virtual void sub_080A5C88());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A5B10.inc", virtual void sub_080A5B10());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A5AD4.inc", void unit_e8(Action* a) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A5A94.inc", virtual void sub_080A5A94());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A5A4C.inc", void monster_3f8(Unit* unit) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A5A00.inc", void setHP(s32 value) override);
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A59D0.inc", virtual void sub_080A59D0());
    ASM_FUNC("asm/non_matching/monsterImpl/sub_080A59BC.inc", virtual void sub_080A59BC());

private:
    s32 _148;
    s32 _14c;
};

class MaskedMan3rd : public DefaultMonster {
public:
    MaskedMan3rd(u16 idx, u16 id);
    virtual ~MaskedMan3rd() override {}

    Action* calcAction() override {
        s32 rand = randS32_(0, 99);
        s32 prob = 50;
        return getMonsterSkill(rand < prob ? 0x27E : 0x27F, this);
    }

    void setHP(s32 value) override {
        (void)max(1, value); // FAKEMATCH: the discarded max() call is needed for the register allocation
        Monster::setHP(max(1, value));
    }
};

class MonsterFactory {
public:
    static void init();
    static void put(u16 id, void* (*spawn)(u16 idx, u16 id));
    static void* create(u16 idx, u16 id);
};

FACTORY(DefaultMonster, (u16 idx, u16 id), (idx, id));

// hack: should really be DefaultMonster::callback(UnitTurnBegin/End&) but callback format requires we do it like this for now
inline void sub_080A187C(Base* base, Event* event) {
    if (sub_080726B8() != true) {
        static_cast<DefaultMonster*>(base)->monster_3f0(reinterpret_cast<UnitTurnBegin*>(event)->unit());
    }
}

inline void sub_080A184C(Base* base, Event* event) {
    if (sub_080726B8() != true) {
        static_cast<DefaultMonster*>(base)->monster_3f8(reinterpret_cast<UnitTurnEnd*>(event)->unit());
    }
}

// hack: reference the callback funcs so they get emitted in the first place
ClockData monsterThing = {0xFFFF0000, sub_080A187C};
ClockData monsterThing2 = {0xFFFF0000, sub_080A184C};

FACTORY(ReconstructedCaribou, (u16 idx, u16 id), (idx, id));
FACTORY(MechaDrago, (u16 idx, u16 id), (idx, id));
FACTORY(BakedYammonster, (u16 idx, u16 id), (idx, id));
FACTORY(SootDumpling, (u16 idx, u16 id), (idx, id));
FACTORY(PotatoBug, (u16 idx, u16 id), (idx, id));
FACTORY(WalkingBushie, (u16 idx, u16 id), (idx, id));
FACTORY(BaldingEagle, (u16 idx, u16 id), (idx, id));
FACTORY(Tree, (u16 idx, u16 id), (idx, id));
FACTORY(MrPassion, (u16 idx, u16 id), (idx, id));
FACTORY(Clayman, (u16 idx, u16 id), (idx, id));
FACTORY(OhSoSnake, (u16 idx, u16 id), (idx, id));
FACTORY(MobileGrave, (u16 idx, u16 id), (idx, id));
FACTORY(Arachnid, (u16 idx, u16 id), (idx, id));
FACTORY(RockingGhost, (u16 idx, u16 id), (idx, id));
FACTORY(Pseudoor, (u16 idx, u16 id), (idx, id));
FACTORY(PorkSoldier, (u16 idx, u16 id), (idx, id));
FACTORY(PorkTank, (u16 idx, u16 id), (idx, id));
FACTORY(SandLizard, (u16 idx, u16 id), (idx, id));
FACTORY(StickyGlop, (u16 idx, u16 id), (idx, id));
FACTORY(Cattlesnake, (u16 idx, u16 id), (idx, id));
FACTORY(Pigtunia, (u16 idx, u16 id), (idx, id));
FACTORY(StickySlug, (u16 idx, u16 id), (idx, id));
FACTORY(WailingGuitar, (u16 idx, u16 id), (idx, id));
FACTORY(BeatenDrum, (u16 idx, u16 id), (idx, id));
FACTORY(JealousBass, (u16 idx, u16 id), (idx, id));
FACTORY(MechaTurtle, (u16 idx, u16 id), (idx, id));
FACTORY(WoundupBear, (u16 idx, u16 id), (idx, id));
FACTORY(WomanizingPigMask1st, (u16 idx, u16 id), (idx, id));
FACTORY(WomanizingPigMask2nd, (u16 idx, u16 id), (idx, id));
FACTORY(Barricade, (u16 idx, u16 id), (idx, id));
FACTORY(AtomicRobot, (u16 idx, u16 id), (idx, id));
FACTORY(SadJunkHeap, (u16 idx, u16 id), (idx, id));
FACTORY(MinorRobo, (u16 idx, u16 id), (idx, id));
FACTORY(BatteryMan, (u16 idx, u16 id), (idx, id));
FACTORY(SurpriseBox, (u16 idx, u16 id), (idx, id));
FACTORY(MissMarshmallow, (u16 idx, u16 id), (idx, id));
FACTORY(MrGenetor, (u16 idx, u16 id), (idx, id));
FACTORY(BroTeam, (u16 idx, u16 id), (idx, id));
FACTORY(AlmostMechaLion, (u16 idx, u16 id), (idx, id));
FACTORY(PorkCommander, (u16 idx, u16 id), (idx, id));
FACTORY(ChillyDog, (u16 idx, u16 id), (idx, id));
FACTORY(TenYeti, (u16 idx, u16 id), (idx, id));
FACTORY(SteelGorilla, (u16 idx, u16 id), (idx, id));
FACTORY(ScaredyBot, (u16 idx, u16 id), (idx, id));
FACTORY(Blazefly, (u16 idx, u16 id), (idx, id));
FACTORY(Hothead, (u16 idx, u16 id), (idx, id));
FACTORY(NewFassad, (u16 idx, u16 id), (idx, id));
FACTORY(NavySqueal, (u16 idx, u16 id), (idx, id));
FACTORY(FishRoeMan, (u16 idx, u16 id), (idx, id));
FACTORY(MasterEddy, (u16 idx, u16 id), (idx, id));
FACTORY(Zombieshroom, (u16 idx, u16 id), (idx, id));
FACTORY(EerieSmile3rd, (u16 idx, u16 id), (idx, id));
FACTORY(EerieSmile1st, (u16 idx, u16 id), (idx, id));
FACTORY(Monkalrus, (u16 idx, u16 id), (idx, id));
FACTORY(EerieSmile2nd, (u16 idx, u16 id), (idx, id));
FACTORY(Titanian, (u16 idx, u16 id), (idx, id));
FACTORY(EerieSmile4th, (u16 idx, u16 id), (idx, id));
FACTORY(Dragonfly, (u16 idx, u16 id), (idx, id));
FACTORY(BarrierTrio, (u16 idx, u16 id), (idx, id));
FACTORY(TLCTree, (u16 idx, u16 id), (idx, id));
FACTORY(HuggyBomb, (u16 idx, u16 id), (idx, id));
FACTORY(MaskedMan1st, (u16 idx, u16 id), (idx, id));
FACTORY(MiracleFassad, (u16 idx, u16 id), (idx, id));
FACTORY(PorkLieutenant, (u16 idx, u16 id), (idx, id));
FACTORY(UpgradedRobo, (u16 idx, u16 id), (idx, id));
FACTORY(NuclearRobot, (u16 idx, u16 id), (idx, id));
FACTORY(PorkColonel2nd, (u16 idx, u16 id), (idx, id));
FACTORY(NaturalKillerCyborg, (u16 idx, u16 id), (idx, id));
FACTORY(MechaPorky, (u16 idx, u16 id), (idx, id));
FACTORY(MechaPorky0607, (u16 idx, u16 id), (idx, id));
FACTORY(Porky, (u16 idx, u16 id), (idx, id));
FACTORY(AbsolutelySafeCapsule, (u16 idx, u16 id), (idx, id));
FACTORY(MaskedMan2nd, (u16 idx, u16 id), (idx, id));
FACTORY(MaskedMan3rd, (u16 idx, u16 id), (idx, id));

inline DefaultMonster::DefaultMonster(u16 idx, u16 id) : Monster(idx, id) {
    mLastAction = 0;
    mActionCount = 0;
    listen(BattleManager::get(), UnitTurnBegin(), callback_unitturnbegin_DefaultMonster);
    listen(BattleManager::get(), UnitTurnEnd(), callback_unitturnend_DefaultMonster);
}
inline ReconstructedCaribou::ReconstructedCaribou(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline MechaDrago::MechaDrago(u16 idx, u16 id) : DefaultMonster(idx, id), mWarCryCount(0), mFlameShotCount(0), mPlayerUsedFang(0) {}
inline BakedYammonster::BakedYammonster(u16 idx, u16 id) : DefaultMonster(idx, id), mScaryFaceCount(0) {}
inline SootDumpling::SootDumpling(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline PotatoBug::PotatoBug(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline WalkingBushie::WalkingBushie(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline BaldingEagle::BaldingEagle(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0) {}
inline Tree::Tree(u16 idx, u16 id) : DefaultMonster(idx, id), mVacuumAttackCount(0), mSpreadRootsCount(0), mCalledForHelpCount(0) {}
inline MrPassion::MrPassion(u16 idx, u16 id) : DefaultMonster(idx, id), mLostInMusicCount(0), mMouseSentFlyingCount(0), mPhase(0) {}
inline Clayman::Clayman(u16 idx, u16 id) : DefaultMonster(idx, id), mPhase(0) {}
inline OhSoSnake::OhSoSnake(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0) {}
inline MobileGrave::MobileGrave(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline Arachnid::Arachnid(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0) {}
inline RockingGhost::RockingGhost(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline Pseudoor::Pseudoor(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0) {}
inline PorkSoldier::PorkSoldier(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0), _14c(0) {}
inline PorkTank::PorkTank(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0) {}
inline SandLizard::SandLizard(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline StickyGlop::StickyGlop(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0) {}
inline Cattlesnake::Cattlesnake(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline Pigtunia::Pigtunia(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline StickySlug::StickySlug(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline WailingGuitar::WailingGuitar(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline BeatenDrum::BeatenDrum(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0), _14c(0) {}
inline JealousBass::JealousBass(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0) {}
inline MechaTurtle::MechaTurtle(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline WoundupBear::WoundupBear(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline WomanizingPigMask1st::WomanizingPigMask1st(u16 idx, u16 id) : DefaultMonster(idx, id), _148(-100), _14c(-100), _150(-100), _154(0) {}
inline WomanizingPigMask2nd::WomanizingPigMask2nd(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0) {}
inline Barricade::Barricade(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline AtomicRobot::AtomicRobot(u16 idx, u16 id) : DefaultMonster(idx, id), _148(1) {}
inline SadJunkHeap::SadJunkHeap(u16 idx, u16 id) : DefaultMonster(idx, id), _148(-100), _14c(-100) {
    sub_08073E3C(this, 0x16, 0);
    sub_08073E3C(this, 0x16, 0);
    sub_08073E3C(this, 0x16, 0);
}
inline MinorRobo::MinorRobo(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0) {}
inline BatteryMan::BatteryMan(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline SurpriseBox::SurpriseBox(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline MissMarshmallow::MissMarshmallow(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0) {}
inline MrGenetor::MrGenetor(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0) {
    Unit::unit_268(0x18);
}
inline BroTeam::BroTeam(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline AlmostMechaLion::AlmostMechaLion(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline PorkCommander::PorkCommander(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline ChillyDog::ChillyDog(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline TenYeti::TenYeti(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline SteelGorilla::SteelGorilla(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0), _14c(0) {}
inline ScaredyBot::ScaredyBot(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline Blazefly::Blazefly(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline Hothead::Hothead(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline NewFassad::NewFassad(u16 idx, u16 id) : DefaultMonster(idx, id), _148(-1), _14c(0) {
    sub_08073E3C(this, 0x16, 0);
    sub_08073E3C(this, 0x16, 0);
    sub_08073E3C(this, 0x16, 0);
}
inline NavySqueal::NavySqueal(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline FishRoeMan::FishRoeMan(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline MasterEddy::MasterEddy(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline Zombieshroom::Zombieshroom(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline EerieSmile3rd::EerieSmile3rd(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline EerieSmile1st::EerieSmile1st(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline Monkalrus::Monkalrus(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline EerieSmile2nd::EerieSmile2nd(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline Titanian::Titanian(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline EerieSmile4th::EerieSmile4th(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline Dragonfly::Dragonfly(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline BarrierTrio::BarrierTrio(u16 idx, u16 id) : DefaultMonster(idx, id) {
    _148 = Unit::getElementWeakness(1);
    _14c = Unit::getElementWeakness(2);
    _150 = Unit::getElementWeakness(3);
    _154 = 0;
    _158 = 0;
    sub_08073E3C(this, 0x16, 0);
    sub_08073E3C(this, 0x16, 0);
    sub_08073E3C(this, 0x16, 0);
}
inline TLCTree::TLCTree(u16 idx, u16 id) : DefaultMonster(idx, id) {}
inline HuggyBomb::HuggyBomb(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0) {}
inline MaskedMan1st::MaskedMan1st(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0), _14c(-2) {
    sub_08073E3C(this, 0x16, 0);
    sub_08073E3C(this, 0x16, 0);
    sub_08073E3C(this, 0x16, 0);
}
inline MiracleFassad::MiracleFassad(u16 idx, u16 id) : DefaultMonster(idx, id), _148(-1), _14c(-1), _150(0), _154(0) {
    sub_08073E3C(this, 0x16, 0);
    sub_08073E3C(this, 0x16, 0);
    sub_08073E3C(this, 0x16, 0);
}
inline PorkLieutenant::PorkLieutenant(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0) {}
inline UpgradedRobo::UpgradedRobo(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0) {}
inline NuclearRobot::NuclearRobot(u16 idx, u16 id) : DefaultMonster(idx, id), _148(1) {}
inline PorkColonel2nd::PorkColonel2nd(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0) {
    Unit::unit_268(0x16);
    Unit::unit_268(0x16);
    Unit::unit_268(0x16);
}
inline NaturalKillerCyborg::NaturalKillerCyborg(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0), _168(0) {
    for (s32 i = 0; i < 7; i++) {
        _14c[i] = 0;
    }
}
inline MechaPorky::MechaPorky(u16 idx, u16 id) : DefaultMonster(idx, id) {
    _148 = 0;
    _14c = randS32(2, 3);
    _150 = 0;
    sub_08073E3C(this, 0x1a, 0);
    sub_08073E3C(this, 0x1a, 0);
    sub_08073E3C(this, 0x1a, 0);
}
inline MechaPorky0607::MechaPorky0607(u16 idx, u16 id) : DefaultMonster(idx, id) {
    _148 = 0;
    _14c = randS32(2, 3);
    _150 = 0;
    sub_08073E3C(this, 0x1a, 0);
    sub_08073E3C(this, 0x1a, 0);
    sub_08073E3C(this, 0x1a, 0);
}
inline Porky::Porky(u16 idx, u16 id) : DefaultMonster(idx, id), _148(0) {
    sub_08073E3C(this, 0x1a, 0);
    sub_08073E3C(this, 0x1a, 0);
    sub_08073E3C(this, 0x1a, 0);
}
inline AbsolutelySafeCapsule::AbsolutelySafeCapsule(u16 idx, u16 id) : DefaultMonster(idx, id) {
    sub_08073E3C(this, 0x30, 0);
}
inline MaskedMan2nd::MaskedMan2nd(u16 idx, u16 id) : DefaultMonster(idx, id), _148(-2), _14c(0) {
    sub_08073E3C(this, 0x16, 0);
    sub_08073E3C(this, 0x16, 0);
    sub_08073E3C(this, 0x16, 0);
    sub_08073E3C(this, 0x19, 0);
    sub_08073E3C(this, 0x19, 0);
    sub_08073E3C(this, 0x19, 0);
}
inline MaskedMan3rd::MaskedMan3rd(u16 idx, u16 id) : DefaultMonster(idx, id) {}


#endif  // BATTLE_MONSTER_IMPL_H
