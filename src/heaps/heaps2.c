#include "common.h"

BSS u8 WorldEntityHeapBottom[WORLD_ENTITY_HEAP_SIZE] ALIGNED(16);
BSS u8 heap_collisionHead[COLLISION_HEAP_SIZE] ALIGNED(16);
