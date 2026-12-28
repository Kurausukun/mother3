#define BATTLE_UNIT_LINKONCE_HACK  // see unit.h
#include "battle/unit.h"
#include "battle.h"
#include "battle/action.h"
#include "functions.h"

UnitCmd* sub_080651A4(u16, Unit*);
extern u16 gUnknown_08106360[];

RTTI_IMPL(Suspend);
RTTI_IMPL(Resume);
RTTI_IMPL(UnitJoin);
RTTI_IMPL(UnitRevive);
RTTI_IMPL(UnitEscape);
RTTI_IMPL(UnitDie);

Unit::Unit() : mWeaknessCount(0), _54(0) {
    mLevel = 1;
    mHP = 1;
    mMaxHP = 1;
    mPP = 0;
    mMaxPP = 0;
    mOffense = 0;
    mDefense = 0;
    mIQ = 0;
    mSpeed = 0;
    mKindness = 0;
    _d8 = 0;
    _f4.dead = 0;

    u32 value1 = 100;
    for (int i = 0; i < 5; ++i) {
        if (mWeaknessCount + 1 < 6) {
            mWeaknesses[mWeaknessCount++] = value1;
        }
    }

    u32 value2 = 100;
    for (int i = 0; i < 64; ++i) {
        if (_54 + 1 <= 64) {
            mStatusWeaknesses[_54++] = value2;
        }
    }
}

// matches, but tries to de-inline a copy of ~Object
extern "C" NONMATCH("asm/non_matching/unit/unit_dt.inc", void Unit_dt(Unit* t)) {
    t->nullsub_27();
    t->sub_08075840();
    t->clearAllCmds();
}
END_NONMATCH

void Unit::nullsub_106() {}

void Unit::kill() {
    onNoStatus();
    setDead(1, 0);
    for (int i = 0; i < statusCount(); ++i) {
        Status* c = getStatus(i);
        if (c->removeOnDeath() == 1) {
            removeOneStatus(getStatusType(i));
            i--;
        }
    }
}

void Unit::revive() {
    setDead(0, 0);
}

bool Unit::setDead(u32 value, bool force) {
    if (_f4.dead != value || force == true) {
        _f4.dead = value;
        return true;
    }
    return false;
}

bool Unit::isAlive() {
    return _f4.dead == 0;
}

bool Unit::isDead() {
    return _f4.dead == 1;
}

u8 Unit::onTurn() {
    if (dispStatusMsg() != true) {
        onNoStatus();
        return false;
    }
    return true;
}

u8 Unit::dispStatusMsg() {
    if (hasStatus(Status::NoBackSprite) == true) {
        return false;
    }
    if (hasStatus(Status::Frozen) == true) {
        findStatus(Status::Frozen)->activeMsg().print(Color::Black(), true);
        return false;
    }
    if (hasStatus(Status::Sleep) == true) {
        findStatus(Status::Sleep)->activeMsg().print(Color::Black(), true);
        return false;
    }
    if (hasStatus(Status::Numb) == true && randS32(0, 99) < 50) {
        findStatus(Status::Numb)->activeMsg().print(Color::Black(), true);
        return false;
    }
    if (hasStatus(Status::Apologetic) == true) {
        findStatus(Status::Apologetic)->activeMsg().print(Color::Black(), true);
        return false;
    }
    if (hasStatus(Status::Laughing) == true) {
        findStatus(Status::Laughing)->activeMsg().print(Color::Black(), true);
        return false;
    }
    if (hasStatus(Status::Dance) == true) {
        findStatus(Status::Dance)->activeMsg().print(Color::Black(), true);
        return false;
    }
    if (hasStatus(Status::DCMC) == true) {
        findStatus(Status::DCMC)->activeMsg().print(Color::Black(), true);
        return false;
    }
    if (hasStatus(Status::Fell) == true) {
        findStatus(Status::Fell)->activeMsg().print(Color::Black(), true);
        return false;
    }
    if (hasStatus(Status::Stapled) == true) {
        findStatus(Status::Stapled)->activeMsg().print(Color::Black(), true);
        return false;
    }
    if (hasStatus(Status::NoBackSprite) == true) {
        return false;
    }
    return true;
}

bool Unit::onAction(Action* a) {
    return a->fire();
}

void Unit::unit_d8(Action* a1) {
    unit_78(a1);
}

void Unit::unit_78(Action* a1) {}

void Unit::alertActionFinish(Action* a1) {
    onActionFinish(a1);
}

void Unit::onActionFinish(Action* a1) {}

void Unit::unit_e8(Action* a1) {
    unit_88(a1);
}

void Unit::unit_88(Action* a1) {}

void Unit::unit_f0(Action* a1) {
    unit_90(a1);
}

void Unit::unit_90(Action* a1) {}

void Unit::alertActionReceive(Action* a1) {
    onActionReceive(a1);
}

void Unit::onActionReceive(Action* a1) {}

void Unit::unit_100(Action* a1) {
    unit_a0(a1);
}

void Unit::unit_a0(Action* a1) {}

void Unit::onNoStatus() {}

void Unit::setLevel(s32 value) {
    mLevel = clampS32(value, 0, 99);
}

void Unit::setHP(s32 value) {
    mHP = clampS32(value, 0, maxHP());
}

void Unit::setMaxHP(s32 value) {
    mMaxHP = clampS32(value, 0, 99999999);
}

void Unit::setPP(s32 value) {
    mPP = clampS32(value, 0, maxPP());
}

void Unit::setMaxPP(s32 value) {
    mMaxPP = clampS32(value, 0, 99999999);
}

void Unit::setOffense(s32 value) {
    mOffense = clampS32(value, 0, 255);
}

void Unit::setDefense(s32 value) {
    mDefense = clampS32(value, 0, 255);
}

void Unit::setIQ(s32 value) {
    mIQ = clampS32(value, 0, 255);
}

void Unit::setSpeed(s32 value) {
    mSpeed = clampS32(value, 0, 255);
}

void Unit::setKindness(s32 value) {
    mKindness = clampS32(value, 0, 255);
}

void Unit::setElementWeakness(s32 idx, s32 value) {
    setClamped(&mWeaknesses[idx], value);
}

void Unit::setStatusWeakness(u16 idx, s32 value) {
    setClamped(&mStatusWeaknesses[idx], value);
}

void Unit::unit_170(u32 value) {
    _d8 = value;
}

s32 Unit::level() const {
    return mLevel;
}

s32 Unit::hpReal() const {
    return mHP;
}

s32 Unit::hp() const {
    return hpReal();
}

s32 Unit::maxHP() const {
    return mMaxHP;
}

s32 Unit::ppReal() const {
    return mPP;
}

s32 Unit::pp() const {
    return ppReal();
}

s32 Unit::maxPP() const {
    return mMaxPP;
}

s32 Unit::offense() const {
    return mOffense;
}

s32 Unit::defense() const {
    return mDefense;
}

s32 Unit::iq() const {
    return mIQ;
}

s32 Unit::speed() const {
    return mSpeed;
}

s32 Unit::kindness() const {
    return mKindness;
}

s32 Unit::getElementWeakness(u32 idx) const {
    return get48(idx);
}

s32 Unit::getStatusWeakness(u16 idx) const {
    return get58(idx);
}

s32 Unit::unit_200() const {
    return _d8;
}

UnitCmd* Unit::addCmd(u32 a1) {
    UnitCmd* u = sub_080651A4(a1, this);
    u->x_68();
    mCmds.append(u);
    return u;
}

bool Unit::removeOneCmd(u16 type) {
    s32 i = getCmdIdx(type);

    if (i < mCmds.size()) {
        mCmds[i]->x_70();

        delete mCmds[i];

        return mCmds.removeIdx(i);
    }
    return false;
}

void Unit::clearAllCmds(void) {
    while (cmdCount() > 0) {
        removeOneCmd(getCmdType(0));
    }
}

s32 Unit::cmdCount() const {
    return mCmds.size();
}

u16 Unit::getCmdType(s32 a1) {
    return mCmds[a1]->x_78();
}

UnitCmd* Unit::getCmd(s32 a1) {
    return mCmds[a1];
}

bool Unit::hasCmd(u16 a1) {
    return getCmdIdx(a1) < cmdCount();
}

s32 Unit::getCmdIdx(u16 a1) {
    for (int i = 0; i < cmdCount(); ++i) {
        if (getCmdType(i) == a1) {
            return i;
        }
    }
    return cmdCount();
}

s32 Unit::findCmd(u16 a1) {
    for (int i = 0; i < cmdCount(); ++i) {
        if (getCmdType(i) == a1) {
            return getCmdType(i);
        }
    }
    return 0;
}

ASM_FUNC("asm/non_matching/unit/unit_268__4UnitUi.inc", u32 Unit::unit_268(u32 a1));

bool Unit::flagStuff(u16 idx) {
    u16 x = idx - 1;
    if (x <= 7) {
        set_event_flag(gUnknown_08106360[idx - 1], 1);
        return true;
    }
    return false;
}

bool Unit::removeOneStatus(Status::Type type) {
    s32 i = getStatusIdx(type);

    if (i < mStatuses.size()) {
        mStatuses[i]->cleanup();

        delete mStatuses[i];

        return mStatuses.removeIdx(i);
    }
    return false;
}

void Unit::removeStatus(Status::Type type) {
    while (hasStatus(type) == 1) {
        removeOneStatus(type);
    }
}

void Unit::clearAllStatuses() {
    while (statusCount() > 0) {
        removeOneStatus(getStatusType(0));
    }
}

s32 Unit::statusCount() const {
    return mStatuses.size();
}

Status::Type Unit::getStatusType(s32 idx) {
    return mStatuses[idx]->type();
}

Status* Unit::getStatus(s32 idx) {
    return mStatuses[idx];
}

bool Unit::hasStatus(Status::Type type) {
    return getStatusIdx(type) < statusCount();
}

s32 Unit::getStatusIdx(Status::Type type) {
    for (int i = 0; i < statusCount(); ++i) {
        if (getStatusType(i) == type) {
            return i;
        }
    }
    return statusCount();
}

Status* Unit::findStatus(Status::Type type) {
    for (s32 i = 0; i < statusCount(); i++) {
        if (getStatusType(i) == type) {
            return mStatuses[i];
        }
    }
    return 0;
}

s32 Unit::getStatusTypeCount(Status::Type type) {
    s32 num = 0;

    for (int i = 0; i < statusCount(); i++) {
        if (getStatusType(i) == type) {
            num++;
        }
    }
    return num;
}
