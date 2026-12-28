#include "common.h"
#include "npc.h"
#include "party_image.h"

API_CALLABLE(LoadPartyImage) {
    static PartyImage img;
    static MessageImageData image;

    const char* assetName = (const char*) evt_get_variable(script, *script->ptrReadPos);
    u32 decompressedSize;
    void* compressed = load_asset_by_name(assetName, &decompressedSize);

    decode_yay0(compressed, &img);
    general_heap_free(compressed);

    image.raster = img.raster;
    image.palette = img.palette;

    image.width = PARTY_IMAGE_WIDTH;
    image.height = PARTY_IMAGE_HEIGHT;
    image.format = G_IM_FMT_CI;
    image.bitDepth = G_IM_SIZ_8b;
    set_message_images(&image);
    return ApiStatus_DONE2;
}
