#ifndef BATTLE_GUEST_FACTORY_H
#define BATTLE_GUEST_FACTORY_H

#include "battle.h"
#include "factory.h"
#include "guest.h"

extern const ClockData callback_unitturnbegin_DefaultGuest;
extern const ClockData callback_unitturnend_DefaultGuest;

class DefaultGuest : public Guest {
public:
    DefaultGuest(u16 id);
    virtual ~DefaultGuest() {}

    ASM_FUNC("asm/non_matching/guestImpl/_e8__12DefaultGuest.inc", virtual void _e8(Unit* unit));
    ASM_FUNC("asm/non_matching/guestImpl/_f0__12DefaultGuest.inc", virtual void _f0(Unit* unit));
    ASM_FUNC("asm/non_matching/guestImpl/onAction__12DefaultGuestP6Action.inc", bool onAction(Action* a) override);
    ASM_FUNC("asm/non_matching/guestImpl/_f8__12DefaultGuest.inc", virtual void _f8());
    ASM_FUNC("asm/non_matching/guestImpl/_100__12DefaultGuest.inc", virtual void _100());
    
private:
    s32 _104;
};

class Thomas : public DefaultGuest {
public:
    Thomas(u16 id);
    virtual ~Thomas() {}

    ASM_FUNC("asm/non_matching/guestImpl/guest_2c0__6Thomas.inc", Action* guest_2c0() override);
};

class Fuel : public DefaultGuest {
public:
    Fuel(u16 id);
    virtual ~Fuel() {}

    ASM_FUNC("asm/non_matching/guestImpl/guest_2c0__4Fuel.inc", Action* guest_2c0() override);
};

class Alec : public DefaultGuest {
public:
    Alec(u16 id);
    virtual ~Alec() {}

    ASM_FUNC("asm/non_matching/guestImpl/guest_2c0__4Alec.inc", Action* guest_2c0() override);
    ASM_FUNC("asm/non_matching/guestImpl/_108__4Alec.inc", virtual void _108());
    ASM_FUNC("asm/non_matching/guestImpl/_110__4Alec.inc", virtual void _110());
    ASM_FUNC("asm/non_matching/guestImpl/sub_080A0758.inc", bool onAction(Action* a) override);

private:
    s32 __108;
    s32 __10c;
};

class Wess : public DefaultGuest {
public:
    Wess(u16 id);
    virtual ~Wess() {}

    ASM_FUNC("asm/non_matching/guestImpl/guest_2c0__4Wess.inc", Action* guest_2c0() override);
    ASM_FUNC("asm/non_matching/guestImpl/_108__4Wess.inc", virtual void _108());
    ASM_FUNC("asm/non_matching/guestImpl/onAction__4WessP6Action.inc", bool onAction(Action* a) override);

private:
    s32 __108;
};

class Fassad : public DefaultGuest {
public:
    Fassad(u16 id);
    virtual ~Fassad() {}

    ASM_FUNC("asm/non_matching/guestImpl/_e8__6Fassad.inc", void _e8(Unit* unit) override);
    ASM_FUNC("asm/non_matching/guestImpl/guest_2c0__6Fassad.inc", Action* guest_2c0() override);
    ASM_FUNC("asm/non_matching/guestImpl/_108__6Fassad.inc", virtual void _108());
    ASM_FUNC("asm/non_matching/guestImpl/_110__6Fassad.inc", virtual void _110());
    ASM_FUNC("asm/non_matching/guestImpl/_118__6Fassad.inc", virtual void _118());

private:
    s32 __108;
    s32 __10c;
};

class Ionia : public DefaultGuest {
public:
    Ionia(u16 id);
    virtual ~Ionia() {}

    ASM_FUNC("asm/non_matching/guestImpl/guest_2c0__5Ionia.inc", Action* guest_2c0() override);
};

class GuestFactory {
public:
    static void init();
    static void put(u16 id, void* (*spawn)(u16 id));
    static void* create(u16 id);
};

FACTORY(DefaultGuest, (u16 id), (id));

// hack: should really be DefaultGuest::callback(UnitTurnBegin/End&) but callback format requires we do it like this for now
inline void sub_0809FD08(Base* base, Event* event) {
    static_cast<DefaultGuest*>(base)->_e8(reinterpret_cast<UnitTurnBegin*>(event)->unit());
}

inline void sub_0809FCE8(Base* base, Event* event) {
    static_cast<DefaultGuest*>(base)->_f0(reinterpret_cast<UnitTurnEnd*>(event)->unit());
}

ClockData thing = {0xFFFF0000, sub_0809FD08}; // hack: reference the callback funcs so they get emitted in the first place
ClockData thing2 = {0xFFFF0000, sub_0809FCE8};

FACTORY(Thomas, (u16 id), (id));
FACTORY(Fuel, (u16 id), (id));
FACTORY(Alec, (u16 id), (id));
FACTORY(Wess, (u16 id), (id));
FACTORY(Fassad, (u16 id), (id));
FACTORY(Ionia, (u16 id), (id));

inline DefaultGuest::DefaultGuest(u16 id) : Guest(id), _104(0) {
    listen(BattleManager::get(), UnitTurnBegin(), callback_unitturnbegin_DefaultGuest);
    listen(BattleManager::get(), UnitTurnEnd(), callback_unitturnend_DefaultGuest);
}
inline Thomas::Thomas(u16 id) : DefaultGuest(id) {}
inline Fuel::Fuel(u16 id) : DefaultGuest(id) {}
inline Alec::Alec(u16 id) : DefaultGuest(id), __108(0), __10c(0) {}
inline Wess::Wess(u16 id) : DefaultGuest(id), __108(0) {}
inline Fassad::Fassad(u16 id) : DefaultGuest(id) {
    __10c = randS32(2, 3);
    __108 = 0;
}
inline Ionia::Ionia(u16 id) : DefaultGuest(id) {}

#endif  // BATTLE_GUEST_FACTORY_H
