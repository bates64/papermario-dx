typedef struct VineBuffer {
    u8* data;
    u32 capacity;
} VineBuffer;

API_CALLABLE(LoadAnimationFromTable) {
    static const VineBuffer buffers[NUM_VINES] = {
        [VINE_0] = { Vine0Base, sizeof(Vine0Base) },
        [VINE_1] = { Vine1Base, sizeof(Vine1Base) },
        [VINE_2] = { Vine2Base, sizeof(Vine2Base) },
        [VINE_3] = { Vine3Base, sizeof(Vine3Base) },
    };
    Bytecode* args = script->ptrReadPos;
    s32 type = evt_get_variable(script, *args++);
    s32 index = evt_get_variable(script, *args++);
    u32 start;
    u32 end;
    u32 size;

    ASSERT_MSG((u32) type < ARRAY_COUNT(buffers), "Invalid vine buffer %ld", type);
    ASSERT_MSG((u32) index < ARRAY_COUNT(VineAnimationsDmaTable) / 3, "Invalid vine animation %ld", index);
    start = (u32) VineAnimationsDmaTable[3 * index + 0];
    end = (u32) VineAnimationsDmaTable[3 * index + 1];
    size = end - start;
    ASSERT_MSG(
        end > start && size <= buffers[type].capacity, "Vine animation %ld (%lu bytes) does not fit buffer %ld", index,
        size, type
    );

    dma_copy((u8*) start, (u8*) end, buffers[type].data);
    return ApiStatus_DONE2;
}
