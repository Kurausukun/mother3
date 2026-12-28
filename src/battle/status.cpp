#include "battle/status.h"
#include "base.h"
#include "battle.h"
#include "battle/unit.h"

bool statusWearOff(Unit*, Status::Type, bool);

Msg tellStatus(u16 arg1) {
    return ROMStrFmt((u16)(arg1 + 0x3F), Msg(), Msg(), Msg());
}

Status::Status(u16 type, Unit* unit) {
    mData = &gStatusData[type];
    mUnit = unit;
    mRoundLimit = 0;
    mRounds = 0;
    mTurnLimit = mData->turn_limit;
    mTurns = 0;

    listen(BattleManager::get(), RoundBegin(), (Callback)&Status::cbRoundBegin);
    listen(BattleManager::get(), UnitTurnBegin(), (Callback)&Status::cbUnitTurnBegin);
    listen(BattleManager::get(), UnitTurnEnd(), (Callback)&Status::cbUnitTurnEnd);
    listen(BattleManager::get(), RoundEnd(), (Callback)&Status::cbRoundEnd);
}

Status::~Status() {}

bool Status::removeConflicting() {
    return false;
}

bool Status::applyStackStatus() {
    return false;
}

bool Status::cancelOpposite() {
    return false;
}

bool Status::disableAllStatuses() {
    return false;
}

bool Status::applyStatModifiers() {
    return true;
}

void Status::cleanup() {}

void Status::setRoundLimit(s32 rounds) {
    mRoundLimit = rounds;
}

void Status::setRounds(s32 rounds) {
    mRounds = rounds;
}

void Status::setTurnLimit(s32 turns) {
    mTurnLimit = turns;
}

void Status::setTurns(s32 turns) {
    mTurns = turns;
}

Status::Type Status::type() const {
    return mData->type;
}

Unit* Status::unit() const {
    return mUnit;
}

Msg Status::name() const {
    return tellStatus(type());
}

s32 Status::roundLimit() {
    return mRoundLimit;
}

s32 Status::turnLimit() {
    return mTurnLimit;
}

s32 Status::rounds() {
    return mRounds;
}

s32 Status::turns() {
    return mTurns;
}

u16 Status::status_data_2() {
    return mData->_2;
}

Msg Status::inflictedMsg() {
    if (unit()->getStatusTypeCount(type()) <= 1) {
        return fmtStatusMsg(5 * type() + 0x50D);
    } else {
        return fmtStatusMsg(5 * type() + 0x511);
    }
}

Msg Status::activeMsg() {
    return fmtStatusMsg(5 * type() + 0x50E);
}

Msg Status::woreOffMsg() {
    if (unit()->getStatusTypeCount(type()) <= 1) {
        return fmtStatusMsg(5 * type() + 0x510);
    } else {
        return fmtStatusMsg(5 * type() + 0x50F);
    }
}

bool Status::removeOnDeath() {
    return mData->remove_on_death == 1;
}

bool Status::status_bool_5() {
    return mData->_5 == 1;
}

Msg Status::fmtStatusMsg(u16 idx) {
    return ROMStrFmt(idx, name(), unit()->name(), Msg());
}

void Status::cbRoundBegin(RoundBegin& event) {
    onRoundBegin();
}

bool Status::onRoundBegin() {
    mRounds++;
    if (roundLimit() > 0) {
        if ((s16)mRounds >= roundLimit()) {
            statusWearOff(unit(), type(), 1);
            return false;
        }
    }
    return true;
}

void Status::cbUnitTurnBegin(UnitTurnBegin& event) {
    onUnitTurnBegin(event.unit());
}

bool Status::onUnitTurnBegin(Unit* u) {
    if (u == unit()) {
        if (turnLimit() > 0) {
            if ((s16)mTurns >= turnLimit()) {
                statusWearOff(unit(), type(), 1);
                return false;
            }
        }
        mTurns++;
    }
    return true;
}

void Status::cbUnitTurnEnd(UnitTurnEnd& event) {
    onUnitTurnEnd(event.unit());
}

void Status::onUnitTurnEnd(Unit* unit) {}

void Status::cbRoundEnd(RoundEnd& event) {
    onRoundEnd();
}

void Status::onRoundEnd() {}