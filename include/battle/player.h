#ifndef BATTLE_PLAYER_H
#define BATTLE_PLAYER_H

#include "battle/unit.h"

class Player : public Unit {
public:
    Player();
    Player(u16, u16);
    virtual ~Player();

    u16 unit_178() override;
    u16 id() const override;
    Msg name() const override;
    u16 attackSfx() override;
    u16 critSfx() override;
    u16 missSfx() override;

    void object_8(s32 r0) override;
    void object_10() override;
    void object_18() override;
    void object_20() override;
    void object_28() override;
    u32 object_30() override;
    UnitObject_s16r2 object_38() override;
    void object_40() override;
    u32 object_48() override;
    UnitObject_s16r2 object_50() override;
    u32 object_58() override;
    void object_60() override;
    void object_68() override;

    virtual void player_2c0();
    virtual void player_2c8();
    virtual void player_2d0();
    virtual void player_2d8();
    virtual void player_2e0();
    virtual void player_2e8();
    virtual void player_2f0();
    virtual void player_2f8();
    virtual void player_300();
    virtual void player_308();
    virtual bool player_310();
    virtual s32 player_318();
    virtual void player_320();
    virtual void player_328();
    virtual Msg player_330();
    virtual void player_338();
    virtual void player_340();
    virtual void player_348();
    virtual void player_350(s32);
    virtual void player_358();
    virtual void player_360();
    virtual void player_368();
    virtual void player_370();
    virtual void player_378();
    virtual void player_380();
    virtual void player_388();
    virtual void player_390();
    virtual s32 player_398();
    virtual void player_3a0();
    virtual void player_3a8();
    virtual void player_3b0();
    virtual void player_3b8(s32);
    virtual void playermIQ0();
    virtual void playermIQ8();
    virtual void player_3d0();
    virtual void addSkill(u16);
    virtual void player_3e0();
    virtual s32 player_3e8();
    virtual void player_3f0();
    virtual void player_3f8();
    virtual void player_400();
    virtual void player_408(u32);
    virtual u8 player_410(u32);
    virtual s32 player_414();
    virtual void player_420();
    virtual void player_428();
    virtual void player_430();
    virtual void player_438();
    virtual void player_440();
    virtual void player_448();
    virtual void player_450();

    s32 tellStatUpgrade(Msg& levelUpMsg, s32 msgCounter, s32 statValue, u16 msgID);

    enum {
        None = 0x0,
        Flint = 0x1,
        Lucas = 0x2,
        Duster = 0x3,
        Kumatora = 0x4,
        Boney = 0x5,
        Salsa = 0x6,
        Claus = 0xD,
        NUM_PLAYERS = 0x7,
    };

private:
    u8 _f8[0x21c - 0xf8];  // TODO: unknown Player fields
};

extern "C" void* getPlayerRTTI();

#endif  // BATTLE_PLAYER_H