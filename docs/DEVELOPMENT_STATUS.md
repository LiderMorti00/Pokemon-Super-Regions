# Super Regions — development status

Audit of 19 December 2026, performed on real repository snapshots. No campaign is certified complete or ready for release.

## Verified baseline

| Branch | Revision audited | Status |
| --- | --- | --- |
| master | `f1b9ccf695468cf189cd13ab1e837fe0328c777a` | shared base; synchronization PR #1 outstanding at initial audit |
| desarrollo/super-fire-red | `41c10bad7fa3a59ff42e3a7e5b81cb10eb3426a2` | existing prototype; full production build passed |
| sync/shared-fixes-2026-12-19 | `b31049420c7739ac5d5d88924158b49914717894` | synchronization candidate; full production build passed |

The four external technical reference revisions checked through GitHub (read-only metadata; public availability does not establish asset rights):

- PokemonHnS-Development/pokehns-expansion: `167aa6d537b109bb229c231ddce4616974c4da71`
- pret/pokefirered: `ce6406d8c2eaf46d543c8a2606de0c3cb1951982`
- LiderMorti00/Sinnoh-pokeemerald-expansion: `762efac5eda195c59af3962cb39043c899720dc3`
- pret/pokediamond: `b623abef1b4dfe204ca50aab42447ac00c134290`

SuperEmerald source revision: `99458a7c911fd6b7bbdd5220fff3826874999751`. PR #1 is not equivalent to a complete merge of every source commit: five map/layout/tileset files were intentionally excluded. The branch build does not verify those excluded changes.

## Campaign gates

| Campaign | Evidence | Next gate |
| --- | --- | --- |
| Super Heart & Soul | revised original campaign direction: Johto and Kanto main chapters with optional Sevii, Hoenn and Sinnoh; 10 logical milestones; no playable ROM yet | memory and dependency planning + original campaign vertical slice |
| Super Fire Red | documented prototype, latest production build passed; playthrough beyond its documented scope unverified | resolve inherited event candidates, complete runtime and save regression |
| Super Diamond & Pearl | no dedicated development branch found | wait for the first two campaigns' release gates; original design and budget |

The 1,579 maps in the shared project are not a measure of campaign completion. They include data across all existing areas. No new ROM or campaign can be called finished merely because the build succeeds.

## Audits and tests

- Original `check_project.py`: 0 reported problems on master, synchronization candidate and Fire Red.
- Original control-flow audit: 5,120 unique entry scripts checked on master and synchronization candidate; 5,121 on Fire Red. Each had the same 97 candidates: 82 lock-end, 14 flag-never-set, one reward-lost. A normalized comparison by file, kind and message found no new candidates introduced by these revisions. This is not proof of actual playability; confirm each candidate through code or emulator. YES/NO exhaustive branches and prior space checks can trigger false positives.
- Inventory: 1,579 listed map JSON files; 8,990 object events, 616 coordinate events, 2,697 background events and 4,477 warps. Static map graph only: 3,264 unique directed links, 65 unresolved/dynamic references, 133 weak components, largest 1,384 maps. Do not remove maps based only on this graph: C/native scripts and dynamic warps require independent closure checks.
- Added six synthetic save-ID collision tests, four memory-budget tests and five static map-dependency tests. All fifteen passed locally.
- Fixed the Dowsing regression test fixture: the runtime now expects the full `BgEvent.hiddenItemFlag`, rather than the removed relative `hiddenItemId`. The first engine-suite attempt could not compile because of this obsolete member. A corrected targeted engine suite on the synchronization candidate (using test/test*.c, test/se_*.c and test/battle/se_*.c) passed in the bundled mGBA runner: 149 total, 140 passed, 9 expected failures, 0 unexpected failures; Dowsing regression passed. The full Fire Red test run is not yet certified.
- Added standalone `make check-se` that does not invoke ARM or asset-generation tools. It reports 0 problems in both development worktrees.
- Restored omitted documentation links to satisfy the documentation checker. CI now has static checks and a supported edition build step; hosted CI execution is unverified.
- A complete emulator playthrough and save compatibility test remain pending.

## Production build and memory budget

ARM GCC 14.2.1, separate worktrees, existing source; no release ROM distributed.

| Build | ROM used | ROM free | EWRAM free | IWRAM free |
| --- | ---: | ---: | ---: | ---: |
| `make REGIONS_EDITION=super-fire-red -j7 -O all` | 33,482,764 B | 71,668 B | 22,512 B | 4,496 B |
| `make -j3 -O all` (sync candidate) | 33,465,140 B | 89,292 B | 22,516 B | 4,496 B |

Both builds are **below** the proposed 256 KiB free-ROM warning threshold; this is a planning threshold, not a GBA hardware requirement. Do not append a substantial campaign to the monolithic image. Partition per-edition assets/maps/scripts using measured static and dynamic dependency closure; never delete all apparently unreachable content. Measure each change in both production and test builds.

## Reproduce the portable checks

```sh
python3 -m unittest discover -s tools/sfr/se/tests -v
python3 -m unittest discover -s tools/regions/tests -v
make check-se
python3 tools/sfr/se/audit_scripts.py --json /tmp/regions-event-audit.json
python3 tools/regions/audit_map_dependencies.py
python3 tools/regions/memory_budget.py path/to/build.log
python3 .github/docs_validate/inclusive_summary.py
```

The Python checks only address their stated models; neither successful static results nor the graph validate a real game path. Keep this document current when new source, build, emulator or integration evidence is available.

## Follow-up validation and integration

- Synchronization PR #1 was merged after local production build, static audits, documentation and targeted shared tests. Merge commit: `0f2ea71f3ade04e53ebbd3c2a1ccac993601ecd8`.
- The same targeted 149-test suite also ran in the Super Fire Red edition: 140 passed, 9 expected failures, 0 unexpected failures. Its full unfiltered suite and playthrough remain unverified.
- The original Heart & Soul campaign has a dedicated branch `desarrollo/super-heart-soul`; the previous 16-event draft is superseded by a 10-milestone regional design with nine manifest tests. It has no new playable ROM yet. The next implementation gate is memory/dependency optimization preserving all five accessible regions and a playable vertical slice.

## Updated Heart & Soul design direction

The owner confirmed retaining the existing Super Emerald visual base and authorized project maps, with Johto/Kanto as the main original campaign and Sevii, Hoenn and Sinnoh as optional subsequent destinations. The Puerto Bruma draft has been superseded. Three optional travel branches in the new design graph do not require one another. Narrative details and runtime travel gates remain pending.

## Heart & Soul: primer bloque de implementación (20 December 2026)

A dedicated `REGIONS_EDITION=super-heart-soul` binary now builds successfully in a local worktree based on the campaign branch (BHSE, separate object directory); full wiring is not published. New game starts at the existing New Bark lab with a saved one-time starter selection and an original field-survey premise; three starters, basic gear and Pokédex are available. An isolated generator rebalances the first land routes and 13 trainer teams, retaining shared IDs and source data. No map/layout/graphics files changed.

- Final local build: 33,466,132 B ROM used / 88,300 B free; 22,516 B EWRAM and 4,496 B IWRAM free.
- 27 regional static/design tests, 6 campaign-ID tests, `make check-se` all pass.
- Not emulator-playtested. The initial lab sequence and first badge are not certified; shared post-story states and higher-level later encounters still need adaptation. No optional region travel gates, Mega event or main campaign completion yet.
- Full Fire Red development suite result subsequently observed: 5,797 passed, 9 expected failures, 18 known failures, 393 TODO and 1 unexpected failure (SaveBlock3 size expects 1600, got 1544). Do not alter the save-layout assertion until its intended layout and compatibility are investigated. This is separate from the targeted suite already reported above.

Published scope: standalone original event module, balance generator and its independent tests, plus these design/status notes. The remote branch does not yet expose the new build target or run the event module.

## Heart & Soul: second local implementation block

- Local mGBA/libretro gameplay: new-game arrival at the lab, all three level-5
  starter choices, cancellation, exit to New Bark, level-3 encounter and
  successful capture, battery save and reload preserving the party. An older
  prototype save was verified after the national-dex migration (Totodile,
  national seen/owned 1/1). The old title graphics remain provisional.
- Original intro text and optional post-first-badge field report; balance
  overlay now covers 15 land encounter maps and 36 trainer teams including
  the route toward the second gym. Full first/second-badge playthrough and
  the actual field-report reward are not yet runtime-validated.
- Final local build: 33,466,932 B ROM used / 87,500 B available; 31 regional
  tests, 6 ID tests, check-se zero issues. The low ROM headroom warning remains.
- Published scope remains original standalone modules and independent tests;
  full integration is local only. Do not equate this commit with a complete
  playable remote edition.
