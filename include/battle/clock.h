#ifndef BATTLE_CLOCK_H
#define BATTLE_CLOCK_H

#include "base.h"
#include "global.h"
#include "singleton.h"

class PreSysClock : public Event {
public:
    PreSysClock();
    PreSysClock(u32 time);
    SECTION_LINKONCE(_._11PreSysClock) virtual ~PreSysClock() {}

    virtual void* getRTTI();

    u32 getTime();

private:
    u32 mTime;
};
RTTI_DECL_INLINE(PreSysClock);

class SysClock : public Event {
public:
    inline SysClock();
    inline SysClock(u32 time);
    SECTION_LINKONCE(_._10SysClock) virtual ~SysClock() {}

    virtual void* getRTTI();

    u32 getTime();

private:
    u32 mTime;
};
RTTI_DECL_INLINE(SysClock);

class PreAppClock : public Event {
public:
    inline PreAppClock();
    inline PreAppClock(u32 time);
    SECTION_LINKONCE(_._11PreAppClock) virtual ~PreAppClock() {}

    virtual void* getRTTI();

    u32 getTime();

private:
    u32 mTime;
};
RTTI_DECL_INLINE(PreAppClock);

class AppClock : public Event {
public:
    inline AppClock();
    inline AppClock(u32 time);
    SECTION_LINKONCE(_._8AppClock) virtual ~AppClock() {}

    virtual void* getRTTI();

    u32 getTime();

private:
    u32 mTime;
};
RTTI_DECL_INLINE(AppClock);

class PostAppClock : public Event {
public:
    inline PostAppClock();
    inline PostAppClock(u32 time);
    SECTION_LINKONCE(_._12PostAppClock) virtual ~PostAppClock() {}

    virtual void* getRTTI();

    u32 getTime();

private:
    u32 mTime;
};
RTTI_DECL_INLINE(PostAppClock);

class PostSysClock : public Event {
public:
    inline PostSysClock();
    inline PostSysClock(u32 time);
    SECTION_LINKONCE(_._12PostSysClock) virtual ~PostSysClock() {}

    virtual void* getRTTI();

    u32 getTime();

private:
    u32 mTime;
};
RTTI_DECL_INLINE(PostSysClock);

class Clock : public Base {
public:
    Clock();
    virtual ~Clock();

    virtual void* getRTTI();

    void sleep(s32 duration);
    s32 getTime();

    s32 mTime;
};
MANAGER_DECL_INLINE(Clock);

inline PreSysClock::PreSysClock() {}
inline PreSysClock::PreSysClock(u32 time) : mTime(time) {}
inline u32 PreSysClock::getTime() { return mTime; }

inline SysClock::SysClock() {}
inline SysClock::SysClock(u32 time) : mTime(time) {}
inline u32 SysClock::getTime() { return mTime; }

inline PreAppClock::PreAppClock() {}
inline PreAppClock::PreAppClock(u32 time) : mTime(time) {}
inline u32 PreAppClock::getTime() { return mTime; }

inline AppClock::AppClock() {}
inline AppClock::AppClock(u32 time) : mTime(time) {}
inline u32 AppClock::getTime() { return mTime; }

inline PostAppClock::PostAppClock() {}
inline PostAppClock::PostAppClock(u32 time) : mTime(time) {}
inline u32 PostAppClock::getTime() { return mTime; }

inline PostSysClock::PostSysClock() {}
inline PostSysClock::PostSysClock(u32 time) : mTime(time) {}
inline u32 PostSysClock::getTime() { return mTime; }

#endif  // BATTLE_CLOCK_H
