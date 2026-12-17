#include "global.h"
#include "test/test.h"
#include "item.h"
#include "constants/items.h"

// Super Emerald: the TM/HM pocket moved from SaveBlock1 (64 slots) to SaveBlock3 (AUDIT pass 32)
TEST("SE bag: an old save's TMs move once to the bigger TM/HM pocket")
{
    u32 i;
    struct ItemSlot saved[SE_BAG_TMHM_COUNT];

    memcpy(saved, gSaveBlock3Ptr->seTMsHMs, sizeof(saved));
    memset(gSaveBlock3Ptr->seTMsHMs, 0, sizeof(gSaveBlock3Ptr->seTMsHMs));
    for (i = 0; i < BAG_TMHM_COUNT; i++)
    {
        gSaveBlock1Ptr->bag.TMsHMs[i].itemId = ITEM_TM01 + i;
        gSaveBlock1Ptr->bag.TMsHMs[i].quantity = 0x1234;
    }
    gSaveBlock3Ptr->seTMsHMsMoved = FALSE;
    SE_MoveTMHMPocket();
    EXPECT(gSaveBlock3Ptr->seTMsHMsMoved);
    EXPECT_EQ(gSaveBlock3Ptr->seTMsHMs[0].itemId, ITEM_TM01);
    EXPECT_EQ(gSaveBlock3Ptr->seTMsHMs[63].itemId, ITEM_TM01 + 63);
    EXPECT_EQ(gSaveBlock3Ptr->seTMsHMs[63].quantity, 0x1234);
    EXPECT_EQ(gSaveBlock3Ptr->seTMsHMs[64].itemId, ITEM_NONE);
    EXPECT_EQ(gSaveBlock1Ptr->bag.TMsHMs[0].itemId, ITEM_NONE);
    gSaveBlock3Ptr->seTMsHMs[0].itemId = ITEM_TM02;
    SE_MoveTMHMPocket(); // only once
    EXPECT_EQ(gSaveBlock3Ptr->seTMsHMs[0].itemId, ITEM_TM02);
    SetBagItemsPointers();
    u32 cap = gBagPockets[POCKET_TM_HM].capacity;
    EXPECT_EQ(cap, SE_BAG_TMHM_COUNT);
    EXPECT(gBagPockets[POCKET_TM_HM].itemSlots == gSaveBlock3Ptr->seTMsHMs);
    memcpy(gSaveBlock3Ptr->seTMsHMs, saved, sizeof(saved));
}

// Super Emerald: Items (30 -> 80) and Key Items (30 -> 64) moved to the end of SaveBlock1 (AUDIT pass 34)
TEST("SE bag: an old save's items and key items move once to the bigger pockets")
{
    u32 i, cap;

    ClearBag();
    for (i = 0; i < BAG_ITEMS_COUNT; i++)
    {
        gSaveBlock1Ptr->bag.items[i].itemId = ITEM_POTION + i;
        gSaveBlock1Ptr->bag.items[i].quantity = 0x0101;
        gSaveBlock1Ptr->bag.keyItems[i].itemId = ITEM_BICYCLE;
        gSaveBlock1Ptr->bag.keyItems[i].quantity = 0x0202;
    }
    gSaveBlock1Ptr->seItemPocketsMoved = FALSE;
    SE_MoveItemPockets();
    EXPECT(gSaveBlock1Ptr->seItemPocketsMoved);
    EXPECT_EQ(gSaveBlock1Ptr->seItems[0].itemId, ITEM_POTION);
    EXPECT_EQ(gSaveBlock1Ptr->seItems[29].itemId, ITEM_POTION + 29);
    EXPECT_EQ(gSaveBlock1Ptr->seItems[29].quantity, 0x0101);
    EXPECT_EQ(gSaveBlock1Ptr->seItems[30].itemId, ITEM_NONE);
    EXPECT_EQ(gSaveBlock1Ptr->seKeyItems[29].quantity, 0x0202);
    EXPECT_EQ(gSaveBlock1Ptr->seKeyItems[30].itemId, ITEM_NONE);
    EXPECT_EQ(gSaveBlock1Ptr->bag.items[0].itemId, ITEM_NONE);
    EXPECT_EQ(gSaveBlock1Ptr->bag.keyItems[0].itemId, ITEM_NONE);
    gSaveBlock1Ptr->seItems[0].itemId = ITEM_SUPER_POTION;
    SE_MoveItemPockets(); // only once
    EXPECT_EQ(gSaveBlock1Ptr->seItems[0].itemId, ITEM_SUPER_POTION);
    SetBagItemsPointers();
    cap = gBagPockets[POCKET_ITEMS].capacity;
    EXPECT_EQ(cap, SE_BAG_ITEMS_COUNT);
    cap = gBagPockets[POCKET_KEY_ITEMS].capacity;
    EXPECT_EQ(cap, SE_BAG_KEYITEMS_COUNT);
    EXPECT(gBagPockets[POCKET_ITEMS].itemSlots == gSaveBlock1Ptr->seItems);
    EXPECT(gBagPockets[POCKET_KEY_ITEMS].itemSlots == gSaveBlock1Ptr->seKeyItems);
    ClearBag();
}

TEST("SE bag: every key item fits and the final slot is addressable")
{
    struct BagPocket *pocket = &gBagPockets[POCKET_KEY_ITEMS];
    u32 count = 0;

    ClearBag();
    for (enum Item item = ITEM_NONE + 1; item < ITEMS_COUNT; item++)
    {
        if (GetItemPocket(item) != POCKET_KEY_ITEMS)
            continue;
        EXPECT(AddBagItem(item, 1));
        EXPECT(CheckBagHasItem(item, 1));
        count++;
    }

    EXPECT(count > SE_BAG_KEYITEMS_PRIMARY_COUNT);
    EXPECT(count <= SE_BAG_KEYITEMS_COUNT);
    EXPECT_EQ((u32)pocket->capacity, SE_BAG_KEYITEMS_COUNT);
    BagPocket_SetSlotItemIdAndCount(pocket, pocket->capacity - 1, ITEM_BICYCLE, 1);
    EXPECT_EQ(gSaveBlock1Ptr->bag.keyItems[BAG_KEYITEMS_COUNT - 1].itemId, ITEM_BICYCLE);
    ClearBag();
}

TEST("SE bag: removing a cost across two stacks only removes the requested amount")
{
    struct BagPocket *pocket = &gBagPockets[POCKET_ITEMS];

    ClearBag();
    BagPocket_SetSlotItemIdAndCount(pocket, 0, ITEM_RED_SHARD, 2);
    BagPocket_SetSlotItemIdAndCount(pocket, 1, ITEM_RED_SHARD, 5);

    EXPECT(!RemoveBagItem(ITEM_RED_SHARD, 8));
    EXPECT(CheckBagHasItem(ITEM_RED_SHARD, 7));
    EXPECT(RemoveBagItem(ITEM_RED_SHARD, 3));
    EXPECT(CheckBagHasItem(ITEM_RED_SHARD, 4));
    EXPECT(!CheckBagHasItem(ITEM_RED_SHARD, 5));
    ClearBag();
}
