#ifndef BATTLE_KEYPAD_H
#define BATTLE_KEYPAD_H

#include "base.h"
#include "global.h"
#include "singleton.h"

struct KeyPad : Base {
    KeyPad();
    virtual ~KeyPad();

    virtual void* getRTTI();

    void set_20(u32 val);
    void set_22(u32 val);
    u32 get_20();
    u32 get_22();
    u32 getKeys();
    u32 getNewKeys();

    void update(Clock* clock);
    void emitNewKeys();

    u16 _20;
    u16 _22;
    u16 keys;  // copy of keypad state
    u16 hold_timers[16];
    u16 new_keys;
    u16 long_keys;
};
MANAGER_DECL_INLINE(KeyPad);

struct UpKeyPress : Event {
    SECTION_LINKONCE(_._10UpKeyPress) virtual ~UpKeyPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(UpKeyPress);

struct UpKeyLongPress : Event {
    SECTION_LINKONCE(_._14UpKeyLongPress) virtual ~UpKeyLongPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(UpKeyLongPress);

struct DownKeyPress : Event {
    SECTION_LINKONCE(_._12DownKeyPress) virtual ~DownKeyPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(DownKeyPress);

struct DownKeyLongPress : Event {
    SECTION_LINKONCE(_._16DownKeyLongPress) virtual ~DownKeyLongPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(DownKeyLongPress);

struct LeftKeyPress : Event {
    SECTION_LINKONCE(_._12LeftKeyPress) virtual ~LeftKeyPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(LeftKeyPress);

struct LeftKeyLongPress : Event {
    SECTION_LINKONCE(_._16LeftKeyLongPress) virtual ~LeftKeyLongPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(LeftKeyLongPress);

struct RightKeyPress : Event {
    SECTION_LINKONCE(_._13RightKeyPress) virtual ~RightKeyPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(RightKeyPress);

struct RightKeyLongPress : Event {
    SECTION_LINKONCE(_._17RightKeyLongPress) virtual ~RightKeyLongPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(RightKeyLongPress);

struct AKeyPress : Event {
    SECTION_LINKONCE(_._9AKeyPress) virtual ~AKeyPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(AKeyPress);

struct AKeyLongPress : Event {
    SECTION_LINKONCE(_._13AKeyLongPress) virtual ~AKeyLongPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(AKeyLongPress);

struct BKeyPress : Event {
    SECTION_LINKONCE(_._9BKeyPress) virtual ~BKeyPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(BKeyPress);

struct BKeyLongPress : Event {
    SECTION_LINKONCE(_._13BKeyLongPress) virtual ~BKeyLongPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(BKeyLongPress);

struct LKeyPress : Event {
    SECTION_LINKONCE(_._9LKeyPress) virtual ~LKeyPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(LKeyPress);

struct LKeyLongPress : Event {
    SECTION_LINKONCE(_._13LKeyLongPress) virtual ~LKeyLongPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(LKeyLongPress);

struct RKeyPress : Event {
    SECTION_LINKONCE(_._9RKeyPress) virtual ~RKeyPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(RKeyPress);

struct RKeyLongPress : Event {
    SECTION_LINKONCE(_._13RKeyLongPress) virtual ~RKeyLongPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(RKeyLongPress);

struct StartKeyPress : Event {
    SECTION_LINKONCE(_._13StartKeyPress) virtual ~StartKeyPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(StartKeyPress);

struct StartKeyLongPress : Event {
    SECTION_LINKONCE(_._17StartKeyLongPress) virtual ~StartKeyLongPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(StartKeyLongPress);

struct SelectKeyPress : Event {
    SECTION_LINKONCE(_._14SelectKeyPress) virtual ~SelectKeyPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(SelectKeyPress);

struct SelectKeyLongPress : Event {
    SECTION_LINKONCE(_._18SelectKeyLongPress) virtual ~SelectKeyLongPress() {}

    virtual void* getRTTI();
};
RTTI_DECL_INLINE(SelectKeyLongPress);

#endif  // BATTLE_KEYPAD_H
