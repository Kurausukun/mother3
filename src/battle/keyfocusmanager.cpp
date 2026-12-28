#include "battle/keyFocusManager.h"
#include "battle/clock.h"
#include "battle/keypad.h"
#include "global.h"
#include "singleton.h"

KeyFocuser::KeyFocuser() {
    KeyFocusManagerManager::makeInstance()->sub_08072424(this);
}

KeyFocuser::~KeyFocuser() {
    KeyFocusManagerManager::get()->sub_0807248C();
    KeyFocusManagerManager::destroy();
}

MANAGER_IMPL(KeyFocusManager);

KeyFocusManager::KeyFocusManager() {
    KeyPad* keypad = KeyPadManager::get();
    keypad->set_20(0x1E);
    keypad->set_22(6);

    listen(keypad, UpKeyPress(), (Callback)&KeyFocusManager::cbKeyPress);
    listen(keypad, UpKeyLongPress(), (Callback)&KeyFocusManager::cbKeyPress);
    listen(keypad, DownKeyPress(), (Callback)&KeyFocusManager::cbKeyPress);
    listen(keypad, DownKeyLongPress(), (Callback)&KeyFocusManager::cbKeyPress);
    listen(keypad, LeftKeyPress(), (Callback)&KeyFocusManager::cbKeyPress);
    listen(keypad, LeftKeyLongPress(), (Callback)&KeyFocusManager::cbKeyPress);
    listen(keypad, RightKeyPress(), (Callback)&KeyFocusManager::cbKeyPress);
    listen(keypad, RightKeyLongPress(), (Callback)&KeyFocusManager::cbKeyPress);
    listen(keypad, AKeyPress(), (Callback)&KeyFocusManager::cbKeyPress);
    listen(keypad, AKeyLongPress(), (Callback)&KeyFocusManager::cbKeyPress);
    listen(keypad, BKeyPress(), (Callback)&KeyFocusManager::cbKeyPress);
    listen(keypad, BKeyLongPress(), (Callback)&KeyFocusManager::cbKeyPress);
    listen(keypad, LKeyPress(), (Callback)&KeyFocusManager::cbKeyPress);
    listen(keypad, LKeyLongPress(), (Callback)&KeyFocusManager::cbKeyPress);
    listen(keypad, RKeyPress(), (Callback)&KeyFocusManager::cbKeyPress);
    listen(keypad, RKeyLongPress(), (Callback)&KeyFocusManager::cbKeyPress);
    listen(keypad, StartKeyPress(), (Callback)&KeyFocusManager::cbKeyPress);
    listen(keypad, StartKeyLongPress(), (Callback)&KeyFocusManager::cbKeyPress);
    listen(keypad, SelectKeyPress(), (Callback)&KeyFocusManager::cbKeyPress);
    listen(keypad, SelectKeyLongPress(), (Callback)&KeyFocusManager::cbKeyPress);
}

KeyFocusManager::~KeyFocusManager() {}

extern "C" ASM_FUNC("asm/non_matching/keyfocusmanager/sub_08072424.inc", void sub_08072424());
extern "C" ASM_FUNC("asm/non_matching/keyfocusmanager/sub_0807248C.inc", void sub_0807248C());

KeyFocuser* KeyFocusManager::getLastFocuser() {
    if (mFocusers.size() > 0)
        return mFocusers[mFocusers.size() - 1];
    else
        return NULL;
}

void KeyFocusManager::cbKeyPress(Event& event) {
    KeyFocuser* focuser = getLastFocuser();
    if (focuser != NULL) {
        focuser->emit(event);
    }
}
