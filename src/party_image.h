#ifndef _PARTY_IMAGE_H_
#define _PARTY_IMAGE_H_

#include "common.h"

#define PARTY_IMAGE_PALETTE_SIZE 256
#define PARTY_IMAGE_WIDTH 150
#define PARTY_IMAGE_HEIGHT 105

/// A decompressed `party_*` asset.
typedef struct ALIGNED(8) PartyImage {
    /* 0x0000 */ PAL_BIN palette[PARTY_IMAGE_PALETTE_SIZE];
    /* 0x0200 */ IMG_BIN raster[PARTY_IMAGE_WIDTH * PARTY_IMAGE_HEIGHT];
    /* 0x3F86 */ PAD(10);
} PartyImage; // size = 0x3F90

#endif
