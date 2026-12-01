#include "global.h"
#include "fieldmap.h"
#include "overworld.h"
#include "test/test.h"
#include "constants/metatile_labels.h"

TEST("Brisk loads the expanded Littleroot Town with walkable grass")
{
    struct MapHeader saved = gMapHeader;
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_LITTLEROOT_TOWN), MAP_NUM(MAP_LITTLEROOT_TOWN));
    InitMap();

    EXPECT_EQ(gMapHeader.mapLayout->width, 100);
    EXPECT_EQ(gMapHeader.mapLayout->height, 100);
    EXPECT_EQ(gBackupMapLayout.width, 100 + MAP_OFFSET_W);
    EXPECT_EQ(gBackupMapLayout.height, 100 + MAP_OFFSET_H);

    for (s32 y = 0; y < 100; y++)
    {
        for (s32 x = y < 20 ? 32 : 0; x < 100; x++)
        {
            u16 entry = gBackupMapLayout.map[x + MAP_OFFSET + (y + MAP_OFFSET) * gBackupMapLayout.width];
            EXPECT_EQ(entry, PACK_METATILE(METATILE_General_Grass) | PACK_ELEVATION(3));
        }
    }

    EXPECT_EQ(MapGridGetCollisionAt(99 + MAP_OFFSET, 99 + MAP_OFFSET), 0);
    EXPECT_EQ(MapGridGetCollisionAt(100 + MAP_OFFSET, 99 + MAP_OFFSET), 1);
    gMapHeader = saved;
}

TEST("Brisk Littleroot save reload keeps expanded grass beyond the former map edge")
{
    struct MapHeader saved = gMapHeader;
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_LITTLEROOT_TOWN), MAP_NUM(MAP_LITTLEROOT_TOWN));
    gSaveBlock1Ptr->pos.x = 30;
    gSaveBlock1Ptr->pos.y = 17;
    for (u32 i = 0; i < ARRAY_COUNT(gSaveBlock1Ptr->mapView); i++)
        gSaveBlock1Ptr->mapView[i] = MAPGRID_UNDEFINED;

    InitMapFromSavedGame();

    EXPECT_EQ(MapGridGetMetatileIdAt(32 + MAP_OFFSET, 17 + MAP_OFFSET), METATILE_General_Grass);
    EXPECT_EQ(MapGridGetMetatileIdAt(30 + MAP_OFFSET, 20 + MAP_OFFSET), METATILE_General_Grass);
    gMapHeader = saved;
}
