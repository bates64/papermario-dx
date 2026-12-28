#include "common.h"
#include "dx/boot.h"
#include "ld_addrs.h"
#include "npc.h"
#include "hud_element.h"
#include "rumble.h"
#include "sprite.h"
#include "model.h"
#include <string.h>
#include "world/surfaces.h"
#include "dx/overlay.h"

#define ASSET_TABLE_HEADER_SIZE 0x20
#define ASSET_TABLE_FIRST_ENTRY (mapfs_ROM_START + ASSET_TABLE_HEADER_SIZE)

BSS const char* wMapName;
BSS MapSettings gMapSettings;

char wMapTexName[ASSET_NAME_MAX];
char wMapHitName[ASSET_NAME_MAX];
char wMapShapeName[ASSET_NAME_MAX];
char wMapBgName[ASSET_NAME_MAX];

s32 WorldReverbModeMapping[] = { 0, 1, 2, 3 };

typedef struct {
    /* 0x00 */ char name[ASSET_NAME_MAX];
    /* 0x20 */ u32 offset;
    /* 0x24 */ u32 compressedLength;
    /* 0x28 */ u32 decompressedLength;
} AssetHeader; // size = 0x2C

void load_map_hit_asset(void);

#if defined(SHIFT) || VERSION_IQUE
#define shim_general_heap_create_obfuscated general_heap_create
#endif

extern ShapeFile gMapShapeData;

void load_map_script_lib(void) {
    DMA_COPY_SEGMENT(world_script_api);
}

static s32 import_s32(const Overlay* ovl, const char* name) {
    const s32* value = ovl_import(ovl, name);
    return value != nullptr ? *value : 0;
}

/// Takes a map's settings from its deprecated OVL_DEF_MAP if it has one, or else from its EVS_Main and the settings the
/// build exports from its features.json.
static void load_map_settings(const Overlay* ovl, const char* mapName) {
    const MapSettings* settings = ovl_import(ovl, "settings");
    if (settings != nullptr) {
        gMapSettings = *settings;
        return;
    }

    gMapSettings = (MapSettings) {
        .main = ovl_import(ovl, "EVS_Main"),
        .entryList = ovl_import(ovl, "_entryList"),
        .entryCount = import_s32(ovl, "_entryCount"),
        .bgName = ovl_import(ovl, "_bgName"),
        .songVariation = import_s32(ovl, "_songVariation"),
        .sfxReverb = import_s32(ovl, "_sfxReverb"),
    };
    ASSERT_MSG(gMapSettings.main != nullptr, "Map '%s' has no EVS_Main", mapName);

    // a get_tattle function in the map's code overrides the tattle in its features.json
    gMapSettings.tattle.get = ovl_import(ovl, "get_tattle");
    if (gMapSettings.tattle.get == nullptr) {
        gMapSettings.tattle.msgID = import_s32(ovl, "_tattle");
    }
}

/// Sets up the location, camera, and fog the build exports from the map's features.json. The map's main EVT script
/// starts after, so it can change them.
static void apply_map_features(const Overlay* ovl) {
    const s32* location = ovl_import(ovl, "_location");
    if (location != nullptr) {
        evt_set_variable(nullptr, GB_WorldLocation, *location);
    }

    const MapCamera* mapCamera = ovl_import(ovl, "_camera");
    if (mapCamera != nullptr) {
        Camera* camera = &gCameras[CAM_DEFAULT];
        camera->updateMode = CAM_UPDATE_FROM_ZONE;
        camera->needsInit = true;
        camera->needsReinit = true;
        camera->vfov = mapCamera->vfov;
        camera->nearClip = mapCamera->nearClip;
        camera->farClip = mapCamera->farClip;
        camera->bgColor[0] = mapCamera->bgColor[0];
        camera->bgColor[1] = mapCamera->bgColor[1];
        camera->bgColor[2] = mapCamera->bgColor[2];
        if (mapCamera->leadsPlayer) {
            camera->flags |= CAMERA_FLAG_LEAD_PLAYER;
        } else {
            camera->flags &= ~CAMERA_FLAG_LEAD_PLAYER;
        }
        camera->flags &= ~CAMERA_FLAG_DISABLED;
    }

    const MapFog* worldFog = ovl_import(ovl, "_worldFog");
    if (worldFog != nullptr) {
        enable_world_fog();
        set_world_fog_dist(worldFog->start, worldFog->end);
        set_world_fog_color(worldFog->color[0], worldFog->color[1], worldFog->color[2], worldFog->color[3]);
    }

    const MapFog* entityFog = ovl_import(ovl, "_entityFog");
    if (entityFog != nullptr) {
        enable_entity_fog();
        set_entity_fog_dist(entityFog->start, entityFog->end);
        set_entity_fog_color(entityFog->color[0], entityFog->color[1], entityFog->color[2], entityFog->color[3]);
    }
}

void load_map_by_IDs(s16 areaID, s16 mapID, s16 loadType) {
    s32 skipLoadingAssets = 0;
    const char* mapName;
    u32 decompressedSize;

    ovl_unload_type(OVL_MAP);

    sfx_stop_env_sounds();
    gOverrideFlags &= ~GLOBAL_OVERRIDES_40;
    gOverrideFlags &= ~GLOBAL_OVERRIDES_ENABLE_FLOOR_REFLECTION;

    gGameStatusPtr->playerSpriteSet = PLAYER_SPRITES_MARIO_WORLD;
    surface_set_walk_effect(SURFACE_WALK_FX_STANDARD);
    phys_set_player_sliding_check(nullptr);
    phys_set_landing_adjust_cam_check(nullptr);

#if !VERSION_IQUE
    load_obfuscation_shims();
#endif
    shim_general_heap_create_obfuscated();

#if VERSION_JP
    reset_max_rumble_duration();
#endif
    clear_render_tasks();
    clear_worker_list();
    clear_script_list();

    switch (loadType) {
        case LOAD_FROM_MAP:
            clear_area_flags();
            gGameStatusPtr->loadType = LOAD_FROM_MAP;
            break;
        case LOAD_FROM_FILE_SELECT:
            fio_deserialize_state();
            gGameStatusPtr->loadType = LOAD_FROM_FILE_SELECT;
            if (dx_boot_use_entrance()) {
                // the map's scripts place the player at the entrance as for any other map change
                gGameStatusPtr->loadType = LOAD_FROM_MAP;
            }
            areaID = gGameStatusPtr->areaID;
            mapID = gGameStatusPtr->mapID;
            gGameStatusPtr->prevArea = areaID;
            break;
    }

    gGameStatusPtr->mapShop = nullptr;

    ASSERT_MSG(gAreas[areaID].maps != nullptr, "Invalid area ID %d", areaID);
    ASSERT_MSG(mapID < gAreas[areaID].mapCount, "Invalid map ID %d in %s", mapID, gAreas[areaID].id);
    mapName = gAreas[areaID].maps[mapID];

#if DX_DEBUG_MENU
    dx_debug_set_map_info(mapName, gGameStatus.entryID);
#endif

    use_map_geometry(mapName);

    wMapName = mapName;
    load_map_script_lib();

    Overlay* ovl = ovl_load(mapName, OVL_MAP);
    load_map_settings(ovl, mapName);

    if (gMapSettings.bgName != nullptr) {
        strcpy(wMapBgName, gMapSettings.bgName);
    }

    s32 (*init)(void) = ovl_import(ovl, "map_init");
    if (init != nullptr) {
        skipLoadingAssets = init();
    }

    if (!skipLoadingAssets) {
        ShapeFile* shapeFile = &gMapShapeData;
        void* yay0Asset = load_asset_by_name(wMapShapeName, &decompressedSize);

        decode_yay0(yay0Asset, shapeFile);
        general_heap_free(yay0Asset);

        gMapSettings.modelTreeRoot = shapeFile->header.root;
        gMapSettings.modelNameList = shapeFile->header.modelNames;
        gMapSettings.colliderNameList = shapeFile->header.colliderNames;
        gMapSettings.zoneNameList = shapeFile->header.zoneNames;
    }

    if (gMapSettings.bgName != nullptr) {
        load_map_bg(wMapBgName);
    }

#if !VERSION_IQUE
    load_obfuscation_shims();
#endif
    shim_general_heap_create_obfuscated();

    sfx_clear_env_sounds(0);
    clear_worker_list();
    clear_script_list();
    create_cameras();
    spr_init_sprites(gGameStatusPtr->playerSpriteSet);
    clear_animator_list();
    clear_entity_models();
    clear_npcs();
    hud_element_clear_cache();
    clear_trigger_data();
    clear_model_data();
    clear_sprite_shading_data();
    reset_background_settings();

    if (gGameStatusPtr->introPart == INTRO_PART_NONE) {
        reset_back_screen_overlay_progress();
    }

    if (!skipLoadingAssets) {
        initialize_collision();
        load_map_hit_asset();
    }

    reset_battle_status();
    clear_encounter_status();
    clear_entity_data(true);
    clear_effect_data();
    clear_player_status();
    player_reset_data();
    partner_reset_data();
    clear_printers();
    clear_item_entity_data();

    gPlayerStatus.targetYaw = gPlayerStatus.curYaw;

    sfx_set_reverb_mode(WorldReverbModeMapping[gMapSettings.sfxReverb & 0x3]);
    sfx_reset_door_sounds();

    if (!skipLoadingAssets && gMapSettings.modelTreeRoot != nullptr) {
        load_data_for_models(gMapSettings.modelTreeRoot);
    }

    if (gMapSettings.bgName != nullptr) {
        set_background(&gBackgroundImage);
    } else {
        set_background_size(SCREEN_XMAX - SCREEN_XMIN, SCREEN_YMAX - SCREEN_YMIN, SCREEN_INSET_X, SCREEN_INSET_Y);
    }

    gCurrentCameraID = CAM_DEFAULT;
    gCameras[CAM_DEFAULT].flags |= CAMERA_FLAG_DISABLED;
    gCameras[CAM_BATTLE].flags |= CAMERA_FLAG_DISABLED;
    gCameras[CAM_TATTLE].flags |= CAMERA_FLAG_DISABLED;
    gCameras[CAM_HUD].flags |= CAMERA_FLAG_DISABLED;

    if (gGameStatusPtr->introPart == INTRO_PART_NONE) {
        set_cam_viewport(CAM_DEFAULT, 12, 20, 296, 200);
    } else {
        set_cam_viewport(CAM_DEFAULT, 29, 28, 262, 162);
    }

    initialize_status_bar();
    gGameStatusPtr->unk_90 = 1000;
    gGameStatusPtr->unk_92 = 1000;

    apply_sprite_shading(ovl_import(ovl, "_spriteShading"));
    apply_map_features(ovl);

    gGameStatusPtr->mainScriptID =
        start_script_in_group(gMapSettings.main, EVT_PRIORITY_0, 0, EVT_GROUP_NEVER_PAUSE)->id;
}

MapSettings* get_current_map_settings(void) {
    return &gMapSettings;
}

NODISCARD b32 get_map_IDs_by_name(const char* mapName, s16* areaID, s16* mapID) {
    s32 i;
    s32 j;
    const char* const* maps;

    for (i = 0; (maps = gAreas[i].maps) != nullptr; i++) {
        for (j = 0; j < gAreas[i].mapCount; j++) {
            if (strcmp(maps[j], mapName) == 0) {
                *areaID = i;
                *mapID = j;
                return true;
            }
        }
    }

    return false;
}

NODISCARD b32 get_map_IDs_by_hash(u32 hash, s16* areaID, s16* mapID) {
    s32 i;
    s32 j;
    const char* const* maps;

    for (i = 0; (maps = gAreas[i].maps) != nullptr; i++) {
        for (j = 0; j < gAreas[i].mapCount; j++) {
            if (hash_string(maps[j]) == hash) {
                *areaID = i;
                *mapID = j;
                return true;
            }
        }
    }

    return false;
}

// named as tools/build/configure.py names a map's geometry
void use_map_geometry(const char* mapName) {
    ASSERT_MSG(strlen("w__shape") + strlen(mapName) < ASSET_NAME_MAX, "Map name '%.64s' is too long", mapName);
    sprintf(wMapShapeName, "w_%s_shape", mapName);
    sprintf(wMapHitName, "w_%s_hit", mapName);
}

void get_map_IDs_by_name_checked(const char* mapName, s16* areaID, s16* mapID) {
    ASSERT_MSG(get_map_IDs_by_name(mapName, areaID, mapID), "Map not found: %s", mapName);
}

void* load_asset_by_name(const char* assetName, u32* decompressedSize) {
    AssetHeader firstHeader;
    AssetHeader* assetTableBuffer;
    AssetHeader* curAsset;
    void* ret;

    dma_copy((u8*) ASSET_TABLE_FIRST_ENTRY, (u8*) ASSET_TABLE_FIRST_ENTRY + sizeof(AssetHeader), &firstHeader);
    assetTableBuffer = heap_malloc(firstHeader.offset);
    curAsset = &assetTableBuffer[0];
    dma_copy((u8*) ASSET_TABLE_FIRST_ENTRY, (u8*) ASSET_TABLE_FIRST_ENTRY + firstHeader.offset, assetTableBuffer);
    while (strcmp(curAsset->name, assetName) != 0) {
        ASSERT_MSG(curAsset->name[0] != '\0', "Asset not found: %s", assetName);
        curAsset++;
    }
    *decompressedSize = curAsset->decompressedLength;
    ret = general_heap_malloc(curAsset->compressedLength);
    ASSERT(ret != nullptr);
    dma_copy(
        (u8*) ASSET_TABLE_FIRST_ENTRY + curAsset->offset,
        (u8*) ASSET_TABLE_FIRST_ENTRY + curAsset->offset + curAsset->compressedLength, ret
    );
    heap_free(assetTableBuffer);
    return ret;
}

#include "world/gAreas.inc.c"
