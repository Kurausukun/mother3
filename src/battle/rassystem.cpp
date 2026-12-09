// Auto-generated source file
#include "global.h"
#include "battle/archive.h"
#include "battle/bgengine.h"
#include "battle/graphics.h"
#include "battle/rasSystem.h"

extern "C" ASM_FUNC("asm/non_matching/rassystem/sub_0806E820.inc", void sub_0806E820());
extern "C" ASM_FUNC("asm/non_matching/rassystem/sub_0806E8BC.inc", void sub_0806E8BC());
extern "C" ASM_FUNC("asm/non_matching/rassystem/sub_0806E90C.inc", void sub_0806E90C());
extern "C" ASM_FUNC("asm/non_matching/rassystem/sub_0806E93C.inc", void sub_0806E93C());
extern "C" ASM_FUNC("asm/non_matching/rassystem/sub_0806E948.inc", void sub_0806E948());
extern "C" ASM_FUNC("asm/non_matching/rassystem/sub_0806E978.inc", void sub_0806E978());
extern "C" ASM_FUNC("asm/non_matching/rassystem/sub_0806E9A0.inc", void sub_0806E9A0());
extern "C" ASM_FUNC("asm/non_matching/rassystem/sub_0806E9C4.inc", void sub_0806E9C4());
extern "C" ASM_FUNC("asm/non_matching/rassystem/sub_0806E9E8.inc", void sub_0806E9E8());
extern "C" ASM_FUNC("asm/non_matching/rassystem/sub_0806EA0C.inc", void sub_0806EA0C());
extern "C" ASM_FUNC("asm/non_matching/rassystem/sub_0806EA18.inc", void sub_0806EA18());
extern "C" ASM_FUNC("asm/non_matching/rassystem/sub_0806EA2C.inc", void sub_0806EA2C());
extern "C" ASM_FUNC("asm/non_matching/rassystem/sub_0806EA34.inc", void sub_0806EA34());
extern "C" ASM_FUNC("asm/non_matching/rassystem/sub_0806EA74.inc", void sub_0806EA74());
extern "C" ASM_FUNC("asm/non_matching/rassystem/sub_0806EA7C.inc", void sub_0806EA7C());
extern "C" ASM_FUNC("asm/non_matching/rassystem/sub_0806EA88.inc", void sub_0806EA88());
extern "C" ASM_FUNC("asm/non_matching/rassystem/sub_0806EAC8.inc", void sub_0806EAC8());
extern "C" ASM_FUNC("asm/non_matching/rassystem/sub_0806EB2C.inc", void sub_0806EB2C());

MANAGER_IMPL(RasSystem);

RasSystem::RasSystem() {
    mLayerEntryCount = mMasterEntryCount = 0;
    
    BGEngine* bgengine = BGEngineManager::makeInstance();

    Point p = Point(0x100, 0x100);
    bgengine->sub_0806B2CC(2, p);
    bgengine->sub_0806B698(2, 0x100);
    bgengine->sub_0806B850(2, 2);
    bgengine->setVisible(2, 1);
    bgengine->setPriority(2, 6);

    Point p2 = Point(0x100, 0x100);
    bgengine->sub_0806B2CC(3, p2);
    bgengine->sub_0806B698(3, 0x100);
    bgengine->sub_0806B850(3, 2);
    bgengine->setVisible(3, 1);
    bgengine->setPriority(3, 6);
}

RasSystem::~RasSystem() {
    BGEngineManager::destroy();
}

bool32 RasSystem::init(const ResPtrSized& ref, ResPtr& ref2) {
    RASResource* ras = RAS(ref);
    
    if (ras->header == HEADER_RAS){
        mLayerEntryCount = ras->layer_entry_count;
        mLayerEntries = (RASLayerEntry*)(ref.address + 8);
        mMasterEntryCount = ras->master_entry_count;
        mMasterEntries = (RASMasterEntry*)getLayerEntry(mLayerEntryCount);

        if (*(u32*)getMasterEntry(mMasterEntryCount) == FOOTER_RAS)
            return mRes.set(ref2);
    }
        
    return false;
}

u16 RasSystem::getMasterEntryCount() {
    return mMasterEntryCount;
}

RASMasterEntry* RasSystem::getMasterEntry(s32 index) {
    return &mMasterEntries[index];
}

u16 RasSystem::getLayerEntryCount() {
    return mLayerEntryCount;
}

RASLayerEntry* RasSystem::getLayerEntry(s32 index) {
    return &mLayerEntries[index];
}

s32 RasSystem::type() {
    return mRes.type();
}

ResPtrSized RasSystem::loadEntry(u32 index) {
    return LoadRes(&mRes, index);
}