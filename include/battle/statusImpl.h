#ifndef BATTLE_STATUS_IMPL_H
#define BATTLE_STATUS_IMPL_H

#include "battle/status.h"
#include "battle/player.h"
#include "battle/goods.h"
#include "enums.h"
#include "unit.h"
#include "factory.h"

extern "C" s32 randS32(s32, s32);
bool statusWearOff(Unit*, Status::Type, bool);
extern "C" void PlayAnimation(u16, Unit*, Unit*);
extern "C" bool sub_08073E3C(Unit*, u32, u32);
extern "C" s32 sub_0807066C(s32, s32);
extern "C" void hitPlayer(Unit*, u32, u32);
extern "C" void InitHeal(Unit*, u32, bool);

class StatusFactory {
public:
    static void init();
    static void put(u16 type, void* (*spawn)(u16 type, Unit* unit));
    static void* create(u16 type, Unit* unit);
};

class DefaultStatus : public Status {
public:
    DefaultStatus(u16 type, Unit* unit);
    virtual ~DefaultStatus();
};

class StatusParamMod : public DefaultStatus {
public:
    StatusParamMod(u16 type, Unit* unit);
    virtual ~StatusParamMod();
    virtual bool applyStatModifiers();
    virtual void cleanup();

    virtual s32 offenseMod();
    virtual s32 defenseMod();
    virtual s32 iqMod();
    virtual s32 speedMod();
    virtual s32 kindnessMod();
    virtual s32 offenseDelta();
    virtual s32 defenseDelta();
    virtual s32 iqDelta();
    virtual s32 speedDelta();
    virtual s32 kindnessDelta();
    virtual s32 offenseChange();
    virtual s32 defenseChange();
    virtual s32 iqChange();
    virtual s32 speedChange();
    virtual s32 kindnessChange();
    virtual bool replaceStatus(u16, u16);
    virtual bool dispelStatus(u16);

    /* 0x34 */ s32 mOffenseBase, mDefenseBase, mIQBase, mSpeedBase, mKindnessBase;
    /* 0x48 */ s32 mOffenseDelta, mDefenseDelta, mIQDelta, mSpeedDelta, mKindnessDelta;
};

class StatusNoExp : public DefaultStatus {
public:
    StatusNoExp(u16 type, Unit* unit);
    virtual ~StatusNoExp();
    virtual bool disableAllStatuses();
};

class StatusSmelly : public DefaultStatus {
public:
    StatusSmelly(u16 type, Unit* unit);
    virtual ~StatusSmelly();
    virtual bool disableAllStatuses();
};

class StatusStrange : public DefaultStatus {
public:
    StatusStrange(u16 type, Unit* unit);
    virtual ~StatusStrange();
    virtual bool disableAllStatuses();
};

class StatusMonkeyDanceIQ2 : public StatusParamMod {
public:
    StatusMonkeyDanceIQ2(u16 type, Unit* unit);
    virtual ~StatusMonkeyDanceIQ2();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool disableAllStatuses();
    virtual s32 iqMod();
};

class StatusMonkeyDanceSP2 : public StatusParamMod {
public:
    StatusMonkeyDanceSP2(u16 type, Unit* unit);
    virtual ~StatusMonkeyDanceSP2();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool disableAllStatuses();
    virtual s32 speedMod();
};

class StatusMonkeyDanceDef2 : public StatusParamMod {
public:
    StatusMonkeyDanceDef2(u16 type, Unit* unit);
    virtual ~StatusMonkeyDanceDef2();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool applyStackStatus();
    virtual bool cancelOpposite();
    virtual bool disableAllStatuses();
    virtual s32 defenseMod();
};

class StatusMonkeyDanceOff2 : public StatusParamMod {
public:
    StatusMonkeyDanceOff2(u16 type, Unit* unit);
    virtual ~StatusMonkeyDanceOff2();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool applyStackStatus();
    virtual bool cancelOpposite();
    virtual bool disableAllStatuses();
    virtual s32 offenseMod();
};

class StatusMonkeyDanceIQ : public StatusParamMod {
public:
    StatusMonkeyDanceIQ(u16 type, Unit* unit);
    virtual ~StatusMonkeyDanceIQ();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool disableAllStatuses();
    virtual s32 iqMod();
};

class StatusMonkeyDanceSP : public StatusParamMod {
public:
    StatusMonkeyDanceSP(u16 type, Unit* unit);
    virtual ~StatusMonkeyDanceSP();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool disableAllStatuses();
    virtual s32 speedMod();
};

class StatusMonkeyDanceDef : public StatusParamMod {
public:
    StatusMonkeyDanceDef(u16 type, Unit* unit);
    virtual ~StatusMonkeyDanceDef();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool applyStackStatus();
    virtual bool cancelOpposite();
    virtual bool disableAllStatuses();
    virtual s32 defenseMod();
};

class StatusMonkeyDanceOff : public StatusParamMod {
public:
    StatusMonkeyDanceOff(u16 type, Unit* unit);
    virtual ~StatusMonkeyDanceOff();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool applyStackStatus();
    virtual bool cancelOpposite();
    virtual bool disableAllStatuses();
    virtual s32 offenseMod();
};

class StatusParamsDown : public StatusParamMod {
public:
    StatusParamsDown(u16 type, Unit* unit);
    virtual ~StatusParamsDown();
    virtual bool removeConflicting();
    virtual bool disableAllStatuses();
    virtual s32 offenseMod();
    virtual s32 defenseMod();
    virtual s32 iqMod();
    virtual s32 speedMod();
};

class StatusParamsUp : public StatusParamMod {
public:
    StatusParamsUp(u16 type, Unit* unit);
    virtual ~StatusParamsUp();
    virtual bool removeConflicting();
    virtual bool disableAllStatuses();
    virtual s32 offenseMod();
    virtual s32 defenseMod();
    virtual s32 iqMod();
    virtual s32 speedMod();
};

class StatusDefUpStrong : public StatusParamMod {
public:
    StatusDefUpStrong(u16 type, Unit* unit);
    virtual ~StatusDefUpStrong();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool removeConflicting();
    virtual bool applyStackStatus();
    virtual bool cancelOpposite();
    virtual bool disableAllStatuses();
    virtual s32 defenseMod();
};

class StatusDefUpMid : public StatusParamMod {
public:
    StatusDefUpMid(u16 type, Unit* unit);
    virtual ~StatusDefUpMid();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool applyStackStatus();
    virtual bool cancelOpposite();
    virtual bool disableAllStatuses();
    virtual s32 defenseMod();
};

class StatusDefUpWeak : public StatusParamMod {
public:
    StatusDefUpWeak(u16 type, Unit* unit);
    virtual ~StatusDefUpWeak();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool applyStackStatus();
    virtual bool cancelOpposite();
    virtual bool disableAllStatuses();
    virtual s32 defenseMod();
};

class StatusOffUpStrong : public StatusParamMod {
public:
    StatusOffUpStrong(u16 type, Unit* unit);
    virtual ~StatusOffUpStrong();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool removeConflicting();
    virtual bool applyStackStatus();
    virtual bool cancelOpposite();
    virtual bool disableAllStatuses();
    virtual s32 offenseMod();
};

class StatusOffUpMid : public StatusParamMod {
public:
    StatusOffUpMid(u16 type, Unit* unit);
    virtual ~StatusOffUpMid();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool applyStackStatus();
    virtual bool cancelOpposite();
    virtual bool disableAllStatuses();
    virtual s32 offenseMod();
};

class StatusOffUpWeak : public StatusParamMod {
public:
    StatusOffUpWeak(u16 type, Unit* unit);
    virtual ~StatusOffUpWeak();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool applyStackStatus();
    virtual bool cancelOpposite();
    virtual bool disableAllStatuses();
    virtual s32 offenseMod();
};

class StatusDefDownStrong : public StatusParamMod {
public:
    StatusDefDownStrong(u16 type, Unit* unit);
    virtual ~StatusDefDownStrong();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool removeConflicting();
    virtual bool applyStackStatus();
    virtual bool cancelOpposite();
    virtual bool disableAllStatuses();
    virtual s32 defenseMod();
};

class StatusDefDownMid : public StatusParamMod {
public:
    StatusDefDownMid(u16 type, Unit* unit);
    virtual ~StatusDefDownMid();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool applyStackStatus();
    virtual bool cancelOpposite();
    virtual bool disableAllStatuses();
    virtual s32 defenseMod();
};

class StatusDefDownWeak : public StatusParamMod {
public:
    StatusDefDownWeak(u16 type, Unit* unit);
    virtual ~StatusDefDownWeak();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool applyStackStatus();
    virtual bool cancelOpposite();
    virtual bool disableAllStatuses();
    virtual s32 defenseMod();
};

class StatusOffDownStrong : public StatusParamMod {
public:
    StatusOffDownStrong(u16 type, Unit* unit);
    virtual ~StatusOffDownStrong();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool removeConflicting();
    virtual bool applyStackStatus();
    virtual bool cancelOpposite();
    virtual bool disableAllStatuses();
    virtual s32 offenseMod();
};

class StatusOffDownMid : public StatusParamMod {
public:
    StatusOffDownMid(u16 type, Unit* unit);
    virtual ~StatusOffDownMid();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool applyStackStatus();
    virtual bool cancelOpposite();
    virtual bool disableAllStatuses();
    virtual s32 offenseMod();
};

class StatusOffDownWeak : public StatusParamMod {
public:
    StatusOffDownWeak(u16 type, Unit* unit);
    virtual ~StatusOffDownWeak();
    virtual Msg fmtStatusMsg(u16 msg);
    virtual bool applyStackStatus();
    virtual bool cancelOpposite();
    virtual bool disableAllStatuses();
    virtual s32 offenseMod();
};

class StatusDefend : public StatusParamMod {
public:
    StatusDefend(u16 type, Unit* unit);
    virtual ~StatusDefend();
    virtual bool disableAllStatuses();
    virtual bool applyStatModifiers();
    virtual void cleanup();

    s16 _5c;
};

class StatusFleas : public StatusParamMod {
public:
    StatusFleas(u16 type, Unit* unit);
    virtual ~StatusFleas();
    virtual bool disableAllStatuses();
};

class StatusCrying : public StatusParamMod {
public:
    StatusCrying(u16 type, Unit* unit);
    virtual ~StatusCrying();
    virtual bool disableAllStatuses();
};

class StatusNoBackSprite : public DefaultStatus {
public:
    StatusNoBackSprite(u16 type, Unit* unit);
    virtual ~StatusNoBackSprite();
    virtual bool disableAllStatuses();
};

class StatusStapled : public DefaultStatus {
public:
    StatusStapled(u16 type, Unit* unit);
    virtual ~StatusStapled();
    virtual bool disableAllStatuses();
};

class StatusFell : public DefaultStatus {
public:
    StatusFell(u16 type, Unit* unit);
    virtual ~StatusFell();
    virtual bool disableAllStatuses();
};

class StatusDCMC : public DefaultStatus {
public:
    StatusDCMC(u16 type, Unit* unit);
    virtual ~StatusDCMC();
    virtual bool disableAllStatuses();
};

class StatusDance : public DefaultStatus {
public:
    StatusDance(u16 type, Unit* unit);
    virtual ~StatusDance();
    virtual bool disableAllStatuses();
};

class StatusLaughing : public DefaultStatus {
public:
    StatusLaughing(u16 type, Unit* unit);
    virtual ~StatusLaughing();
    virtual bool disableAllStatuses();
};

class StatusApologetic : public DefaultStatus {
public:
    StatusApologetic(u16 type, Unit* unit);
    virtual ~StatusApologetic();
    virtual bool disableAllStatuses();
};

class StatusFrozen : public DefaultStatus {
public:
    StatusFrozen(u16 type, Unit* unit);
    virtual ~StatusFrozen();
    virtual bool disableAllStatuses();
};

class StatusNauseous : public DefaultStatus {
public:
    StatusNauseous(u16 type, Unit* unit);
    virtual ~StatusNauseous();
    virtual bool disableAllStatuses();
};

class StatusForgetful : public DefaultStatus {
public:
    StatusForgetful(u16 type, Unit* unit);
    virtual ~StatusForgetful();
    virtual bool disableAllStatuses();
};

class StatusSleep : public DefaultStatus {
public:
    StatusSleep(u16 type, Unit* unit);
    virtual ~StatusSleep();
    virtual bool disableAllStatuses();
    virtual bool applyStatModifiers();
    virtual void cleanup();
};

class StatusNumb : public DefaultStatus {
public:
    StatusNumb(u16 type, Unit* unit);
    virtual ~StatusNumb();
    virtual bool disableAllStatuses();
};

class StatusRefresh : public DefaultStatus {
public:
    StatusRefresh(u16 type, Unit* unit);
    virtual ~StatusRefresh();
    virtual bool onUnitTurnBegin(Unit* unit);
    virtual bool disableAllStatuses();
};

class StatusEndure : public DefaultStatus {
public:
    StatusEndure(u16 type, Unit* unit);
    virtual ~StatusEndure();
    virtual bool disableAllStatuses();
};

class StatusTimeBomb : public DefaultStatus {
public:
    StatusTimeBomb(u16 type, Unit* unit);
    virtual ~StatusTimeBomb();
    virtual void onUnitTurnEnd(Unit* unit);
    virtual bool disableAllStatuses();

    s32 mDetonationTurns;
};

class StatusPsiCounter : public DefaultStatus {
public:
    StatusPsiCounter(u16 type, Unit* unit);
    virtual ~StatusPsiCounter();
    virtual bool removeConflicting();
    virtual bool disableAllStatuses();
};

class StatusPsiShield : public DefaultStatus {
public:
    StatusPsiShield(u16 type, Unit* unit);
    virtual ~StatusPsiShield();
    virtual bool removeConflicting();
    virtual bool disableAllStatuses();
};

class StatusElectrocuted : public DefaultStatus {
public:
    StatusElectrocuted(u16 type, Unit* unit);
    virtual ~StatusElectrocuted();
    virtual bool disableAllStatuses();
};

class StatusCounter : public DefaultStatus {
public:
    StatusCounter(u16 type, Unit* unit);
    virtual ~StatusCounter();
    virtual bool removeConflicting();
    virtual bool disableAllStatuses();
};

class StatusShield : public DefaultStatus {
public:
    StatusShield(u16 type, Unit* unit);
    virtual ~StatusShield();
    virtual bool removeConflicting();
    virtual bool disableAllStatuses();
};

class StatusOnFire : public DefaultStatus {
public:
    StatusOnFire(u16 type, Unit* unit);
    virtual ~StatusOnFire();
    virtual bool onUnitTurnBegin(Unit* unit);
    virtual bool disableAllStatuses();
};

class StatusPoison : public DefaultStatus {
public:
    StatusPoison(u16 type, Unit* unit);
    virtual ~StatusPoison();
    virtual bool onUnitTurnBegin(Unit* unit);
    virtual bool disableAllStatuses();
};

FACTORY(DefaultStatus, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusPoison, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusOnFire, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusShield, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusCounter, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusElectrocuted, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusPsiShield, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusPsiCounter, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusTimeBomb, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusEndure, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusRefresh, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusNumb, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusSleep, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusForgetful, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusNauseous, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusFrozen, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusApologetic, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusLaughing, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusDance, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusDCMC, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusFell, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusStapled, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusNoBackSprite, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusCrying, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusFleas, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusDefend, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusOffDownWeak, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusOffDownMid, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusOffDownStrong, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusDefDownWeak, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusDefDownMid, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusDefDownStrong, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusOffUpWeak, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusOffUpMid, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusOffUpStrong, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusDefUpWeak, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusDefUpMid, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusDefUpStrong, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusParamsUp, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusParamsDown, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusMonkeyDanceOff, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusMonkeyDanceDef, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusMonkeyDanceSP, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusMonkeyDanceIQ, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusMonkeyDanceOff2, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusMonkeyDanceDef2, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusMonkeyDanceSP2, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusMonkeyDanceIQ2, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusStrange, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusSmelly, (u16 type, Unit* unit), (type, unit));
FACTORY(StatusNoExp, (u16 type, Unit* unit), (type, unit));

inline DefaultStatus::DefaultStatus(u16 type, Unit* unit) : Status(type, unit) {}
inline DefaultStatus::~DefaultStatus() {}

inline StatusPoison::StatusPoison(u16 type, Unit* unit) : DefaultStatus(type, unit) {}
inline StatusPoison::~StatusPoison() {}
inline bool StatusPoison::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline bool StatusPoison::onUnitTurnBegin(Unit* unit) {
    if (Status::onUnitTurnBegin(unit) != true) return false;
    
    if (unit == this->unit()) {
        this->activeMsg().print(Color::Black(), true);
        
        hitPlayer(unit, sub_0807066C(unit->maxHP(), 20), true);
        
        PlayAnimation(Animation::Reject, unit, unit); 
    }
    return true;
}

inline StatusOnFire::StatusOnFire(u16 type, Unit* unit) : DefaultStatus(type, unit) { setTurnLimit(randS32(1, 2)); }
inline StatusOnFire::~StatusOnFire() {}
inline bool StatusOnFire::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline bool StatusOnFire::onUnitTurnBegin(Unit* unit) {
    if (Status::onUnitTurnBegin(unit) != true) return false;
    
    if (unit == this->unit()) {
        this->activeMsg().print(Color::Black(), true);
        
        hitPlayer(unit, sub_0807066C(unit->maxHP(), 20), true);
        
        PlayAnimation(Animation::Reject, unit, unit); 
    }
    return true;
}

inline StatusShield::StatusShield(u16 type, Unit* unit) : DefaultStatus(type, unit) {}
inline StatusShield::~StatusShield() {}
inline bool StatusShield::removeConflicting() {
    if (Status::removeConflicting() == true) return true;

    Unit* u = this->unit();

    if (u->hasStatus(Status::Counter) == true) {
        u->removeStatus(Status::Counter);
        return true;
    }
    
    if (u->hasStatus(Status::PsiShield) == true) {
        u->removeStatus(Status::PsiShield);
        return true;
    }
    
    if (u->hasStatus(Status::PsiCounter) == true) {
        u->removeStatus(Status::PsiCounter);
        return true;
    }
    return false;
}

inline bool StatusShield::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->getStatusTypeCount(type()) <= 2) {
            return false;
        }
    }
    return true;
}

inline StatusCounter::StatusCounter(u16 type, Unit* unit) : DefaultStatus(type, unit) {}
inline StatusCounter::~StatusCounter() {}
inline bool StatusCounter::removeConflicting() {
    if (Status::removeConflicting() == true) return true;

    Unit* u = this->unit();

    if (u->hasStatus(Status::Shield) == true) {
        u->removeStatus(Status::Shield);
        return true;
    }
    
    if (u->hasStatus(Status::PsiShield) == true) {
        u->removeStatus(Status::PsiShield);
        return true;
    }
    
    if (u->hasStatus(Status::PsiCounter) == true) {
        u->removeStatus(Status::PsiCounter);
        return true;
    }
    return false;
}

inline bool StatusCounter::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->getStatusTypeCount(type()) <= 2) {
            return false;
        }
    }
    return true;
}

inline StatusElectrocuted::StatusElectrocuted(u16 type, Unit* unit) : DefaultStatus(type, unit) {}
inline StatusElectrocuted::~StatusElectrocuted() {}
inline bool StatusElectrocuted::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline StatusPsiShield::StatusPsiShield(u16 type, Unit* unit) : DefaultStatus(type, unit) {}
inline StatusPsiShield::~StatusPsiShield() {}
inline bool StatusPsiShield::removeConflicting() {
    if (Status::removeConflicting() == true) return true;

    Unit* u = this->unit();

    if (u->hasStatus(Status::Shield) == true) {
        u->removeStatus(Status::Shield);
        return true;
    }
    
    if (u->hasStatus(Status::Counter) == true) {
        u->removeStatus(Status::Counter);
        return true;
    }
    
    if (u->hasStatus(Status::PsiCounter) == true) {
        u->removeStatus(Status::PsiCounter);
        return true;
    }
    return false;
}

inline bool StatusPsiShield::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->getStatusTypeCount(type()) <= 2) {
            return false;
        }
    }
    return true;
}

inline StatusPsiCounter::StatusPsiCounter(u16 type, Unit* unit) : DefaultStatus(type, unit) {}
inline StatusPsiCounter::~StatusPsiCounter() {}
inline bool StatusPsiCounter::removeConflicting() {
    if (Status::removeConflicting() == true) return true;

    Unit* u = this->unit();

    if (u->hasStatus(Status::Shield) == true) {
        u->removeStatus(Status::Shield);
        return true;
    }
    
    if (u->hasStatus(Status::Counter) == true) {
        u->removeStatus(Status::Counter);
        return true;
    }
    
    if (u->hasStatus(Status::PsiShield) == true) {
        u->removeStatus(Status::PsiShield);
        return true;
    }
    return false;
}

inline bool StatusPsiCounter::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->getStatusTypeCount(type()) <= 2) {
            return false;
        }
    }
    return true;
}

inline StatusTimeBomb::StatusTimeBomb(u16 type, Unit* unit) : DefaultStatus(type, unit) { mDetonationTurns = randS32(2, 3); }
inline StatusTimeBomb::~StatusTimeBomb() {}
inline bool StatusTimeBomb::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline void StatusTimeBomb::onUnitTurnEnd(Unit* unit) {
    Status::onUnitTurnEnd(unit);
    
    if (unit == this->unit()) {
        if (turns() >= mDetonationTurns) {
            activeMsg().print(Color::Black(), true);
            
            PlayAnimation(Animation::HardHit, unit, unit);
            
            hitPlayer(unit, randS32(130, 150), true);
            
            statusWearOff(unit, type(), false);
        }
    }
}

inline StatusEndure::StatusEndure(u16 type, Unit* unit) : DefaultStatus(type, unit) {}
inline StatusEndure::~StatusEndure() {}
inline bool StatusEndure::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline StatusRefresh::StatusRefresh(u16 type, Unit* unit) : DefaultStatus(type, unit) {}
inline StatusRefresh::~StatusRefresh() {}
inline bool StatusRefresh::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline bool StatusRefresh::onUnitTurnBegin(Unit* unit) {
    if (Status::onUnitTurnBegin(unit) != true) return false;
    
    if (unit == this->unit()) {
        this->activeMsg().print(Color::Black(), true);

        s32 healAmount = sub_0807066C(unit->maxHP(), 10);
        s32 finalHeal = 1;
        if (finalHeal < healAmount) finalHeal = healAmount;
        InitHeal(unit, finalHeal, true);
        
        PlayAnimation(Animation::LifeUpB, unit, unit);
    }
    
    return true;
}

inline StatusNumb::StatusNumb(u16 type, Unit* unit) : DefaultStatus(type, unit) { setRoundLimit(6); }
inline StatusNumb::~StatusNumb() {}
inline bool StatusNumb::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline StatusSleep::StatusSleep(u16 type, Unit* unit) : DefaultStatus(type, unit) { setTurnLimit(randS32(2, 3)); }
inline StatusSleep::~StatusSleep() {}
inline bool StatusSleep::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

ASM_FUNC("asm/non_matching/statusImpl/applyStatModifiers__11StatusSleep.inc", inline bool StatusSleep::applyStatModifiers());
ASM_FUNC("asm/non_matching/statusImpl/cleanup__11StatusSleep.inc", inline void StatusSleep::cleanup());

inline StatusForgetful::StatusForgetful(u16 type, Unit* unit) : DefaultStatus(type, unit) { setRoundLimit(6); }
inline StatusForgetful::~StatusForgetful() {}
inline bool StatusForgetful::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline StatusNauseous::StatusNauseous(u16 type, Unit* unit) : DefaultStatus(type, unit) {}
inline StatusNauseous::~StatusNauseous() {}
inline bool StatusNauseous::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline StatusFrozen::StatusFrozen(u16 type, Unit* unit) : DefaultStatus(type, unit) {}
inline StatusFrozen::~StatusFrozen() {}
inline bool StatusFrozen::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline StatusApologetic::StatusApologetic(u16 type, Unit* unit) : DefaultStatus(type, unit) {}
inline StatusApologetic::~StatusApologetic() {}
inline bool StatusApologetic::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline StatusLaughing::StatusLaughing(u16 type, Unit* unit) : DefaultStatus(type, unit) {}
inline StatusLaughing::~StatusLaughing() {}
inline bool StatusLaughing::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline StatusDance::StatusDance(u16 type, Unit* unit) : DefaultStatus(type, unit) {}
inline StatusDance::~StatusDance() {}
inline bool StatusDance::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline StatusDCMC::StatusDCMC(u16 type, Unit* unit) : DefaultStatus(type, unit) { setTurnLimit(randS32(2, 3)); }
inline StatusDCMC::~StatusDCMC() {}
inline bool StatusDCMC::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline StatusFell::StatusFell(u16 type, Unit* unit) : DefaultStatus(type, unit) { setTurnLimit(randS32(1, 2)); }
inline StatusFell::~StatusFell() {}
inline bool StatusFell::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline StatusStapled::StatusStapled(u16 type, Unit* unit) : DefaultStatus(type, unit) {}
inline StatusStapled::~StatusStapled() {}
inline bool StatusStapled::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline StatusNoBackSprite::StatusNoBackSprite(u16 type, Unit* unit) : DefaultStatus(type, unit) { setRoundLimit(1); }
inline StatusNoBackSprite::~StatusNoBackSprite() {}
inline bool StatusNoBackSprite::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline StatusParamMod::StatusParamMod(u16 type, Unit* unit) : DefaultStatus(type, unit) {
    mOffenseBase = this->unit()->offense();
    mDefenseBase = this->unit()->defense();
    mIQBase = this->unit()->iq();
    mSpeedBase = this->unit()->speed();
    mKindnessBase = this->unit()->kindness();
    mOffenseDelta = 0;
    mDefenseDelta = 0;
    mIQDelta = 0;
    mSpeedDelta = 0;
    mKindnessDelta = 0;
}
inline StatusParamMod::~StatusParamMod() {}
inline bool StatusParamMod::applyStatModifiers() {
    if (Status::applyStatModifiers() != true) return false;
    Unit* u = this->unit();
    
    s32 oldOffense = u->offense();
    s32 oldDefense = u->defense();
    s32 oldIQ = u->iq();
    s32 oldSpeed = u->speed();
    s32 oldKindness = u->kindness();
    
    u->setOffense(oldOffense + this->offenseMod());
    u->setDefense(oldDefense + this->defenseMod());
    u->setIQ(oldIQ + this->iqMod());
    u->setSpeed(oldSpeed + this->speedMod());
    u->setKindness(oldKindness + this->kindnessMod());
    
    this->mOffenseDelta = u->offense() - oldOffense;
    this->mDefenseDelta = u->defense() - oldDefense;
    this->mIQDelta = u->iq() - oldIQ;
    this->mSpeedDelta = u->speed() - oldSpeed;
    this->mKindnessDelta = u->kindness() - oldKindness;

    return true;
}

inline s32 StatusParamMod::offenseMod() { return 0; }
inline s32 StatusParamMod::defenseMod() { return 0; }
inline s32 StatusParamMod::iqMod() { return 0; }
inline s32 StatusParamMod::speedMod() { return 0; }
inline s32 StatusParamMod::kindnessMod() { return 0; }
inline void StatusParamMod::cleanup() {
    Unit* targetUnit = this->unit();
    
    targetUnit->setOffense(targetUnit->offense() - this->mOffenseDelta);
    targetUnit->setDefense(targetUnit->defense() - this->mDefenseDelta);
    targetUnit->setIQ(targetUnit->iq() - this->mIQDelta);
    targetUnit->setSpeed(targetUnit->speed() - this->mSpeedDelta);
    targetUnit->setKindness(targetUnit->kindness() - this->mKindnessDelta);
    
    Status::cleanup();
}

inline s32 StatusParamMod::offenseDelta() { return this->mOffenseDelta; }
inline s32 StatusParamMod::defenseDelta() { return this->mDefenseDelta; }
inline s32 StatusParamMod::iqDelta() { return this->mIQDelta; }
inline s32 StatusParamMod::speedDelta() { return this->mSpeedDelta; }
inline s32 StatusParamMod::kindnessDelta() { return this->mKindnessDelta; }
inline s32 StatusParamMod::offenseChange() { return this->unit()->offense() - this->mOffenseBase; }
inline s32 StatusParamMod::defenseChange() { return this->unit()->defense() - this->mDefenseBase; }
inline s32 StatusParamMod::iqChange() { return this->unit()->iq() - this->mIQBase; }
inline s32 StatusParamMod::speedChange() { return this->unit()->speed() - this->mSpeedBase; }
inline s32 StatusParamMod::kindnessChange() { return this->unit()->kindness() - this->mKindnessBase; }
ASM_FUNC("asm/non_matching/statusImpl/replaceStatus__14StatusParamMod.inc", inline bool StatusParamMod::replaceStatus(u16 a, u16 b));
inline bool StatusParamMod::dispelStatus(u16 type) {
    Unit* unit = this->unit();
    if (statusWearOff(unit, type, false) != true) return false;
    
    PlayAnimation(status_data_2(), unit, unit);
    inflictedMsg().print(Color::Black(), true);
    return true;
}

inline StatusCrying::StatusCrying(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusCrying::~StatusCrying() {}
inline bool StatusCrying::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline StatusFleas::StatusFleas(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusFleas::~StatusFleas() {}
inline bool StatusFleas::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline StatusDefend::StatusDefend(u16 type, Unit* unit) : StatusParamMod(type, unit) { setRoundLimit(1); }
inline StatusDefend::~StatusDefend() {}
inline bool StatusDefend::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline bool StatusDefend::applyStatModifiers() {
    if (Status::applyStatModifiers() != true) return false;

    Player* player = (Player*)Goods::tryCastPlayer(this->unit());
    s16 val = player->player_398();
    player->player_350(val >> 1);
    this->_5c = player->player_398() - val;

    return true;
}

inline void StatusDefend::cleanup() {
    Player* player = (Player*)Goods::tryCastPlayer(this->unit());
    player->player_350(player->player_398() - this->_5c);

    Status::cleanup();
}

inline StatusOffDownWeak::StatusOffDownWeak(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusOffDownWeak::~StatusOffDownWeak() {}
inline bool StatusOffDownWeak::applyStackStatus() {
    if (Status::applyStackStatus() == true) return true;
    Unit* unused = this->unit();

    if (this->replaceStatus(Status::OffUpMid, Status::OffUpWeak) == true) return true;
    if (this->replaceStatus(Status::OffUpStrong, Status::OffUpMid) == true) return true;
    if (this->replaceStatus(Status::MonkeyDanceOff, Status::OffDownMid) == true) return true;
    if (this->replaceStatus(Status::OffDownWeak, Status::OffDownMid) == true) return true;
    if (this->replaceStatus(Status::OffDownMid, Status::OffDownStrong) == true) return true;

    return false;
}

inline bool StatusOffDownWeak::cancelOpposite() {
    if (Status::cancelOpposite() == true) return true;
    Unit* unused = this->unit();
    if (this->dispelStatus(Status::MonkeyDanceOff) == true) return true;
    if (this->dispelStatus(Status::OffUpWeak) == true) return true;
    return false;
}

inline bool StatusOffDownWeak::disableAllStatuses() {
    if (Status::disableAllStatuses() == true) return true;
    Unit* unused = unit();
    if (unit()->hasStatus(Status::OffDownStrong) == true) return true;
    if (unit()->hasStatus(Status::ParamsUp) == true) return true;
    if (unit()->hasStatus(Status::ParamsDown) == true) return true;
    return false;
}

inline s32 StatusOffDownWeak::offenseMod() { return -sub_0807066C(this->unit()->offense() * 20, 100); }
inline Msg StatusOffDownWeak::fmtStatusMsg(u16 msg) {
    s32 val = this->offenseChange();
    if (val < 0) {
        val = -val;
    }
    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusOffDownMid::StatusOffDownMid(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusOffDownMid::~StatusOffDownMid() {}
inline bool StatusOffDownMid::applyStackStatus() {
    if (Status::applyStackStatus() == true) return true;
    Unit* unused = this->unit();

    if (this->replaceStatus(Status::MonkeyDanceOff, Status::OffDownWeak) == true) return true;
    if (this->replaceStatus(Status::OffUpWeak, Status::OffDownWeak) == true) return true;
    if (this->replaceStatus(Status::OffUpStrong, Status::OffUpWeak) == true) return true;
    if (this->replaceStatus(Status::MonkeyDanceOff, Status::OffDownStrong) == true) return true;
    if (this->replaceStatus(Status::OffDownWeak, Status::OffDownStrong) == true) return true;
    if (this->replaceStatus(Status::OffDownMid, Status::OffDownStrong) == true) return true;

    return false;
}

inline bool StatusOffDownMid::cancelOpposite() {
    if (Status::cancelOpposite() == true) return true;
    Unit* unused = unit();
    if (dispelStatus(Status::OffUpMid) == true) return true;
    return false;
}

inline bool StatusOffDownMid::disableAllStatuses() {
    if (Status::disableAllStatuses() == true) return true;
    if (unit()->hasStatus(Status::OffDownStrong) == true) return true;
    if (unit()->hasStatus(Status::ParamsUp) == true) return true;
    if (unit()->hasStatus(Status::ParamsDown) == true) return true;
    return false;
}

inline s32 StatusOffDownMid::offenseMod() { return -sub_0807066C(this->unit()->offense() * 30, 100); }
inline Msg StatusOffDownMid::fmtStatusMsg(u16 msg) {
    s32 val = this->offenseChange();
    if (val < 0) {
        val = -val;
    }
    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusOffDownStrong::StatusOffDownStrong(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusOffDownStrong::~StatusOffDownStrong() {}
inline bool StatusOffDownStrong::removeConflicting() {
    if (Status::removeConflicting() == true) return true;
    Unit* u = this->unit();
    
    if (statusWearOff(u, Status::MonkeyDanceOff, false) == true) return true;
    if (statusWearOff(u, Status::OffDownWeak, false) == true) return true;
    if (statusWearOff(u, Status::OffDownMid, false) == true) return true;

    return false;
}

inline bool StatusOffDownStrong::applyStackStatus() {
    if (Status::applyStackStatus() == true) return true;
    Unit* unused = this->unit();

    if (this->replaceStatus(Status::MonkeyDanceOff, Status::OffDownMid) == true) return true;
    if (this->replaceStatus(Status::OffUpWeak, Status::OffDownMid) == true) return true;
    if (this->replaceStatus(Status::OffUpMid, Status::OffDownWeak) == true) return true;

    return false;
}

inline bool StatusOffDownStrong::cancelOpposite() {
    if (Status::cancelOpposite() == true) return true;
    if (dispelStatus(Status::OffUpStrong) == true) return true;
    return false;
}

inline bool StatusOffDownStrong::disableAllStatuses() {
    if (Status::disableAllStatuses() == true) return true;
    if (unit()->hasStatus(Status::OffDownStrong) == true) return true;
    if (unit()->hasStatus(Status::ParamsUp) == true) return true;
    if (unit()->hasStatus(Status::ParamsDown) == true) return true;
    return false;
}

inline s32 StatusOffDownStrong::offenseMod() { return -sub_0807066C(this->unit()->offense() * 40, 100); }
inline Msg StatusOffDownStrong::fmtStatusMsg(u16 msg) {
    s32 val = this->offenseChange();
    if (val < 0) {
        val = -val;
    }
    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusDefDownWeak::StatusDefDownWeak(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusDefDownWeak::~StatusDefDownWeak() {}
inline bool StatusDefDownWeak::applyStackStatus() {
    if (Status::applyStackStatus() == true) return true;
    Unit* unused = this->unit();

    if (this->replaceStatus(Status::DefUpMid, Status::DefUpWeak) == true) return true;
    if (this->replaceStatus(Status::DefUpStrong, Status::DefUpMid) == true) return true;
    if (this->replaceStatus(Status::MonkeyDanceDef2, Status::DefDownMid) == true) return true;
    if (this->replaceStatus(Status::DefDownWeak, Status::DefDownMid) == true) return true;
    if (this->replaceStatus(Status::DefDownMid, Status::DefDownStrong) == true) return true;

    return false;
}

inline bool StatusDefDownWeak::cancelOpposite() {
    if (Status::cancelOpposite() == true) return true;
    Unit* unused = this->unit();
    if (this->dispelStatus(Status::MonkeyDanceDef) == true) return true;
    if (this->dispelStatus(Status::DefUpWeak) == true) return true;
    return false;
}

inline bool StatusDefDownWeak::disableAllStatuses() {
    if (Status::disableAllStatuses() == true) return true;
    if (unit()->hasStatus(Status::DefDownStrong) == true) return true;
    if (unit()->hasStatus(Status::ParamsUp) == true) return true;
    if (unit()->hasStatus(Status::ParamsDown) == true) return true;
    return false;
}

inline s32 StatusDefDownWeak::defenseMod() { return -sub_0807066C(this->unit()->defense() * 20, 100); }
inline Msg StatusDefDownWeak::fmtStatusMsg(u16 msg) {
    s32 val = this->defenseChange();
    if (val < 0) {
        val = -val;
    }
    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusDefDownMid::StatusDefDownMid(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusDefDownMid::~StatusDefDownMid() {}
inline bool StatusDefDownMid::applyStackStatus() {
    if (Status::applyStackStatus() == true) return true;
    Unit* unused = this->unit(); 
    
    if (this->replaceStatus(Status::MonkeyDanceDef, Status::DefDownWeak) == true) return true;
    if (this->replaceStatus(Status::DefUpWeak, Status::DefDownWeak) == true) return true;
    if (this->replaceStatus(Status::DefUpStrong, Status::DefUpWeak) == true) return true;
    if (this->replaceStatus(Status::MonkeyDanceDef2, Status::DefDownStrong) == true) return true;
    if (this->replaceStatus(Status::DefDownWeak, Status::DefDownStrong) == true) return true;
    if (this->replaceStatus(Status::DefDownMid, Status::DefDownStrong) == true) return true;

    return false;
}

inline bool StatusDefDownMid::cancelOpposite() {
    if (Status::cancelOpposite() == true) return true;

    if (this->dispelStatus(Status::DefUpMid) == true) return true;

    return false;
}

inline bool StatusDefDownMid::disableAllStatuses() {
    if (Status::disableAllStatuses() == true) return true;
    if (this->unit()->hasStatus(Status::DefDownStrong) == true) return true;
    if (this->unit()->hasStatus(Status::ParamsUp) == true) return true;
    if (this->unit()->hasStatus(Status::ParamsDown) == true) return true;
    return false;
}

inline s32 StatusDefDownMid::defenseMod() { return -sub_0807066C(this->unit()->defense() * 30, 100); }
inline Msg StatusDefDownMid::fmtStatusMsg(u16 msg) {
    s32 val = this->defenseChange();
    if (val < 0) {
        val = -val;
    }
    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusDefDownStrong::StatusDefDownStrong(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusDefDownStrong::~StatusDefDownStrong() {}
inline bool StatusDefDownStrong::removeConflicting() {
    if (Status::removeConflicting() == true) return true;
    Unit* u = this->unit();
    
    if (statusWearOff(u, Status::MonkeyDanceDef2, false) == true) return true;
    if (statusWearOff(u, Status::DefDownWeak, false) == true) return true;
    if (statusWearOff(u, Status::DefDownMid, false) == true) return true;

    return false;
}

inline bool StatusDefDownStrong::applyStackStatus() {
    if (Status::applyStackStatus() == true) return true;
    Unit* unused = this->unit();

    if (this->replaceStatus(Status::MonkeyDanceDef, Status::DefDownMid) == true) return true;
    if (this->replaceStatus(Status::DefUpWeak, Status::DefDownMid) == true) return true;
    if (this->replaceStatus(Status::DefUpMid, Status::DefDownWeak) == true) return true;

    return false;
}

inline bool StatusDefDownStrong::cancelOpposite() {
    if (Status::cancelOpposite() == true) return true;
    if (dispelStatus(Status::DefUpStrong) == true) return true;
    return false;
}

inline bool StatusDefDownStrong::disableAllStatuses() {
    if (Status::disableAllStatuses() == true) return true;
    if (unit()->hasStatus(Status::DefDownStrong) == true) return true;
    if (unit()->hasStatus(Status::ParamsUp) == true) return true;
    if (unit()->hasStatus(Status::ParamsDown) == true) return true;
    return false;
}

inline s32 StatusDefDownStrong::defenseMod() { return -sub_0807066C(this->unit()->defense() * 40, 100); }
inline Msg StatusDefDownStrong::fmtStatusMsg(u16 msg) {
    s32 val = this->defenseChange();
    if (val < 0) {
        val = -val;
    }
    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusOffUpWeak::StatusOffUpWeak(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusOffUpWeak::~StatusOffUpWeak() {}
inline bool StatusOffUpWeak::applyStackStatus() {
    if (Status::applyStackStatus() == true) return true;
    Unit* unused = this->unit();

    if (this->replaceStatus(Status::MonkeyDanceOff, Status::OffUpMid) == true) return true;
    if (this->replaceStatus(Status::OffUpWeak, Status::OffUpMid) == true) return true;
    if (this->replaceStatus(Status::OffUpMid, Status::OffUpStrong) == true) return true;
    if (this->replaceStatus(Status::OffDownMid, Status::OffDownWeak) == true) return true;
    if (this->replaceStatus(Status::OffDownStrong, Status::OffDownMid) == true) return true;

    return false;
}

inline bool StatusOffUpWeak::cancelOpposite() {
    if (Status::cancelOpposite() == true) return true;
    Unit* unused = this->unit();
    if (this->dispelStatus(Status::MonkeyDanceOff2) == true) return true;
    if (this->dispelStatus(Status::OffDownWeak) == true) return true;
    return false;
}

inline bool StatusOffUpWeak::disableAllStatuses() {
    if (Status::disableAllStatuses() == true) return true;
    if (unit()->hasStatus(Status::OffUpStrong) == true) return true;
    if (unit()->hasStatus(Status::ParamsUp) == true) return true;
    if (unit()->hasStatus(Status::ParamsDown) == true) return true;
    return false;
}

inline s32 StatusOffUpWeak::offenseMod() { return sub_0807066C(this->unit()->offense() * 20, 100); }
inline Msg StatusOffUpWeak::fmtStatusMsg(u16 msg) {
    s32 val = this->offenseChange();
    if (val < 0) {
        val = -val;
    }
    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusOffUpMid::StatusOffUpMid(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusOffUpMid::~StatusOffUpMid() {}
inline bool StatusOffUpMid::applyStackStatus() {
    if (Status::applyStackStatus() == true) return true;
    Unit* unused = this->unit();

    if (this->replaceStatus(Status::MonkeyDanceOff, Status::OffUpStrong) == true) return true;
    if (this->replaceStatus(Status::OffUpWeak, Status::OffUpStrong) == true) return true;
    if (this->replaceStatus(Status::OffUpMid, Status::OffUpStrong) == true) return true;
    if (this->replaceStatus(Status::MonkeyDanceOff2, Status::OffUpWeak) == true) return true;
    if (this->replaceStatus(Status::OffDownWeak, Status::OffUpWeak) == true) return true;
    if (this->replaceStatus(Status::OffDownStrong, Status::OffDownWeak) == true) return true;

    return false;
}

inline bool StatusOffUpMid::cancelOpposite() {
    if (Status::cancelOpposite() == true) return true;
    if (dispelStatus(Status::OffDownMid) == true) return true;
    return false;
}

inline bool StatusOffUpMid::disableAllStatuses() {
    if (Status::disableAllStatuses() == true) return true;
    if (unit()->hasStatus(Status::OffUpStrong) == true) return true;
    if (unit()->hasStatus(Status::ParamsUp) == true) return true;
    if (unit()->hasStatus(Status::ParamsDown) == true) return true;
    return false;
}

inline s32 StatusOffUpMid::offenseMod() { return sub_0807066C(this->unit()->offense() * 30, 100); }
inline Msg StatusOffUpMid::fmtStatusMsg(u16 msg) {
    s32 val = this->offenseChange();
    if (val < 0) {
        val = -val;
    }
    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusOffUpStrong::StatusOffUpStrong(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusOffUpStrong::~StatusOffUpStrong() {}
inline bool StatusOffUpStrong::removeConflicting() {
    if (Status::removeConflicting() == true) return true;
    Unit* u = this->unit();
    
    if (statusWearOff(u, Status::MonkeyDanceOff, false) == true) return true;
    if (statusWearOff(u, Status::OffUpWeak, false) == true) return true;
    if (statusWearOff(u, Status::OffUpMid, false) == true) return true;

    return false;
}

inline bool StatusOffUpStrong::applyStackStatus() {
    if (Status::applyStackStatus() == true) return true;
    Unit* unused = this->unit();

    if (this->replaceStatus(Status::MonkeyDanceOff2, Status::OffUpMid) == true) return true;
    if (this->replaceStatus(Status::OffDownWeak, Status::OffUpMid) == true) return true;
    if (this->replaceStatus(Status::OffDownMid, Status::OffUpWeak) == true) return true;

    return false;
}

inline bool StatusOffUpStrong::cancelOpposite() {
    if (Status::cancelOpposite() == true) return true;
    if (dispelStatus(Status::OffDownStrong) == true) return true;
    return false;
}

inline bool StatusOffUpStrong::disableAllStatuses() {
    if (Status::disableAllStatuses() == true) return true;
    if (unit()->hasStatus(Status::OffUpStrong) == true) return true;
    if (unit()->hasStatus(Status::ParamsUp) == true) return true;
    if (unit()->hasStatus(Status::ParamsDown) == true) return true;
    return false;
}

inline s32 StatusOffUpStrong::offenseMod() { return sub_0807066C(this->unit()->offense() * 40, 100); }
inline Msg StatusOffUpStrong::fmtStatusMsg(u16 msg) {
    s32 val = this->offenseChange();
    if (val < 0) {
        val = -val;
    }
    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusDefUpWeak::StatusDefUpWeak(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusDefUpWeak::~StatusDefUpWeak() {}
inline bool StatusDefUpWeak::applyStackStatus() {
    if (Status::applyStackStatus() == true) return true;
    Unit* unused = this->unit();

    if (this->replaceStatus(Status::MonkeyDanceDef, Status::DefUpMid) == true) return true;
    if (this->replaceStatus(Status::DefUpWeak, Status::DefUpMid) == true) return true;
    if (this->replaceStatus(Status::DefUpMid, Status::DefUpStrong) == true) return true;
    if (this->replaceStatus(Status::DefDownMid, Status::DefDownWeak) == true) return true;
    if (this->replaceStatus(Status::DefDownStrong, Status::DefDownMid) == true) return true;

    return false;
}

inline bool StatusDefUpWeak::cancelOpposite() {
    if (Status::cancelOpposite() == true) return true;
    Unit* unused = this->unit();
    if (this->dispelStatus(Status::MonkeyDanceDef2) == true) return true;
    if (this->dispelStatus(Status::DefDownWeak) == true) return true;
    return false;
}

inline bool StatusDefUpWeak::disableAllStatuses() {
    if (Status::disableAllStatuses() == true) return true;
    if (unit()->hasStatus(Status::DefUpStrong) == true) return true;
    if (unit()->hasStatus(Status::ParamsUp) == true) return true;
    if (unit()->hasStatus(Status::ParamsDown) == true) return true;
    return false;
}

inline s32 StatusDefUpWeak::defenseMod() { return sub_0807066C(this->unit()->defense() * 20, 100); }
inline Msg StatusDefUpWeak::fmtStatusMsg(u16 msg) {
    s32 val = this->defenseChange();
    if (val < 0) {
        val = -val;
    }
    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusDefUpMid::StatusDefUpMid(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusDefUpMid::~StatusDefUpMid() {}
inline bool StatusDefUpMid::applyStackStatus() {
    if (Status::applyStackStatus() == true) return true;
    Unit* unused = this->unit();
    
    if (this->replaceStatus(Status::MonkeyDanceDef, Status::DefUpStrong) == true) return true;
    if (this->replaceStatus(Status::DefUpWeak, Status::DefUpStrong) == true) return true;
    if (this->replaceStatus(Status::DefUpMid, Status::DefUpStrong) == true) return true;
    if (this->replaceStatus(Status::MonkeyDanceDef, Status::DefUpWeak) == true) return true;
    if (this->replaceStatus(Status::DefDownWeak, Status::DefUpWeak) == true) return true;
    if (this->replaceStatus(Status::DefDownStrong, Status::DefDownWeak) == true) return true;

    return false;
}

inline bool StatusDefUpMid::cancelOpposite() {
    if (Status::cancelOpposite() == true) return true;
    if (dispelStatus(Status::DefDownMid) == true) return true;
    return false;
}

inline bool StatusDefUpMid::disableAllStatuses() {
    if (Status::disableAllStatuses() == true) return true;
    if (unit()->hasStatus(Status::DefUpStrong) == true) return true;
    if (unit()->hasStatus(Status::ParamsUp) == true) return true;
    if (unit()->hasStatus(Status::ParamsDown) == true) return true;
    return false;
}

inline s32 StatusDefUpMid::defenseMod() { return sub_0807066C(this->unit()->defense() * 30, 100); }
inline Msg StatusDefUpMid::fmtStatusMsg(u16 msg) {
    s32 val = this->defenseChange();
    if (val < 0) {
        val = -val;
    }
    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusDefUpStrong::StatusDefUpStrong(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusDefUpStrong::~StatusDefUpStrong() {}
inline bool StatusDefUpStrong::removeConflicting() {
    if (Status::removeConflicting() == true) return true;
    Unit* u = this->unit();
    
    if (statusWearOff(u, Status::MonkeyDanceDef, false) == true) return false;
    if (statusWearOff(u, Status::DefUpWeak, false) == true) return true;
    if (statusWearOff(u, Status::DefUpMid, false) == true) return true;

    return false;
}

inline bool StatusDefUpStrong::applyStackStatus() {
    if (Status::applyStackStatus() == true) return true;
    Unit* unused = this->unit();

    if (this->replaceStatus(Status::MonkeyDanceDef, Status::DefUpMid) == true) return true;
    if (this->replaceStatus(Status::DefDownWeak, Status::DefUpMid) == true) return true;
    if (this->replaceStatus(Status::DefDownMid, Status::DefUpWeak) == true) return true;

    return false;
}

inline bool StatusDefUpStrong::cancelOpposite() {
    if (Status::cancelOpposite() == true) return true;
    if (dispelStatus(Status::DefDownStrong) == true) return true;
    return false;
}

inline bool StatusDefUpStrong::disableAllStatuses() {
    if (Status::disableAllStatuses() == true) return true;
    if (unit()->hasStatus(Status::DefUpStrong) == true) return true;
    if (unit()->hasStatus(Status::ParamsUp) == true) return true;
    if (unit()->hasStatus(Status::ParamsDown) == true) return true;
    return false;
}

inline s32 StatusDefUpStrong::defenseMod() { return sub_0807066C(this->unit()->defense() * 40, 100); }
inline Msg StatusDefUpStrong::fmtStatusMsg(u16 msg) {
    s32 val = this->defenseChange();
    if (val < 0) {
        val = -val;
    }

    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusParamsUp::StatusParamsUp(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusParamsUp::~StatusParamsUp() {}
inline bool StatusParamsUp::removeConflicting() {
    if (Status::removeConflicting() == true) return true;
    Unit* u = this->unit();
    
    if (u->hasStatus(Status::MonkeyDanceOff) == true) {
        u->removeStatus(Status::MonkeyDanceOff);
        return true;
    }
    if (u->hasStatus(Status::OffUpWeak) == true) {
        u->removeStatus(Status::OffUpWeak);
        return true;
    }
    if (u->hasStatus(Status::OffUpMid) == true) {
        u->removeStatus(Status::OffUpMid);
        return true;
    }
    if (u->hasStatus(Status::OffUpStrong) == true) {
        u->removeStatus(Status::OffUpStrong);
        return true;
    }
    
    if (u->hasStatus(Status::MonkeyDanceDef) == true) {
        u->removeStatus(Status::MonkeyDanceDef);
        return true;
    }
    if (u->hasStatus(Status::DefUpWeak) == true) {
        u->removeStatus(Status::DefUpWeak);
        return true;
    }
    if (u->hasStatus(Status::DefUpMid) == true) {
        u->removeStatus(Status::DefUpMid);
        return true;
    }
    if (u->hasStatus(Status::DefUpStrong) == true) {
        u->removeStatus(Status::DefUpStrong);
        return true;
    }
    
    if (u->hasStatus(Status::MonkeyDanceOff2) == true) {
        u->removeStatus(Status::MonkeyDanceOff2);
        return true;
    }
    if (u->hasStatus(Status::OffDownWeak) == true) {
        u->removeStatus(Status::OffDownWeak);
        return true;
    }
    if (u->hasStatus(Status::OffDownMid) == true) {
        u->removeStatus(Status::OffDownMid);
        return true;
    }
    if (u->hasStatus(Status::OffDownStrong) == true) {
        u->removeStatus(Status::OffDownStrong);
        return true;
    }
    
    if (u->hasStatus(Status::MonkeyDanceDef2) == true) {
        u->removeStatus(Status::MonkeyDanceDef2);
        return true;
    }
    if (u->hasStatus(Status::DefDownWeak) == true) {
        u->removeStatus(Status::DefDownWeak);
        return true;
    }
    if (u->hasStatus(Status::DefDownMid) == true) {
        u->removeStatus(Status::DefDownMid);
        return true;
    }
    if (u->hasStatus(Status::DefDownStrong) == true) {
        u->removeStatus(Status::DefDownStrong);
        return true;
    }

    return false;
}

inline bool StatusParamsUp::disableAllStatuses() {
    if (Status::disableAllStatuses() == true) return true;
    if (unit()->hasStatus(type()) == true) return true;
    if (unit()->hasStatus(Status::ParamsDown) == true) return true;
    return false;
}

inline s32 StatusParamsUp::offenseMod() { return sub_0807066C(this->unit()->offense() * 50, 100); }
inline s32 StatusParamsUp::defenseMod() { return sub_0807066C(this->unit()->defense() * 50, 100); }
inline s32 StatusParamsUp::iqMod() { return sub_0807066C(this->unit()->iq() * 40, 100); }
inline s32 StatusParamsUp::speedMod() { return sub_0807066C(this->unit()->speed() * 40, 100); }

inline StatusParamsDown::StatusParamsDown(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusParamsDown::~StatusParamsDown() {}
inline bool StatusParamsDown::removeConflicting() {
    if (Status::removeConflicting() == true) return true;
    Unit* u = this->unit();
    
    if (u->hasStatus(Status::MonkeyDanceOff) == true) {
        u->removeStatus(Status::MonkeyDanceOff);
        return true;
    }
    if (u->hasStatus(Status::OffUpWeak) == true) {
        u->removeStatus(Status::OffUpWeak);
        return true;
    }
    if (u->hasStatus(Status::OffUpMid) == true) {
        u->removeStatus(Status::OffUpMid);
        return true;
    }
    if (u->hasStatus(Status::OffUpStrong) == true) {
        u->removeStatus(Status::OffUpStrong);
        return true;
    }
    
    if (u->hasStatus(Status::MonkeyDanceDef) == true) {
        u->removeStatus(Status::MonkeyDanceDef);
        return true;
    }
    if (u->hasStatus(Status::DefUpWeak) == true) {
        u->removeStatus(Status::DefUpWeak);
        return true;
    }
    if (u->hasStatus(Status::DefUpMid) == true) {
        u->removeStatus(Status::DefUpMid);
        return true;
    }
    if (u->hasStatus(Status::DefUpStrong) == true) {
        u->removeStatus(Status::DefUpStrong);
        return true;
    }
    
    if (u->hasStatus(Status::MonkeyDanceOff2) == true) {
        u->removeStatus(Status::MonkeyDanceOff2);
        return true;
    }
    if (u->hasStatus(Status::OffDownWeak) == true) {
        u->removeStatus(Status::OffDownWeak);
        return true;
    }
    if (u->hasStatus(Status::OffDownMid) == true) {
        u->removeStatus(Status::OffDownMid);
        return true;
    }
    if (u->hasStatus(Status::OffDownStrong) == true) {
        u->removeStatus(Status::OffDownStrong);
        return true;
    }
    
    if (u->hasStatus(Status::MonkeyDanceDef2) == true) {
        u->removeStatus(Status::MonkeyDanceDef2);
        return true;
    }
    if (u->hasStatus(Status::DefDownWeak) == true) {
        u->removeStatus(Status::DefDownWeak);
        return true;
    }
    if (u->hasStatus(Status::DefDownMid) == true) {
        u->removeStatus(Status::DefDownMid);
        return true;
    }
    if (u->hasStatus(Status::DefDownStrong) == true) {
        u->removeStatus(Status::DefDownStrong);
        return true;
    }

    return false;
}

inline bool StatusParamsDown::disableAllStatuses() {
    if (Status::disableAllStatuses() == true) return true;
    if (unit()->hasStatus(Status::ParamsUp) == true) return true;
    if (unit()->hasStatus(type()) == true) return true;
    return false;
}

inline s32 StatusParamsDown::offenseMod() { return -sub_0807066C(this->unit()->offense() * 40, 100); }
inline s32 StatusParamsDown::defenseMod() { return -sub_0807066C(this->unit()->defense() * 40, 100); }
inline s32 StatusParamsDown::iqMod() { return -sub_0807066C(this->unit()->iq() * 30, 100); }
inline s32 StatusParamsDown::speedMod() { return -sub_0807066C(this->unit()->speed() * 30, 100); }

inline StatusMonkeyDanceOff::StatusMonkeyDanceOff(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusMonkeyDanceOff::~StatusMonkeyDanceOff() {}
inline bool StatusMonkeyDanceOff::applyStackStatus() {
    if (Status::applyStackStatus() == true) return true;
    Unit* unused = this->unit();

    if (this->replaceStatus(Status::OffDownMid, Status::OffDownWeak) == true) return true;
    if (this->replaceStatus(Status::OffDownStrong, Status::OffDownMid) == true) return true;

    return false;
}

inline bool StatusMonkeyDanceOff::cancelOpposite() {
    if (Status::cancelOpposite() == true) return true;
    Unit* unused = this->unit();

    if (this->dispelStatus(Status::MonkeyDanceOff2) == true) return true;
    if (this->dispelStatus(Status::OffDownWeak) == true) return true;
    return false;
}

inline bool StatusMonkeyDanceOff::disableAllStatuses() {
    if (Status::disableAllStatuses() == true) return true;
    Unit* u = unit();
    if (u->hasStatus(Status::MonkeyDanceOff) == true) return true;
    if (u->hasStatus(Status::OffUpWeak) == true) return true;
    if (u->hasStatus(Status::OffUpMid) == true) return true;
    if (u->hasStatus(Status::OffUpStrong) == true) return true;
    if (unit()->hasStatus(Status::ParamsUp) == true) return true;
    if (unit()->hasStatus(Status::ParamsDown) == true) return true;
    return false;
}

inline s32 StatusMonkeyDanceOff::offenseMod() { return sub_0807066C(this->unit()->offense() * 20, 100); }
inline Msg StatusMonkeyDanceOff::fmtStatusMsg(u16 msg) {
    s32 val = this->offenseChange();
    if (val < 0) {
        val = -val;
    }
    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusMonkeyDanceDef::StatusMonkeyDanceDef(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusMonkeyDanceDef::~StatusMonkeyDanceDef() {}
ASM_FUNC("asm/non_matching/statusImpl/applyStackStatus__20StatusMonkeyDanceDef.inc", inline bool StatusMonkeyDanceDef::applyStackStatus());
ASM_FUNC("asm/non_matching/statusImpl/cancelOpposite__20StatusMonkeyDanceDef.inc", inline bool StatusMonkeyDanceDef::cancelOpposite());
ASM_FUNC("asm/non_matching/statusImpl/disableAllStatuses__20StatusMonkeyDanceDef.inc", inline bool StatusMonkeyDanceDef::disableAllStatuses());
inline s32 StatusMonkeyDanceDef::defenseMod() { return sub_0807066C(this->unit()->defense() * 20, 100); }
inline Msg StatusMonkeyDanceDef::fmtStatusMsg(u16 msg) {
    s32 val = this->defenseChange();
    if (val < 0) {
        val = -val;
    }
    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusMonkeyDanceSP::StatusMonkeyDanceSP(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusMonkeyDanceSP::~StatusMonkeyDanceSP() {}
inline bool StatusMonkeyDanceSP::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline s32 StatusMonkeyDanceSP::speedMod() { return sub_0807066C(this->unit()->speed() * 150, 100); }
inline Msg StatusMonkeyDanceSP::fmtStatusMsg(u16 msg) {
    s32 val = this->speedChange();
    if (val < 0) {
        val = -val;
    }
    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusMonkeyDanceIQ::StatusMonkeyDanceIQ(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusMonkeyDanceIQ::~StatusMonkeyDanceIQ() {}
inline bool StatusMonkeyDanceIQ::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline s32 StatusMonkeyDanceIQ::iqMod() { return sub_0807066C(this->unit()->iq() * 50, 100); }
inline Msg StatusMonkeyDanceIQ::fmtStatusMsg(u16 msg) {
    s32 val = this->iqChange();
    if (val < 0) {
        val = -val;
    }
    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusMonkeyDanceOff2::StatusMonkeyDanceOff2(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusMonkeyDanceOff2::~StatusMonkeyDanceOff2() {}
inline bool StatusMonkeyDanceOff2::applyStackStatus() {
    if (Status::applyStackStatus() == true) return true;
    Unit* unused = this->unit();

    if (this->replaceStatus(Status::OffUpMid, Status::OffUpWeak) == true) return true;
    if (this->replaceStatus(Status::OffUpStrong, Status::OffUpMid) == true) return true;

    return false;
}

inline bool StatusMonkeyDanceOff2::cancelOpposite() {
    if (Status::cancelOpposite() == true) return true;
    Unit* unused = this->unit();

    if (this->dispelStatus(Status::MonkeyDanceOff) == true) return true;
    if (this->dispelStatus(Status::OffUpWeak) == true) return true;
    return false;
}

inline bool StatusMonkeyDanceOff2::disableAllStatuses() {
    if (Status::disableAllStatuses() == true) return true;
    Unit* u = unit();
    if (u->hasStatus(Status::MonkeyDanceOff2) == true) return true;
    if (u->hasStatus(Status::OffDownWeak) == true) return true;
    if (u->hasStatus(Status::OffDownMid) == true) return true;
    if (u->hasStatus(Status::OffDownStrong) == true) return true;
    if (unit()->hasStatus(Status::ParamsUp) == true) return true;
    if (unit()->hasStatus(Status::ParamsDown) == true) return true;
    return false;
}

inline s32 StatusMonkeyDanceOff2::offenseMod() { return -sub_0807066C(this->unit()->offense() * 20, 100); }
inline Msg StatusMonkeyDanceOff2::fmtStatusMsg(u16 msg) {
    s32 val = this->offenseChange();
    if (val < 0) {
        val = -val;
    }
    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusMonkeyDanceDef2::StatusMonkeyDanceDef2(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusMonkeyDanceDef2::~StatusMonkeyDanceDef2() {}
ASM_FUNC("asm/non_matching/statusImpl/applyStackStatus__21StatusMonkeyDanceDef2.inc", inline bool StatusMonkeyDanceDef2::applyStackStatus());
ASM_FUNC("asm/non_matching/statusImpl/cancelOpposite__21StatusMonkeyDanceDef2.inc", inline bool StatusMonkeyDanceDef2::cancelOpposite());
ASM_FUNC("asm/non_matching/statusImpl/disableAllStatuses__21StatusMonkeyDanceDef2.inc", inline bool StatusMonkeyDanceDef2::disableAllStatuses());
inline s32 StatusMonkeyDanceDef2::defenseMod() { return -sub_0807066C(this->unit()->defense() * 20, 100); }
inline Msg StatusMonkeyDanceDef2::fmtStatusMsg(u16 msg) {
    s32 val = this->defenseChange();
    if (val < 0) {
        val = -val;
    }
    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusMonkeyDanceSP2::StatusMonkeyDanceSP2(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusMonkeyDanceSP2::~StatusMonkeyDanceSP2() {}
inline bool StatusMonkeyDanceSP2::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline s32 StatusMonkeyDanceSP2::speedMod() { return -sub_0807066C(this->unit()->speed() * 25, 100); }
inline Msg StatusMonkeyDanceSP2::fmtStatusMsg(u16 msg) {
    s32 val = this->speedChange();
    if (val < 0) {
        val = -val;
    }
    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusMonkeyDanceIQ2::StatusMonkeyDanceIQ2(u16 type, Unit* unit) : StatusParamMod(type, unit) {}
inline StatusMonkeyDanceIQ2::~StatusMonkeyDanceIQ2() {}
inline bool StatusMonkeyDanceIQ2::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline s32 StatusMonkeyDanceIQ2::iqMod() { return -sub_0807066C(this->unit()->iq() * 25, 100); }
inline Msg StatusMonkeyDanceIQ2::fmtStatusMsg(u16 msg) {
    s32 val = this->iqChange();
    if (val < 0) {
        val = -val;
    }
    return ROMStrFmt(msg, Msg::bcd(val), this->unit()->name(), Msg::Msg());
}

inline StatusStrange::StatusStrange(u16 type, Unit* unit) : DefaultStatus(type, unit) {}
inline StatusStrange::~StatusStrange() {}
inline bool StatusStrange::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->getStatusTypeCount(type()) <= 1) {
            return false;
        }
    }
    return true;
}

inline StatusSmelly::StatusSmelly(u16 type, Unit* unit) : DefaultStatus(type, unit) {}
inline StatusSmelly::~StatusSmelly() {}
inline bool StatusSmelly::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

inline StatusNoExp::StatusNoExp(u16 type, Unit* unit) : DefaultStatus(type, unit) {}
inline StatusNoExp::~StatusNoExp() {}
inline bool StatusNoExp::disableAllStatuses() {
    if (Status::disableAllStatuses() != true) {
        if (unit()->hasStatus(type()) != true) {
            return false;
        }
    }
    return true;
}

#endif  // BATTLE_STATUS_IMPL_H
