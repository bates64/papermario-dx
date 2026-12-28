#include "common.h"
#include "model.h"

// Holds gBackgroundImage then gMapShapeData, which undefined_syms.txt pins to addresses packed map assets rely on.
BSS u8 SceneryMemory[0x10000 + sizeof(ShapeFile)];
