// Super Emerald: the Arceus Plates quest (AUDIT pass 59). Counts the different Plates the player has,
// in the Bag or held by a party Pokémon.
#include "global.h"
#include "event_data.h"
#include "item.h"
#include "pokemon.h"
#include "constants/items.h"

#define NUM_PLATES (ITEM_PIXIE_PLATE - ITEM_FLAME_PLATE + 1)

u32 SE_CountPlatesOwned(void)
{
    u32 count = 0;

    for (u32 item = ITEM_FLAME_PLATE; item <= ITEM_PIXIE_PLATE; item++)
    {
        bool32 found = CheckBagHasItem(item, 1);
        for (u32 i = 0; !found && i < PARTY_SIZE; i++)
        {
            if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_HELD_ITEM) == item)
                found = TRUE;
        }
        count += found;
    }
    return count;
}

// VAR_RESULT = Plates owned; gSpecialVar_0x8004 = TRUE when all of them
void SE_CountPlates(void)
{
    gSpecialVar_Result = SE_CountPlatesOwned();
    gSpecialVar_0x8004 = (gSpecialVar_Result == NUM_PLATES);
}
