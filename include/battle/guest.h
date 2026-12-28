#ifndef BATTLE_GUEST_H
#define BATTLE_GUEST_H

#include "battle.h"
#include "battle/guestSkill.h"
#include "battle/unit.h"
#include "singleton.h"
#include "structs.h"

struct CharStats;

struct PartyMemberID {
    enum {
        Empty,
        Flint,
        Lucas,
        Duster,
        Kumatora,
        Boney,
        Salsa,
        Wess,
        Thomas,
        Ionia,
        Fuel,
        Alec,
        Fassad,
        Claus,
        Empty1,
        Empty2
    };
};

class Guest : public Unit {
public:
    Guest();
    Guest(u16 id);
    virtual ~Guest() override;

    void setupStats();

    void* getRTTI() override;
    u8 onTurn() override;
    u16 unit_178() override;
    u16 id() const override;
    Msg name() const override;
    s32 level() const override;
    u16 attackSfx() override;
    u16 critSfx() override;
    u16 missSfx() override;

    virtual Action* guest_2c0();
    virtual bool guest_2e8(Action* action);
    virtual void onRoundBegin();
    virtual void onRoundEnd();

    void cbRoundBegin(RoundBegin& event);
    void cbRoundEnd(RoundEnd& event);
    

    void object_8(s32 r0) override;
    void object_10() override;
    void object_18() override;
    void object_20() override;
    void object_28() override;
    u32 object_30() override;
    virtual UnitObject_s16r2 imposter_object_38();
    UnitObject_s16r2 object_38() override;
    void object_40() override;
    u32 object_48() override;
    UnitObject_s16r2 object_50() override;
    u32 object_58() override;
    void object_60() override;
    void object_68() override;

    u16 mID;
    u16 _fa;
    CharStats* mStats;
    const LevelStats* mLevelInfo;
};

extern "C" {
CharStats* get_char_stats(u32 idx);
void sub_0802A7F8(CharStats*, u32);
void sub_0802A8D4(CharStats*);
u16 heldItemQty(CharStats*, u32);
void sub_0802A74C(CharStats*, s16*);
void sub_0802A670(CharStats*, s16*);
}

RTTI_DECL_INLINE(Guest);

inline Guest::Guest() {}
inline void Guest::object_8(s32 r0) {}
inline void Guest::object_10() {}
inline void Guest::object_18() {}
inline void Guest::object_20() {}
inline void Guest::object_28() {}
inline u32 Guest::object_30() { return 0; }
inline UnitObject_s16r2 Guest::imposter_object_38() { return UnitObject_s16r2(); }
inline UnitObject_s16r2 Guest::object_38() { return UnitObject_s16r2(); }
inline void Guest::object_40() {
    num_active_listeners = 0;
    lifetime = 0;
}
inline u32 Guest::object_48() { return 0; }
inline UnitObject_s16r2 Guest::object_50() { return UnitObject_s16r2(); }
inline u32 Guest::object_58() { return 0; }
inline void Guest::object_60() {}
inline void Guest::object_68() {}

#endif  // BATTLE_GUEST_H
