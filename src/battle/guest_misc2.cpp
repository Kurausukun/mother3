#include "battle.h"
#include "battle/monster.h"
#include "battle/player.h"

extern "C" bool sub_080725E8();
extern "C" Struct160* sub_08072608();
extern "C" s32 getPartyCount();
extern "C" Player* GetPlayer(s32);

extern "C" ASM_FUNC("asm/non_matching/guest/sub_08061024.inc", void sub_08061024());
extern "C" ASM_FUNC("asm/non_matching/guest/sub_08061048.inc", void sub_08061048());
extern "C" ASM_FUNC("asm/non_matching/guest/tellPresent.inc", void tellPresent());
extern "C" ASM_FUNC("asm/non_matching/guest/druggedPresentCheck.inc", void druggedPresentCheck());

extern "C" Player* reqInventorySlot() {
    for (int i = 0; i < getPartyCount(); i++) {
        Player* player = GetPlayer(i);
        if (player->player_414() < 16) {
            return player;
        }
    }

    return NULL;
}

extern "C" ASM_FUNC("asm/non_matching/guest/tellPlayerInventoryFull.inc", void tellPlayerInventoryFull());
extern "C" ASM_FUNC("asm/non_matching/guest/throwAwayItem.inc", void throwAwayItem());
extern "C" ASM_FUNC("asm/non_matching/guest/sub_08061678.inc", void sub_08061678());
extern "C" ASM_FUNC("asm/non_matching/guest/sub_080616C4.inc", void sub_080616C4());
extern "C" ASM_FUNC("asm/non_matching/guest/checkGiveUpItem.inc", void checkGiveUpItem());
extern "C" ASM_FUNC("asm/non_matching/guest/tellGaveUpItem.inc", void tellGaveUpItem());
extern "C" ASM_FUNC("asm/non_matching/guest/sub_08061954.inc", void sub_08061954());
