enum {
    VINE_0      = 0,
    VINE_1      = 1,
    VINE_2      = 2,
    VINE_3      = 3,
    NUM_VINES   = 4
};

BSS u8 Vine0Base[0x4000] ALIGNED(8);
BSS u8 Vine1Base[0x3000] ALIGNED(8);
BSS u8 Vine2Base[0x3000] ALIGNED(8);
BSS u8 Vine3Base[0x6000] ALIGNED(8);
#define VINE_0_BASE (s32) Vine0Base
#define VINE_1_BASE (s32) Vine1Base
#define VINE_2_BASE (s32) Vine2Base
#define VINE_3_BASE (s32) Vine3Base

#include "world/common/lava_piranha/skele1.inc.c"
#include "world/common/lava_piranha/skele2.inc.c"
#include "world/common/lava_piranha/skele3.inc.c"
