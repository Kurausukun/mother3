#ifndef BATTLE_PLAYER_IMPL_H
#define BATTLE_PLAYER_IMPL_H

#include "battle.h"
#include "battle/player.h"
#include "battle/playerskill.h"
#include "factory.h"

extern const ClockData callback_unitturnbegin_DefaultPlayer;
extern const ClockData callback_unitturnend_DefaultPlayer;

extern "C" bool8 ch_has_psi(CharStats* ch);
extern "C" bool8 isPsiLearned(CharStats* ch, u16 psiNo);
extern "C" s32 sub_0805C21C(CharStats*);

class PlayerFactory {
public:
    static void init();
    static void put(u16 id, void* (*spawn)(u16 idx, u16 id));
    static void* create(u16 idx, u16 id);
};

class DefaultPlayer : public Player {
public:
    DefaultPlayer(u16 idx, u16 id);
    virtual ~DefaultPlayer() {}

    virtual void nullsub_52(Unit* unit) {}
    ASM_FUNC("asm/non_matching/playerImpl/sub_0809D4B8.inc", bool onAction(Action* a) override);
    ASM_FUNC("asm/non_matching/playerImpl/sub_0809D298.inc", virtual void sub_0809D298());
    virtual void nullsub_53(Unit* unit) {}
    ASM_FUNC("asm/non_matching/playerImpl/sub_0809D264.inc", void player_3d0() override);
    ASM_FUNC("asm/non_matching/playerImpl/sub_0809D1A0.inc", virtual void sub_0809D1A0());
    ASM_FUNC("asm/non_matching/playerImpl/sub_0809D140.inc", u16 attackSfx() override);
    ASM_FUNC("asm/non_matching/playerImpl/sub_0809D0DC.inc", u16 critSfx() override);
    ASM_FUNC("asm/non_matching/playerImpl/sub_0809D078.inc", u16 missSfx() override);
};

class Flint : public DefaultPlayer {
public:
    Flint(u16 idx, u16 id);
    virtual ~Flint();

    virtual void initSkills();
};

class Lucas : public DefaultPlayer {
public:
    Lucas(u16 idx, u16 id);

    virtual void initSkills();
    virtual ~Lucas();
    virtual void sub_0809CE68();
    void player_450() override;

private:
    s32 _21c;
};

class Kumatora : public DefaultPlayer {
public:
    Kumatora(u16 idx, u16 id);

    void initSkills();
    virtual ~Kumatora();
    virtual void sub_0809CBD0();
    void player_450() override;

private:
    s32 _21c;
};

class Duster : public DefaultPlayer {
public:
    Duster(u16 idx, u16 id);
    virtual ~Duster();

    virtual void initSkills();
    void player_300() override;
};

class Boney : public DefaultPlayer {
public:
    Boney(u16 idx, u16 id);
    virtual ~Boney();

    virtual void initSkills();
};

class Salsa : public DefaultPlayer {
public:
    Salsa(u16 idx, u16 id);
    virtual ~Salsa();

    virtual void initSkills();
    void unit_78(Action* a) override;
    void unit_90(Action* a) override;
    void unit_a0(Action* a) override;
    void player_308() override;

private:
    s32 _21c;
    u8 _220;
};

class Claus : public DefaultPlayer {
public:
    Claus(u16 idx, u16 id);
    virtual ~Claus();
};

FACTORY(DefaultPlayer, (u16 idx, u16 id), (idx, id));

// hack: should really be DefaultPlayer::callback(UnitTurnBegin/End&) but callback format requires we do it like this for now
inline void sub_0809BED4(Base* base, Event* event) {
    static_cast<DefaultPlayer*>(base)->nullsub_52(reinterpret_cast<UnitTurnBegin*>(event)->unit());
}

inline void sub_0809BEB4(Base* base, Event* event) {
    static_cast<DefaultPlayer*>(base)->nullsub_53(reinterpret_cast<UnitTurnEnd*>(event)->unit());
}

// hack: reference the callback funcs so they get emitted in the first place
ClockData playerThing = {0xFFFF0000, sub_0809BED4};
ClockData playerThing2 = {0xFFFF0000, sub_0809BEB4};

FACTORY(Flint, (u16 idx, u16 id), (idx, id));
FACTORY(Lucas, (u16 idx, u16 id), (idx, id));
FACTORY(Kumatora, (u16 idx, u16 id), (idx, id));
FACTORY(Duster, (u16 idx, u16 id), (idx, id));
FACTORY(Boney, (u16 idx, u16 id), (idx, id));
FACTORY(Salsa, (u16 idx, u16 id), (idx, id));
FACTORY(Claus, (u16 idx, u16 id), (idx, id));

inline DefaultPlayer::DefaultPlayer(u16 idx, u16 id) : Player(idx, id) {
    listen(BattleManager::get(), UnitTurnBegin(), callback_unitturnbegin_DefaultPlayer);
    listen(BattleManager::get(), UnitTurnEnd(), callback_unitturnend_DefaultPlayer);
}

inline Flint::Flint(u16 idx, u16 id) : DefaultPlayer(idx, id) {
    Flint::initSkills();
    Player::player_3b8(0);
    Player::player_3b8(7);
    if (Player::player_3e8() > 0) {
        Player::player_3b8(8);
    }
    Player::player_3b8(5);
}

inline Flint::~Flint() {}

inline void Flint::initSkills() {
    addSkill(PlayerSkillID::Flint_Swing);
    addSkill(PlayerSkillID::Flint_PowerSmash);
    addSkill(PlayerSkillID::Flint_StrengthenUp);
    addSkill(PlayerSkillID::Flint_ToughenUp);
}

inline Lucas::Lucas(u16 idx, u16 id) : DefaultPlayer(idx, id) {
    _21c = Unit::level();
    Lucas::initSkills();
    Player::player_3b8(0);
    Player::player_3b8(7);
    if (Player::player_3e8() > 0) {
        Player::player_3b8(6);
    }
    Player::player_3b8(5);
}

inline void Lucas::initSkills() {
    CharStats* ch = &gCharStats[id()];
        
    if (ch_has_psi(ch) != 1)
        return;

    for (s32 i = 0; i < sub_0805C21C(ch); i++){
        if (isPsiLearned(ch, i) == 1)
            addSkill(i);
    }
}

inline Lucas::~Lucas() {
    Lucas::sub_0809CE68();
}

ASM_FUNC("asm/non_matching/playerImpl/sub_0809CE68.inc", inline void Lucas::sub_0809CE68());
ASM_FUNC("asm/non_matching/playerImpl/sub_0809CD6C.inc", inline void Lucas::player_450());

inline Kumatora::Kumatora(u16 idx, u16 id) : DefaultPlayer(idx, id) {
    _21c = Unit::level();
    Kumatora::initSkills();
    Player::player_3b8(0);
    Player::player_3b8(7);
    if (Player::player_3e8() > 0) {
        Player::player_3b8(6);
    }
    Player::player_3b8(5);
}

inline void Kumatora::initSkills() {
    CharStats* ch = &gCharStats[id()];
        
    if (ch_has_psi(ch) != 1)
        return;

    for (s32 i = 0; i < sub_0805C21C(ch); i++){
        if (isPsiLearned(ch, i) == 1)
            addSkill(i);
    }
}

inline Kumatora::~Kumatora() {
    Kumatora::sub_0809CBD0();
}

ASM_FUNC("asm/non_matching/playerImpl/sub_0809CBD0.inc", inline void Kumatora::sub_0809CBD0());
ASM_FUNC("asm/non_matching/playerImpl/sub_0809CAD4.inc", inline void Kumatora::player_450());

inline Duster::Duster(u16 idx, u16 id) : DefaultPlayer(idx, id) {
    Duster::initSkills();
    Player::player_3b8(0);
    Player::player_3b8(7);
    if (Player::player_3e8() > 0) {
        Player::player_3b8(9);
    }
    Player::player_3b8(5);
}

inline Duster::~Duster() {}

inline void Duster::initSkills() {
    if (getPartyInfo()->party_info_f8(0xD6) == 1)
        addSkill(PlayerSkillID::Duster_WallStaple);
    if (getPartyInfo()->party_info_f8(0xD7) == 1)
        addSkill(PlayerSkillID::Duster_SirenBeetle);
    if (getPartyInfo()->party_info_f8(0xD9) == 1)
        addSkill(PlayerSkillID::Duster_HypnoPendulum);
    if (getPartyInfo()->party_info_f8(0xD8) == 1)
        addSkill(PlayerSkillID::Duster_SmokeBomb);
    if (getPartyInfo()->party_info_f8(0xDA) == 1)
        addSkill(PlayerSkillID::Duster_ScaryMask);
    if (getPartyInfo()->party_info_f8(0xDB) == 1)
        addSkill(PlayerSkillID::Duster_TickleStick);
}

ASM_FUNC("asm/non_matching/playerImpl/sub_0809C8EC.inc", inline void Duster::player_300());

inline Boney::Boney(u16 idx, u16 id) : DefaultPlayer(idx, id) {
    Boney::initSkills();
    Player::player_3b8(3);
    Player::player_3b8(7);
    if (Player::player_3e8() > 0) {
        Player::player_3b8(10);
    }
    Player::player_3b8(5);
}

inline Boney::~Boney() {}

inline void Boney::initSkills() {
    addSkill(PlayerSkillID::Boney_Sniff);
}

inline Salsa::Salsa(u16 idx, u16 id) : DefaultPlayer(idx, id) {
    _21c = Unit::unit_200();
    _220 = 0;
    Salsa::initSkills();
    Player::player_3b8(2);
    Player::player_3b8(7);
    if (Player::player_3e8() > 0) {
        Player::player_3b8(11);
    }
    Player::player_3b8(5);
}

inline Salsa::~Salsa() {}

inline void Salsa::initSkills() {
    addSkill(PlayerSkillID::Salsa_Apologize);
    addSkill(PlayerSkillID::Salsa_MakeLaugh);
    addSkill(PlayerSkillID::Salsa_Dance);
    addSkill(PlayerSkillID::Salsa_Mimic);
}

ASM_FUNC("asm/non_matching/playerImpl/sub_0809C818.inc", inline void Salsa::unit_78(Action* a));
ASM_FUNC("asm/non_matching/playerImpl/sub_0809C7EC.inc", inline void Salsa::unit_90(Action* a));
ASM_FUNC("asm/non_matching/playerImpl/sub_0809C61C.inc", inline void Salsa::unit_a0(Action* a));
ASM_FUNC("asm/non_matching/playerImpl/sub_0809C604.inc", inline void Salsa::player_308());

inline Claus::Claus(u16 idx, u16 id) : DefaultPlayer(idx, id) {
    Player::player_3b8(0);
    Player::player_3b8(7);
    Player::player_3b8(5);
}

inline Claus::~Claus() {}

#endif  // BATTLE_PLAYER_IMPL_H
