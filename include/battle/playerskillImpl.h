#ifndef BATTLE_PLAYER_SKILL_IMPL_H
#define BATTLE_PLAYER_SKILL_IMPL_H

#include "battle/clock.h"
#include "battle/goodsImpl.h"
#include "battle/keyFocusManager.h"
#include "battle/keypad.h"
#include "battle/monster.h"
#include "battle/playerskill.h"
#include "battle/rhythm.h"
#include "battle/sndmon.h"
#include "battle/sound.h"
#include "factory.h"
#include "global.h"

extern "C" void sub_08073270();
extern "C" Sound* sub_08074614();
extern u32 gUnknown_02002210;
extern u32 gUnknown_02002214;

extern "C" const ClockData gUnknown_080F5FE4;
extern "C" const ClockData gUnknown_080F5FEC;
extern "C" const ClockData gUnknown_080F5FF4;
extern "C" const ClockData gUnknown_080F5FFC;

class PlayerSkillFactory {
public:
    static void init();
    static void put(u16 id, void* (*spawn)(u16 id, Unit* user));
    static void* create(u16 id, Unit* user);
};

class DefaultPlayerSkill : public PlayerSkill {
public:
    DefaultPlayerSkill(u16 id, Unit* user);
    virtual ~DefaultPlayerSkill();

    virtual s32 hitChance() const;
};

class DusterSkill : public DefaultPlayerSkill {
public:
    DusterSkill(u16 id, Unit* user);

    virtual bool fire();
    virtual Action* action_1c0();
    virtual void sub_0809F9F0();
    virtual Msg action_1d8() const;
    virtual u32 action_1e0();
};

class Sniff : public DefaultPlayerSkill {
public:
    Sniff(u16 id, Unit* user);
    virtual ~Sniff();

    virtual void tellUseMessage();
    virtual u8 calcDidHit(Unit* target);
    virtual void tellMissed(Unit* target);
    virtual bool isResisted(Unit* target);
    virtual void tellResisted(Unit* target);
    virtual void onSuccess(Unit* target);
    virtual bool fire();
    virtual Action* action_1c0();
};

class SalsaSkill : public DefaultPlayerSkill {
public:
    SalsaSkill(u16 id, Unit* user);

    virtual bool fire();
    virtual Action* action_1c0();
};

class SirenBeetle : public DusterSkill {
public:
    SirenBeetle(u16 id, Unit* user);
    virtual ~SirenBeetle();

    virtual void playAnim();
    virtual u8 calcDidHit(Unit* target);
    virtual void tellMissed(Unit* target);
    virtual bool isResisted(Unit* target);
    virtual void tellResisted(Unit* target);
    virtual void onSuccess(Unit* target);
};

class QuickFlip : public DusterSkill {
public:
    QuickFlip(u16 id, Unit* user);
    virtual ~QuickFlip();

    virtual void tellUseMessage();
};

class CantAttackMaskedMan : public DefaultPlayerSkill {
public:
    CantAttackMaskedMan(u16 id, Unit* user);
    virtual ~CantAttackMaskedMan();

    virtual void tellUseMessage();
};

class Run : public DefaultPlayerSkill {
public:
    Run(u16 id, Unit* user);
    virtual ~Run();

    virtual void tellUseMessage();
    virtual u8 calcDidHit(Unit* target);
    virtual void tellMissed(Unit* target);
    virtual void onSuccess(Unit* target);
};

class Dance : public SalsaSkill {
public:
    Dance(u16 id, Unit* user);
    virtual ~Dance();

    virtual void onInflictStatus(Unit* target);
};

class MakeLaugh : public SalsaSkill {
public:
    MakeLaugh(u16 id, Unit* user);
    virtual ~MakeLaugh();

    virtual void tellUseMessage();
    virtual u8 calcDidHit(Unit* target);
    virtual void tellMissed(Unit* target);
    virtual bool isResisted(Unit* target);
    virtual void tellResisted(Unit* target);
};

class Apologize : public SalsaSkill {
public:
    Apologize(u16 id, Unit* user);
    virtual ~Apologize();

    virtual void tellUseMessage();
    virtual u8 calcDidHit(Unit* target);
    virtual void tellMissed(Unit* target);
    virtual bool isResisted(Unit* target);
    virtual void tellResisted(Unit* target);
};

class TickleStick : public DusterSkill {
public:
    TickleStick(u16 id, Unit* user);
    virtual ~TickleStick();
};

class ScaryMask : public DusterSkill {
public:
    ScaryMask(u16 id, Unit* user);
    virtual ~ScaryMask();
};

class SmokeBomb : public DusterSkill {
public:
    SmokeBomb(u16 id, Unit* user);
    virtual ~SmokeBomb();
};

class HypnoPendulum : public DusterSkill {
public:
    HypnoPendulum(u16 id, Unit* user);
    virtual ~HypnoPendulum();
};

class WallStaple : public DusterSkill {
public:
    WallStaple(u16 id, Unit* user);
    virtual ~WallStaple();

    virtual void tellResisted(Unit* target);
};

class Bash : public DefaultPlayerSkill {
public:
    Bash(u16 id, Unit* user);
    virtual ~Bash();

    virtual u8 calcDidHit(Unit* target);
    virtual bool isResisted(Unit* target);
    virtual void onAttack(Unit* target);
    virtual s32 hitChance() const;

    virtual u16 sub_0809ED04(Unit*) const;
    virtual u16 sub_0809EC44() const;
    virtual u16 sub_0809EC04() const;
    virtual void sub_0809EBBC();
    virtual bool sub_0809EBA8();
    virtual bool sub_0809EB94();
    virtual bool sub_0809EAF0(Unit*);
    virtual bool sub_0809EAA4(Monster*);
    virtual void sub_0809E954(Monster*);
    virtual void sub_0809E910();
    virtual bool sub_0809E8F0(s32 state, bool force);

    /* 0x4C */ u32 _4C;  // unconfirmed filler
    /* 0x50 */ u32 _50;
    /* 0x54 */ u32 _54;
    /* 0x58 */ u32 _58;
    /* 0x5C */ UnnamedSndMon* _BashTargetMonster;
    /* 0x60 */ Sound mSound;
};  // size: 0x98

FACTORY(DefaultPlayerSkill, (u16 id, Unit* user), (id, user));
FACTORY(Bash, (u16 id, Unit* user), (id, user));


// hack: should really be DefaultGuest::callback(Event&) but callback format requires we do it like this for now
// RhythmIn
inline void sub_0809D838(Base* base, Event* rhythmin) {
    Bash* bash = static_cast<Bash*>(base);
    if (bash->_58 == 1) {
        bash->sub_0809E8F0(2, false);
    }
}

// RhythmOut
inline void sub_0809D7D4(Base* base, Event* rhythmout) {
    Bash* bash = static_cast<Bash*>(base);
    switch (bash->_58) {
    case 2:
        bash->sub_0809E8F0(4, false);
        break;
    case 3:
        bash->sub_0809E8F0(1, false);
        break;
    case 0:
    case 1:
    case 4:
        break;
    }
}

// AKeyPress / LKeyPress
inline void sub_0809D728(Base* base, Event* keypress) {
    Bash* bash = static_cast<Bash*>(base);
    switch (bash->_58) {
    case 1:
        bash->sub_0809E8F0(4, false);
        break;
    case 2:
        if ((u8)bash->sub_0809ED04(bash->getTarget(0)) == true) {
            bash->sub_0809E8F0(3, false);
        } else {
            bash->sub_0809E8F0(4, false);
        }
        break;
    case 3:
        bash->sub_0809E8F0(4, false);
        break;
    case 0:
    case 4:
        break;
    }
}

// AppClock
inline void sub_0809D6B8(Base* base, Event* appclock) {
    if (sub_08074614() != NULL) {
        static_cast<Bash*>(base)->mSound.setTempo(sub_08074614()->getTempo());
    }
    if (sub_08074614() == NULL || sub_08074614()->isPlaying() != true) {
        static_cast<Bash*>(base)->sub_0809E8F0(4, false);
    }
}

ClockData playerSkillThing = {0xFFFF0000, sub_0809D838};
ClockData playerSkillThing2 = {0xFFFF0000, sub_0809D7D4};
ClockData playerSkillThing3 = {0xFFFF0000, sub_0809D728};
ClockData playerSkillThing4 = {0xFFFF0000, sub_0809D6B8};

FACTORY(WallStaple, (u16 id, Unit* user), (id, user));
FACTORY(HypnoPendulum, (u16 id, Unit* user), (id, user));
FACTORY(SmokeBomb, (u16 id, Unit* user), (id, user));
FACTORY(ScaryMask, (u16 id, Unit* user), (id, user));
FACTORY(TickleStick, (u16 id, Unit* user), (id, user));
FACTORY(Apologize, (u16 id, Unit* user), (id, user));
FACTORY(MakeLaugh, (u16 id, Unit* user), (id, user));
FACTORY(Dance, (u16 id, Unit* user), (id, user));
FACTORY(Run, (u16 id, Unit* user), (id, user));
FACTORY(CantAttackMaskedMan, (u16 id, Unit* user), (id, user));
FACTORY(QuickFlip, (u16 id, Unit* user), (id, user));
FACTORY(SirenBeetle, (u16 id, Unit* user), (id, user));
FACTORY(Sniff, (u16 id, Unit* user), (id, user));

inline DefaultPlayerSkill::DefaultPlayerSkill(u16 id, Unit* user) : PlayerSkill(id, user) {}
inline DefaultPlayerSkill::~DefaultPlayerSkill() {}
ASM_FUNC("asm/non_matching/playerskillImpl/hitChance__C18DefaultPlayerSkill.inc", inline s32 DefaultPlayerSkill::hitChance() const);

inline DusterSkill::DusterSkill(u16 id, Unit* user) : DefaultPlayerSkill(id, user) {}
ASM_FUNC("asm/non_matching/playerskillImpl/sub_0809FA6C.inc", inline bool DusterSkill::fire());
ASM_FUNC("asm/non_matching/playerskillImpl/sub_0809FA58.inc", inline Action* DusterSkill::action_1c0());
ASM_FUNC("asm/non_matching/playerskillImpl/sub_0809F9F0.inc", inline void DusterSkill::sub_0809F9F0());
ASM_FUNC("asm/non_matching/playerskillImpl/sub_0809F990.inc", inline Msg DusterSkill::action_1d8() const);
ASM_FUNC("asm/non_matching/playerskillImpl/sub_0809F970.inc", inline u32 DusterSkill::action_1e0());

// Not sure why these get emitted separately from the rest of the Sniff methods
ASM_FUNC("asm/non_matching/playerskillImpl/fire__5Sniff.inc", inline bool Sniff::fire());
ASM_FUNC("asm/non_matching/playerskillImpl/action_1c0__5Sniff.inc", inline Action* Sniff::action_1c0());

inline SalsaSkill::SalsaSkill(u16 id, Unit* user) : DefaultPlayerSkill(id, user) {}
ASM_FUNC("asm/non_matching/playerskillImpl/sub_0809F724.inc", inline bool SalsaSkill::fire());
ASM_FUNC("asm/non_matching/playerskillImpl/sub_0809F710.inc", inline Action* SalsaSkill::action_1c0());

inline Bash::Bash(u16 id, Unit* user) : DefaultPlayerSkill(id, user) {
    _4C = 100;
    _50 = 0;
    _54 = 0;
    _58 = 0;
    _BashTargetMonster = NULL;
}
inline Bash::~Bash() {}
ASM_FUNC("asm/non_matching/playerskillImpl/isResisted__4BashP4Unit.inc", inline bool Bash::isResisted(Unit* target));
ASM_FUNC("asm/non_matching/playerskillImpl/calcDidHit__4BashP4Unit.inc", inline u8 Bash::calcDidHit(Unit* target));
ASM_FUNC("asm/non_matching/playerskillImpl/hitChance__C4BashP4Unit.inc", inline s32 Bash::hitChance() const);

inline void Bash::onAttack(Unit* TargetedUnit) {
    Monster* targetMonster = dynaCastMonster(TargetedUnit);
    UnitObject_s16r2 sp68 = TargetedUnit->object_50();
    this->_BashTargetMonster = new (UnnamedSndMon);
    this->_BashTargetMonster->sub_080652DC(({
        /* Turning this into an inline function also matches but returning a pointer to sp74 
           which was constructed in an inlined function would be undefined behavior so I
           choose to use a GCC extension */
        UnitObject_s16r2 sp6c = TargetedUnit->object_38();
        UnitObject_s16r2 sp70(0, sp68.val2 / 2);
        UnitObject_s16r2 sp74((s32)sp6c.val1, sp6c.val2 - sp70.val2);
        &sp74;
    }));
    this->_BashTargetMonster->sub_080652E4(TargetedUnit->object_48());
    this->_BashTargetMonster->sub_080652E8(sp68.val1);

    if ((u8)this->sub_0809ED04(TargetedUnit) == true) {
        bool sp88 = this->sub_0809EAF0(TargetedUnit);
        if (sp88 == true) {
            KeyFocuser key;  // sp4

            if (this->_58 != 4) {
                this->listen(sub_08074614(), RhythmIn(), gUnknown_080F5FE4);
                this->listen(sub_08074614(), RhythmOut(), gUnknown_080F5FEC);
                this->listen((void*)&key, AKeyPress(), gUnknown_080F5FF4);
                this->listen((void*)&key, LKeyPress(), gUnknown_080F5FF4);
                this->listen(ClockManager::get(), AppClock(), gUnknown_080F5FFC);
                // 0x246
            }  // its not doing the while check if the first if fails
            this->_58 = sp88;
            do {
                setsleep(1);
            } while (this->_58 != 4);

            this->base_4c(sub_08074614(), RhythmIn(), gUnknown_080F5FE4);
            this->base_4c(sub_08074614(), RhythmOut(), gUnknown_080F5FEC);
            this->base_4c((void*)&key, AKeyPress(), gUnknown_080F5FF4);
            this->base_4c((void*)&key, LKeyPress(), gUnknown_080F5FF4);
            this->base_4c(ClockManager::get(), AppClock(), gUnknown_080F5FFC);

        }  // 37a
    }
    if (this->sub_0809EBA8() == true) {
        new AutoCombo(this->_50, ComboRhythm(0x78, 0x28));
        new AutoComboResult(this->_54, ComboRhythm(0x78, 0x34));
    }  // 3ca
    if (this->sub_0809EB94() == true) {
        playSound(0x0000064c);
        this->_BashTargetMonster->sub_08065348();
    }  // 402
    if (this->_BashTargetMonster != 0) {
        delete this->_BashTargetMonster;
    }  // 41a
    if (this->sub_0809EAA4(targetMonster) == true) {
        this->sub_0809E954(targetMonster);
        targetMonster->setDeathAnim(0);
    } else if (0 < TargetedUnit->hpReal()) {
        if (TargetedUnit->hasStatus(3) == 1) {
            if (0x27 >= randS32(0x0, 0x63)) {
                statusWearOff(TargetedUnit, Status::Sleep, 1);
            }
        }  // 29c
    }  // 4ec
    sub_08073270();
    this->sub_0809E910();
}

ASM_FUNC("asm/non_matching/playerskillImpl/sub_0809ED04__4Bash.inc", inline u16 Bash::sub_0809ED04(Unit*) const);
ASM_FUNC("asm/non_matching/playerskillImpl/sub_0809EC44__4Bash.inc", inline u16 Bash::sub_0809EC44() const);
ASM_FUNC("asm/non_matching/playerskillImpl/sub_0809EC04__4Bash.inc", inline u16 Bash::sub_0809EC04() const);
ASM_FUNC("asm/non_matching/playerskillImpl/sub_0809EBBC__4Bash.inc", inline void Bash::sub_0809EBBC());
ASM_FUNC("asm/non_matching/playerskillImpl/sub_0809EBA8__4Bash.inc", inline bool Bash::sub_0809EBA8());
ASM_FUNC("asm/non_matching/playerskillImpl/sub_0809EB94__4Bash.inc", inline bool Bash::sub_0809EB94());
ASM_FUNC("asm/non_matching/playerskillImpl/sub_0809EAF0__4Bash.inc", inline bool Bash::sub_0809EAF0(Unit*));
ASM_FUNC("asm/non_matching/playerskillImpl/sub_0809EAA4__4Bash.inc", inline bool Bash::sub_0809EAA4(Monster*));
ASM_FUNC("asm/non_matching/playerskillImpl/sub_0809E954__4Bash.inc", inline void Bash::sub_0809E954(Monster*));
ASM_FUNC("asm/non_matching/playerskillImpl/sub_0809E910__4Bash.inc", inline void Bash::sub_0809E910());

inline bool Bash::sub_0809E8F0(s32 state, bool force){
    if (_58 != state || force == 1){
        _58 = state;
        return 1;
    }
    return 0;
}

inline WallStaple::WallStaple(u16 id, Unit* user) : DusterSkill(id, user) {}
inline WallStaple::~WallStaple() {}
ASM_FUNC("asm/non_matching/playerskillImpl/tellResisted__10WallStapleP4Unit.inc", inline void WallStaple::tellResisted(Unit* target));

inline HypnoPendulum::HypnoPendulum(u16 id, Unit* user) : DusterSkill(id, user) {}
inline HypnoPendulum::~HypnoPendulum() {}

inline SmokeBomb::SmokeBomb(u16 id, Unit* user) : DusterSkill(id, user) {}
inline SmokeBomb::~SmokeBomb() {}

inline ScaryMask::ScaryMask(u16 id, Unit* user) : DusterSkill(id, user) {}
inline ScaryMask::~ScaryMask() {}

inline TickleStick::TickleStick(u16 id, Unit* user) : DusterSkill(id, user) {}
inline TickleStick::~TickleStick() {}

inline Apologize::Apologize(u16 id, Unit* user) : SalsaSkill(id, user) {}
inline Apologize::~Apologize() {}
ASM_FUNC("asm/non_matching/playerskillImpl/tellUseMessage__9Apologize.inc", inline void Apologize::tellUseMessage());
ASM_FUNC("asm/non_matching/playerskillImpl/isResisted__9ApologizeP4Unit.inc", inline bool Apologize::isResisted(Unit* target));
ASM_FUNC("asm/non_matching/playerskillImpl/tellResisted__9ApologizeP4Unit.inc", inline void Apologize::tellResisted(Unit* target));
ASM_FUNC("asm/non_matching/playerskillImpl/calcDidHit__9ApologizeP4Unit.inc", inline u8 Apologize::calcDidHit(Unit* target));
ASM_FUNC("asm/non_matching/playerskillImpl/tellMissed__9ApologizeP4Unit.inc", inline void Apologize::tellMissed(Unit* target));

inline MakeLaugh::MakeLaugh(u16 id, Unit* user) : SalsaSkill(id, user) {}
inline MakeLaugh::~MakeLaugh() {}
ASM_FUNC("asm/non_matching/playerskillImpl/tellUseMessage__9MakeLaugh.inc", inline void MakeLaugh::tellUseMessage());
ASM_FUNC("asm/non_matching/playerskillImpl/isResisted__9MakeLaughP4Unit.inc", inline bool MakeLaugh::isResisted(Unit* target));
ASM_FUNC("asm/non_matching/playerskillImpl/tellResisted__9MakeLaughP4Unit.inc", inline void MakeLaugh::tellResisted(Unit* target));
ASM_FUNC("asm/non_matching/playerskillImpl/calcDidHit__9MakeLaughP4Unit.inc", inline u8 MakeLaugh::calcDidHit(Unit* target));
ASM_FUNC("asm/non_matching/playerskillImpl/tellMissed__9MakeLaughP4Unit.inc", inline void MakeLaugh::tellMissed(Unit* target));

inline Dance::Dance(u16 id, Unit* user) : SalsaSkill(id, user) {}
inline Dance::~Dance() {}
ASM_FUNC("asm/non_matching/playerskillImpl/onSuccess__5DanceP4Unit.inc", inline void Dance::onInflictStatus(Unit* target)); // filename incorrect

inline Run::Run(u16 id, Unit* user) : DefaultPlayerSkill(id, user) {
    if (gSave._218 != gUnknown_02002214) {
        gUnknown_02002214 = gSave._218;
        gUnknown_02002210 = 0;
    }
}
inline Run::~Run() {}
ASM_FUNC("asm/non_matching/playerskillImpl/tellUseMessage__3Run.inc", inline void Run::tellUseMessage());
ASM_FUNC("asm/non_matching/playerskillImpl/calcDidHit__3RunP4Unit.inc", inline u8 Run::calcDidHit(Unit* target));
ASM_FUNC("asm/non_matching/playerskillImpl/onSuccess__3RunP4Unit.inc", inline void Run::onSuccess(Unit* target));
ASM_FUNC("asm/non_matching/playerskillImpl/tellMissed__3RunP4Unit.inc", inline void Run::tellMissed(Unit* target));

inline CantAttackMaskedMan::CantAttackMaskedMan(u16 id, Unit* user) : DefaultPlayerSkill(id, user) {}
inline CantAttackMaskedMan::~CantAttackMaskedMan() {}
ASM_FUNC("asm/non_matching/playerskillImpl/tellUseMessage__19CantAttackMaskedMan.inc", inline void CantAttackMaskedMan::tellUseMessage());

inline QuickFlip::QuickFlip(u16 id, Unit* user) : DusterSkill(id, user) {}
inline QuickFlip::~QuickFlip() {}
ASM_FUNC("asm/non_matching/playerskillImpl/tellUseMessage__9QuickFlip.inc", inline void QuickFlip::tellUseMessage());

inline SirenBeetle::SirenBeetle(u16 id, Unit* user) : DusterSkill(id, user) {}
inline SirenBeetle::~SirenBeetle() {}
ASM_FUNC("asm/non_matching/playerskillImpl/playAnim__11SirenBeetle.inc", inline void SirenBeetle::playAnim());
ASM_FUNC("asm/non_matching/playerskillImpl/isResisted__11SirenBeetleP4Unit.inc", inline bool SirenBeetle::isResisted(Unit* target));
ASM_FUNC("asm/non_matching/playerskillImpl/tellResisted__11SirenBeetleP4Unit.inc", inline void SirenBeetle::tellResisted(Unit* target));
ASM_FUNC("asm/non_matching/playerskillImpl/calcDidHit__11SirenBeetleP4Unit.inc", inline u8 SirenBeetle::calcDidHit(Unit* target));
ASM_FUNC("asm/non_matching/playerskillImpl/onSuccess__11SirenBeetleP4Unit.inc", inline void SirenBeetle::onSuccess(Unit* target));
ASM_FUNC("asm/non_matching/playerskillImpl/tellMissed__11SirenBeetleP4Unit.inc", inline void SirenBeetle::tellMissed(Unit* target));

inline Sniff::Sniff(u16 id, Unit* user) : DefaultPlayerSkill(id, user) {}
inline Sniff::~Sniff() {}
ASM_FUNC("asm/non_matching/playerskillImpl/tellUseMessage__5Sniff.inc", inline void Sniff::tellUseMessage());
ASM_FUNC("asm/non_matching/playerskillImpl/isResisted__5SniffP4Unit.inc", inline bool Sniff::isResisted(Unit* target));
ASM_FUNC("asm/non_matching/playerskillImpl/tellResisted__5SniffP4Unit.inc", inline void Sniff::tellResisted(Unit* target));
ASM_FUNC("asm/non_matching/playerskillImpl/calcDidHit__5SniffP4Unit.inc", inline u8 Sniff::calcDidHit(Unit* target));
ASM_FUNC("asm/non_matching/playerskillImpl/onSuccess__5SniffP4Unit.inc", inline void Sniff::onSuccess(Unit* target));
ASM_FUNC("asm/non_matching/playerskillImpl/tellMissed__5SniffP4Unit.inc", inline void Sniff::tellMissed(Unit* target));

#endif  // BATTLE_PLAYER_SKILL_IMPL_H
