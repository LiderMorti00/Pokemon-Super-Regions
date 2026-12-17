#include "global.h"
#include "event_data.h"
#include "fieldmap.h"
#include "item_use.h"
#include "task.h"
#include "test/test.h"
#include "constants/event_bg.h"
#include "constants/flags.h"

TEST("SE Dowsing Machine ignores unrelated sprite data and only detects uncollected items in range")
{
    static const struct BgEvent hiddenItem = {
        .x = 10,
        .y = 10,
        .kind = BG_EVENT_HIDDEN_ITEM,
        .bgUnion.hiddenItem.hiddenItemId = FLAG_HIDDEN_ITEM_LAVARIDGE_TOWN_ICE_HEAL - FLAG_HIDDEN_ITEMS_START,
    };
    static const struct MapEvents events = { .bgEventCount = 1, .bgEvents = &hiddenItem };
    static const struct MapLayout layout = { .width = 32, .height = 32 };
    u8 playerId = gPlayerAvatar.objectEventId;
    struct ObjectEvent originalPlayer = gObjectEvents[playerId];
    struct MapHeader originalHeader = gMapHeader;
    s16 originalSpriteData = gSprites[0].data[2];
    bool8 alreadyCollected = FlagGet(FLAG_HIDDEN_ITEM_LAVARIDGE_TOWN_ICE_HEAL);
    u8 taskId = CreateTask(TaskDummy, 0);

    gMapHeader.mapLayout = &layout;
    gMapHeader.connections = NULL;
    gObjectEvents[playerId].fieldEffectSpriteId = 0;
    gSprites[0].data[2] = TRUE;
    gObjectEvents[playerId].currentCoords.x = 20 + MAP_OFFSET;
    gObjectEvents[playerId].currentCoords.y = 10 + MAP_OFFSET;

    FlagClear(FLAG_HIDDEN_ITEM_LAVARIDGE_TOWN_ICE_HEAL);
    bool8 outsideRange = ItemfinderCheckForHiddenItems(&events, taskId);
    gObjectEvents[playerId].currentCoords.x = 12 + MAP_OFFSET;
    bool8 nearby = ItemfinderCheckForHiddenItems(&events, taskId);
    gObjectEvents[playerId].currentCoords.x = 10 + MAP_OFFSET;
    bool8 underneath = ItemfinderCheckForHiddenItems(&events, taskId);
    FlagSet(FLAG_HIDDEN_ITEM_LAVARIDGE_TOWN_ICE_HEAL);
    bool8 afterPickup = ItemfinderCheckForHiddenItems(&events, taskId);

    if (!alreadyCollected)
        FlagClear(FLAG_HIDDEN_ITEM_LAVARIDGE_TOWN_ICE_HEAL);
    gSprites[0].data[2] = originalSpriteData;
    gObjectEvents[playerId] = originalPlayer;
    gMapHeader = originalHeader;
    DestroyTask(taskId);

    EXPECT(!outsideRange);
    EXPECT(nearby);
    EXPECT(underneath);
    EXPECT(!afterPickup);
}
