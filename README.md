# Pokémon Super Regions

This repository shares the Super Emerald engine and maps across the planned
Super Fire Red, Super Heart & Soul, and Super Diamond & Pearl campaigns.

## Super Fire Red prototype

Build with the usual GBA toolchain:

    make REGIONS_EDITION=super-fire-red

Open `pokesuperfirered.gba` in mGBA and start a fresh save. The prototype
covers Pallet Town through the first badge in Pewter City. Visit Oak at his
lab to choose a partner and receive the Pokédex and PokéNav. On Route 2,
just outside Viridian City, his assistant can install the DexNav. Talking
to the assistant remains optional, including after visiting Pewter City.

Running `make` without an edition still builds the Super Emerald baseline.
The prototype and baseline use separate build directories and ROM names.

## Super Emerald base

A ROM hack built on [pokeemerald-expansion](https://github.com/rh-hideout/pokeemerald-expansion) 1.18.0. It plays the story of Pokémon Emerald in Hoenn with Omega Ruby / Alpha Sapphire data. The Hoenn League opens Johto. After the Johto League, you can pursue Team Rocket through Kanto and the Sevii Islands or take Professor Birch's invitation to Sinnoh.

Kanto, Johto and the Sevii Islands are set after the events of FireRed / LeafGreen and HeartGold / SoulSilver. Sinnoh is set after Diamond / Pearl / Platinum. The new Rocket and Galactic cases follow up on those events.

## Patch and quick help

Get the latest public BPS from the first post on [Whack a Hack](https://whackahack.com/foro/threads/pokemon-super-emerald-una-aventura-por-hoenn-johto-kanto-archi-sete-y-sinnoh.69435/) or [PokéCommunity](https://www.pokecommunity.com/threads/544663/). If a mirror's PokéNav has no **JOURNAL**, use the linked public patch and follow [the save transfer steps](#updating-your-patch-in-mgba).

**PokéNav → JOURNAL** is just above **SWITCH OFF**. To reach Sinnoh from Kanto, get the **Canalave Ticket** from Prof. Birch in Littleroot after beating the Johto League. Board the ship for **Canalave City** from **Vermilion**, **Olivine** or **Slateport**. You can go as soon as the ticket is yours.

Super Emerald uses official Pokémon species, forms and type matchups, with its own story and regional encounters.

## Region order

| Step | How to get there | Requirement |
| --- | --- | --- |
| 1. Hoenn | Main story | — |
| 2. Johto (Olivine City) | S.S. Tidal from Slateport Harbor | **Johto Ticket**, from Norman at the Petalburg Gym after you become Hoenn Champion |
| 3. Kanto | S.S. Aqua from Slateport or Olivine to Vermilion, the Magnet Train from Goldenrod to Saffron, or Route 22 from the Pokémon League gate | Beat the **Johto League** (the Magnet Train also needs the **Pass**, from Prof. Elm in New Bark Town) |
| 4. Sevii Islands | Seagallop ferry from Vermilion | **Rainbow Pass**, from Bill at his Sea Cottage on Cerulean Cape |
| 5. Sinnoh (Canalave City) | Ship from Slateport, Olivine or Vermilion | **Canalave Ticket**, from Prof. Birch in Littleroot after the Johto League |

Each port serves specific destinations. The PokéNav port card shows which routes are open and what you need for the others.

The PokéNav has a **Travel Journal** (JOURNAL in its menu). It opens on your NEXT OBJECTIVE: where to go, what to do and, if something is missing, where to get it. When more than one path is open, such as Kanto and Sinnoh after the Johto League, use Left and Right to switch between them. Press B to open the section list. Alongside Main Quests, Side Quests, Helping People and Activities, Legendary Pokémon collects encounter clues from all five regions and tracks catches in the Pokédex. Entries unlock as you explore and completed entries move to the end of each list. After the Sinnoh League and Looker’s case, speak to Cynthia inside the Celestic Town ruins to start **Echoes of Mt. Coronet**.

## The game

**Hoenn (main story)**
- The Emerald story, with Team Magma and Team Aqua, in FireRed-style graphics.
- Wild Pokémon, levels and trainer teams from Omega Ruby and Alpha Sapphire (both versions).
- Wallace is the Sootopolis Gym Leader, Steven is the Champion and Juan is a Contest coordinator in Lilycove.
- Steven gives the Mega Ring outside the Petalburg Gym after you beat Norman.

**Hoenn postgame**
- Norman gives the Johto Ticket. Prof. Birch gives a Johto starter (level 45, holding an Everstone).
- Gym Leader rematches up to level 75, Wally rematches, and an Elite Four and Steven rematch with ORAS teams.
- Event tickets from your rival, Mr. Briney, Prof. Cozmo and Wally; every legendary is at level 75.

**Johto (Heart & Soul maps)**
- You arrive in Olivine, the city where your family used to live.
- Eight Johto Gyms, the rival Gold and the Johto League at Indigo Plateau.
- Lugia (Silver Wing, from Jasmine) and Ho-Oh (Rainbow Wing, from Morty) once you have all eight badges.
- After the Johto League, Team Rocket returns. Their trail runs through Johto, Kanto and the Sevii Islands.

**Kanto (after HeartGold / SoulSilver)**
- Prof. Oak waits for you at the Vermilion City dock with a Kanto starter, whichever way you arrive.
- Leaders in the HGSS order: Blue leads Viridian and Janine leads Fuchsia.
- HGSS wild Pokémon by time of day, and HGSS trainers in the FireRed trainer spots, all on a postgame level curve.
- With the eight Kanto badges, the League rematch is stronger and Mt. Silver opens, with Red at the summit. Gym Leader rematches come after Red.
- The old Pokémon Mansion on Cinnabar Island is now the Pokémon Mansion Hotel, run with Agatha's help: staff, guests, daily Trainers from eight regions on the terraces, and Agatha herself on the top floor.

**Sevii Islands**
- Bill's Rainbow Pass opens all seven islands. The Bill and Celio story is already over, so the islands are for exploring: Trainer Tower, Lost Cave, the Rocket Warehouse and the legendaries.
- Ships from Alola stopped here for generations, so the wild Pokémon are Alolan. Professor Kukui and Professor Burnet are studying them from a house on One Island, with Hau.
- Kukui gives the **Z-Power Ring** and a first Z-Crystal. Seven trials, one per island: Kiawe (the trial of flames on Mt. Ember's summit), Sophocles (with Molayne), Mallow, Lana, Ilima, Kahuna Olivia (the carved stones of Ruin Valley) and Mina; Hau's practice battle, optional battles with Molayne and Kahili, a double battle against Kukui and Burnet, and the 18 type Z-Crystals spread over the seven islands.
- Burnet's report brings out the Tapus and the Ultra Beasts. Lusamine and Gladion wait for a battle too.

**Sinnoh (postgame)**
- Dawn welcomes you at Canalave. Prof. Rowan gives a Sinnoh starter in Sandgem Town, and Lucas is your rival.
- Eight Sinnoh Gyms and the Sinnoh League. After the League, the Hall of Origin, Rock Peak Ruins and Iceberg Ruins open.
- Looker follows leads in Veilstone before the League and asks for your help after it.
- After the League, Professor Magnolia brings **Dynamax** to the Fight Area: the **Dynamax Band**, a practice battle with her assistant Hop and an exhibition match against Leon and his Gigantamax Charizard in the Battle Park.

**Battle facilities**
- Hoenn's Battle Frontier, Battle Tents and Trainer Hill; the Trainer Tower on Seven Island.
- **Terastallization** in Johto: Geeta, Top Champion of Paldea, visits the Johto Safari Zone gate to check on the Paldean Pokémon her Academy donated. She gives you the **Tera Orb** and a first battle, and you can meet her again in Blackthorn City and, for a rematch, on Route 26. A researcher at the gate changes a Pokémon's Tera Type for 10 **Tera Shards** (the first 10 are a gift; more at the PWT for BP). The Orb stays charged between battles. Geeta gives you the Tera Blast TM, which is also available from the researcher if you already have the Orb.
- **Wild starter Pokémon.** All nine starter trios are obtainable in the wild. Look in the grass at these locations:
  - **Kanto and Johto:** Routes 26 and 27 respectively. Some starters appear only at night.
  - **Hoenn:** Treecko and Torchic in the northeast Safari Zone expansion, and Mudkip in the southeast.
  - **Sinnoh:** Turtwig and Chimchar on Route 229, and Piplup on Route 230.
  - **Unova:** Snivy, Tepig and Oshawott in the center, east and north areas of Kanto's Safari Zone respectively.
  - **Kalos:** Chespin, Fennekin and Froakie in the northwest, south and north areas of Hoenn's Safari Zone respectively.
  - **Alola:** Rowlet in Berry Forest, Litten on Kindle Road and Popplio on Water Path.
  - **Galar:** Grookey in the Great Marsh during the day, Scorbunny on Route 212 North and Sobble on Route 212 South.
  - **Paldea:** Sprigatito, Fuecoco and Quaxly in the top-left, bottom-middle and top-right areas of Johto's Safari Zone respectively.
- **Egg Moves and Contest training.** The Move Tutor in Fallarbor teaches Egg Moves for a Heart Scale. A Hex Maniac at each Contest Hall in Lilycove and Hearthome can clear a Pokémon's Contest condition and Sheen so it can start over with Pokéblocks.
- **Pokémon World Tournament** (Johto, Route 40): your whole party, six against six at level 50. Kanto, Johto, Hoenn, Sinnoh, Kalos, Galar and Paldea Leaders cups, the Alola Trials Cup (captains, kahuna Olivia, Molayne and Kahili; after Burnet's report), a Champions Cup (now with Leon, Alder and Geeta) and a World Cup with Gym Leaders, Elite Four, Champions, rivals, Palmer and guests from Alola, Galar and Paldea. Three rule sets: **Standard** (Mega Evolution and Z-Moves), **Tactical** (one Mega Evolution, Z-Move, Dynamax or Terastallization per battle) and **Free** (one of each per battle). Opponents follow the same rules.
- **Sinnoh Battle Tower** (Fight Area), with a **Dynamax Challenge** that keeps its own streak.

**Quality of life**
- Press **L** on the map for a quick menu: PC boxes, Auto Run, Infinite Repel and, when a party member can use Fly, Fly.
- The PC has **15 boxes with 30 slots each**. Existing in-game saves open with the first 14 boxes intact and Box 15 empty. Keep a backup of your original save if you plan to use an earlier patch again, as the expanded PC uses a new save format.
- HMs don't need to be taught: a compatible Pokémon can use any HM you own, from the party menu's FIELD MOVES or by walking up to the obstacle.
- In a Pokémon's summary, on the skills page, **R** and **L** switch between stats, IVs and EVs.
- A searchable Pokédex with stats, moves and wild locations is built from the game data by `tools/sfr/se/gen_docs.py` (`docs/se/pokedex.html`).

## Updating your patch in mGBA

1. Save from the game's menu and close the emulator. Keep a backup of the old
   ROM and its `.sav` file.
2. Apply the new BPS patch to a clean Pokémon Emerald (USA/Europe) ROM.
3. Put a copy of the `.sav` in mGBA's save folder. Give it the same base name
   as the new `.gba`: for example, `Super Emerald.gba` and `Super Emerald.sav`.
   If you configured a separate save folder, use that folder.
4. Open the new ROM and choose **Continue** in the game. Use the in-game save
   across versions. Emulator save states restore the memory of the old build.

## Living Dex and PKForge

The PC has 450 slots. PKForge does not list Super Emerald as a supported game. Super Emerald uses custom packed sectors for its 15 boxes, so generic pokeemerald-expansion support should not be used to write to a Super Emerald save. The [save format notes](docs/se/pkforge.md) describe what a dedicated profile would need before Bank transfers can be tested.

## Building

Follow [INSTALL.md](INSTALL.md), then run `make`. The ROM is `pokeemerald.gba`.

The data generators live in `tools/sfr/` (see each script's header).

---

# About `pokeemerald-expansion`

![Gif that shows debugging functionality that is unique to pokeemerald-expansion such as rerolling Trainer ID, Cheat Start, PC from Debug Menu, Debug PC Fill, Pokémon Sprite Visualizer, Debug Warp to Map, and Battle Debug Menu](https://github.com/user-attachments/assets/cf9dfbee-4c6b-4bca-8e0a-07f116ef891c) ![Gif that shows overworld functionality that is unique to pokeemerald-expansion such as indoor running, BW2 style map popups, overworld followers, DNA Splicers, Gen 1 style fishing, OW Item descriptions, Quick Run from Battle, Use Last Ball, Wild Double Battles, and Catch from EXP](https://github.com/user-attachments/assets/383af243-0904-4d41-bced-721492fbc48e) ![Gif that shows off a number of modern Pokémon battle mechanics happening in the pokeemerald-expansion engine: 2 vs 1 battles, modern Pokémon, items, moves, abilities, fully customizable opponents and partners, Trainer Slides, and generational gimmicks](https://github.com/user-attachments/assets/50c576bc-415e-4d66-a38f-ad712f3316be)

<!-- If you want to re-record or change these gifs, here are some notes that I used: https://files.catbox.moe/05001g.md -->

**`pokeemerald-expansion`** is a GBA ROM hack base that equips developers with a comprehensive toolkit for creating Pokémon ROM hacks. **`pokeemerald-expansion`** is built on top of [pret's `pokeemerald`](https://github.com/pret/pokeemerald) decompilation project. **It is not a playable Pokémon game on its own.**

# [Features](FEATURES.md)

**`pokeemerald-expansion`** offers hundreds of features from various [core series Pokémon games](https://bulbapedia.bulbagarden.net/wiki/Core_series), along with popular quality-of-life enhancements designed to streamline development and improve the player experience. A full list of those features can be found in [`FEATURES.md`](FEATURES.md).

# [Credits](CREDITS.md)

 [![](https://img.shields.io/github/all-contributors/rh-hideout/pokeemerald-expansion/upcoming)](CREDITS.md)

If you use **`pokeemerald-expansion`**, please credit **RHH (Rom Hacking Hideout)**. Optionally, include the version number for clarity.

```
Based off RHH's pokeemerald-expansion 1.17.2 https://github.com/rh-hideout/pokeemerald-expansion/
```

Please consider [crediting all contributors](CREDITS.md) involved in the project!

# Choosing `pokeemerald` or **`pokeemerald-expansion`**

- **`pokeemerald-expansion`** supports multiplayer functionality with other games built on **`pokeemerald-expansion`**. It is not compatible with official Pokémon games.
- If compatibility with official games is important, use [`pokeemerald`](https://github.com/pret/pokeemerald). Otherwise, we recommend using **`pokeemerald-expansion`**.
- **`pokeemerald-expansion`** incorporates regular updates from `pokeemerald`, including bug fixes and documentation improvements.

# [Getting Started](INSTALL.md)

❗❗ **Important**: Do not use GitHub's "Download Zip" option as it will not include commit history. This is necessary if you want to update or merge other feature branches.

If you're new to git and GitHub, [Team Aqua's Asset Repo](https://github.com/Pawkkie/Team-Aquas-Asset-Repo/) has a [guide to forking and cloning the repository](https://github.com/Pawkkie/Team-Aquas-Asset-Repo/wiki/The-Basics-of-GitHub). Then you can follow one of the following guides:

## 📥 [Installing **`pokeemerald-expansion`**](INSTALL.md)
## 🏗️ [Building **`pokeemerald-expansion`**](INSTALL.md#Building-pokeemerald-expansion)
## 🚚 [Migrating from **`pokeemerald`**](INSTALL.md#Migrating-from-pokeemerald)
## 🚀 [Updating **`pokeemerald-expansion`**](INSTALL.md#Updating-pokeemerald-expansion)

# [Documentation](https://rh-hideout.github.io/pokeemerald-expansion/)

For detailed documentation, visit the [pokeemerald-expansion documentation page](https://rh-hideout.github.io/pokeemerald-expansion/).

# [Contributions](CONTRIBUTING.md)
If you are looking to [report a bug](CONTRIBUTING.md#Bug-Report), [open a pull request](CONTRIBUTING.md#Pull-Requests), or [request a feature](CONTRIBUTING.md#Feature-Request), our [`CONTRIBUTING.md`](CONTRIBUTING.md) has guides for each.

# [Community](https://discord.gg/6CzjAG6GZk)

[![](https://dcbadge.limes.pink/api/server/6CzjAG6GZk)](https://discord.gg/6CzjAG6GZk)

Our community uses the [ROM Hacking Hideout (RHH) Discord server](https://discord.gg/6CzjAG6GZk) to communicate and organize. Most of our discussions take place there, and we welcome anybody to join us!
