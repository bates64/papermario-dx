#include "common.h"
#if DX_DEBUG_MENU
#include "dx/debug/menu.hpp"
#include "dx/debug/ui.hpp"
#include "qsort.h"

static bool ShowCollision;
static bool CullBack = true;
static bool ShowDisabled = true;
static bool HideModels;
static bool ExtrudeFaces;
static bool HighlightFloor;
static bool HighlightWall;
static s32 NearFadeDist = 1;

void collision_menu(Ui& ui) {
    auto menu = ui.menu("View Collision");
    if (!menu) {
        return;
    }
    ui.toggle("Show Collision", ShowCollision);
    ui.toggle("Cull Back", CullBack);
    ui.toggle("Show Disabled", ShowDisabled);
    ui.toggle("Hide Models", HideModels);
    ui.toggle("Extrude Faces", ExtrudeFaces);
    ui.toggle("Highlight Floor", HighlightFloor);
    ui.toggle("Highlight Wall", HighlightWall);
    ui.number("Near Fade Dist", NearFadeDist, 0, 9);
}

static void add_vtx(Vtx_t* vtxBuffer, Vec3f* vert, Vec3f* normal, s32 r, s32 g, s32 b, s32 a) {
    if (ExtrudeFaces) {
        vtxBuffer->ob[0] = vert->x + normal->x;
        vtxBuffer->ob[1] = vert->y + normal->y;
        vtxBuffer->ob[2] = vert->z + normal->z;
    } else {
        vtxBuffer->ob[0] = vert->x;
        vtxBuffer->ob[1] = vert->y;
        vtxBuffer->ob[2] = vert->z;
    }
    vtxBuffer->tc[0] = 0;
    vtxBuffer->tc[1] = 0;
    vtxBuffer->cn[0] = r;
    vtxBuffer->cn[1] = g;
    vtxBuffer->cn[2] = b;
    vtxBuffer->cn[3] = a;
}

#define MAX_DEBUG_TRIS 1024

typedef struct DebugTriangle {
    ColliderTriangle* tri;
    s16 depth;
    s16 colliderID;
} DebugTriangle;

static DebugTriangle DebugTris[MAX_DEBUG_TRIS];
static s32 DebugTriPos;

ALIGNED8 static Vtx_t DebugVtxBuf[3 * MAX_DEBUG_TRIS];
static s32 DebugVtxPos;

void dx_debug_draw_collision() {
    DebugTriangle temp;
    s32 rdpBufPos;
    b32 culling;
    s32 fadeDist;
    s32 i, j;
    s32 dist;

    Camera* camera = &gCameras[gCurrentCameraID];

    if (!ShowCollision) {
        return;
    }

    // find all collider triangles
    DebugTriPos = 0;
    for (i = 0; i < gCollisionData.numColliders; i++) {
        Collider* collider = &gCollisionData.colliderList[i];

        if ((collider->flags & COLLIDER_FLAG_IGNORE_PLAYER) && !ShowDisabled) {
            continue;
        }

        for (j = 0; j < collider->numTriangles; j++) {
            if (DebugTriPos < MAX_DEBUG_TRIS) {
                ColliderTriangle* tri = &collider->triangleTable[j];
                f32 outX, outY, outZ, outW;
                f32 cX = (tri->v1->x + tri->v2->x + tri->v3->x) / 3;
                f32 cY = (tri->v1->y + tri->v2->y + tri->v3->y) / 3;
                f32 cZ = (tri->v1->z + tri->v2->z + tri->v3->z) / 3;

                transform_point(camera->mtxPerspective, cX, cY, cZ, 1.0f, &outX, &outY, &outZ, &outW);

                if (outZ < -100) {
                    // dont draw triangles sufficiently far behind the camera
                    DebugTriPos--;
                } else {
                    DebugTris[DebugTriPos].tri = tri;
                    DebugTris[DebugTriPos].depth = outZ;
                    DebugTris[DebugTriPos].colliderID = i;
                }
            }
            DebugTriPos++;
        }
    }

    ASSERT(DebugTriPos < MAX_DEBUG_TRIS)

    // sort triangles by depth
#define LESS(i, j) DebugTris[i].depth > DebugTris[j].depth
#define SWAP(i, j) temp = DebugTris[i], DebugTris[i] = DebugTris[j], DebugTris[j] = temp
    QSORT(DebugTriPos, LESS, SWAP);
#undef LESS
#undef SWAP

    gDPPipeSync(gMainGfxPos++);
    gDPSetCycleType(gMainGfxPos++, G_CYC_1CYCLE);
    gDPSetRenderMode(gMainGfxPos++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
    gDPSetCombineMode(gMainGfxPos++, G_CC_SHADE, G_CC_SHADE);
    gSPTexture(gMainGfxPos++, 0x0080, 0x0080, 0, G_TX_RENDERTILE, G_OFF);
    gSPClearGeometryMode(gMainGfxPos++, G_LIGHTING | G_CULL_BACK);

    if (CullBack) {
        gSPSetGeometryMode(gMainGfxPos++, G_CULL_BACK | G_SHADING_SMOOTH);
        culling = true;
    } else {
        gSPSetGeometryMode(gMainGfxPos++, G_SHADING_SMOOTH);
        culling = false;
    }

    DebugVtxPos = 0;
    rdpBufPos = 0;

    // build the display list and fill DebugVtxBuf at the same time
    for (i = 0; i < DebugTriPos; i++) {
        DebugTriangle* debugTri = &DebugTris[i];
        ColliderTriangle* tri = debugTri->tri;
        s32 r, g, b, a;

        b32 highlight = false;
        if (HighlightFloor && debugTri->colliderID == gCollisionStatus.curFloor) {
            highlight = true;
        }
        if (HighlightWall && debugTri->colliderID == gCollisionStatus.curWall) {
            highlight = true;
        }

        if (rdpBufPos == 0) {
            // always load vertices 30 at a time
            gSPVertex(gMainGfxPos++, &DebugVtxBuf[DebugVtxPos], 30, 0);
        }

        // manage culling state for two-sided triangles
        if (CullBack) {
            if (!tri->oneSided && culling) {
                gDPPipeSync(gMainGfxPos++);
                gSPClearGeometryMode(gMainGfxPos++, G_CULL_BACK);
                culling = false;
            } else if (tri->oneSided && !culling) {
                gDPPipeSync(gMainGfxPos++);
                gSPSetGeometryMode(gMainGfxPos++, G_CULL_BACK);
                culling = true;
            }
        }

        // would be more efficient to pack these into gSP2Triangles ad hoc
        // but it becomes difficult to manage once RDP state changes enter the mix due to two-sided triangles
        gSP1Triangle(gMainGfxPos++, rdpBufPos, rdpBufPos + 1, rdpBufPos + 2, 0);

        // update rdp buffer pos for next triangle draw
        rdpBufPos += 3;
        if (rdpBufPos == 30) {
            rdpBufPos = 0;
        }

        if (highlight) {
            r = g = b = 196;
        } else {
            r = round(fabs(tri->normal.x) * 245.0);
            g = round(fabs(tri->normal.y) * 245.0);
            b = round(fabs(tri->normal.z) * 245.0);
        }
        a = 180;

        // fade triangles too close to the camera
        fadeDist = NearFadeDist;
        if (fadeDist > 0) {
            dist = debugTri->depth - (fadeDist - 1) * 25;
            if (dist < 20) {
                // from a=20 at d=40 to a=0 at d=-100
                a = CLAMP((dist + 100) / 6, 0, 20);
            } else {
                a = CLAMP(dist, 20, 180);
            }
        }

        // build vertices for this triangle
        add_vtx(&DebugVtxBuf[DebugVtxPos++], tri->v1, &tri->normal, r, g, b, a);
        add_vtx(&DebugVtxBuf[DebugVtxPos++], tri->v2, &tri->normal, r, g, b, a);
        add_vtx(&DebugVtxBuf[DebugVtxPos++], tri->v3, &tri->normal, r, g, b, a);
    }

    // done
    gDPPipeSync(gMainGfxPos++);
}

b32 dx_debug_should_hide_models() {
    return HideModels;
}

#endif
