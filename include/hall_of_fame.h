#ifndef GUARD_HALL_OF_FAME_H
#define GUARD_HALL_OF_FAME_H

struct HallofFameMon
{
    u32 tid;
    u32 personality;
    u16 isShiny:1;
    enum Species species:15;
    u8 lvl;
    u8 nickname[POKEMON_NAME_LENGTH];
    u8 league:3;
    u8 megaForm:5;
};

struct HallofFameTeam
{
    struct HallofFameMon mon[PARTY_SIZE];
};

extern struct HallofFameTeam *gHoFSaveBuffer;

struct Pokemon;
void SE_RecordHallOfFameDetails(struct HallofFameMon *record, struct Pokemon *mon);
u16 SE_GetHallOfFameDisplaySpecies(const struct HallofFameMon *record);
void SE_FormatHallOfFameNumber(u8 *out, const struct HallofFameTeam *team);
void CB2_DoHallOfFameScreen(void);
void CB2_DoHallOfFameScreenDontSaveData(void);
void CB2_DoHallOfFamePC(void);

// hof_pc.c
void ReturnFromHallOfFamePC(void);

#endif // GUARD_HALL_OF_FAME_H
