# GTA SA asset import pipeline

No Rockstar game data is bundled. The player selects a local game-data directory; only files they are entitled to use should be imported.

## Implemented

- Read `data/default.dat` and `data/gta.dat`.
- Follow IDE/IPL/IMG references and include core `gta3.img`, `gta_int.img`, `player.img` archives when present.
- Parse IDE object, vehicle and pedestrian definitions as metadata only. This does not spawn NPCs or vehicles.
- Parse text IPL placements.
- Parse binary IPL instance tables from standalone IPL files and IMG entries.
- Parse COL collision records into bounds/geometry metadata.
- Validate RenderWare DFF/TXD chunk structure and count geometries/textures.
- Build an editable runtime object registry with spatial visibility queries.

## Important limitations

The current indexer is a diagnostic/import stage, not a finished renderer. DFF mesh decoding, material assembly, native TXD decompression and GPU upload are not implemented yet. COL records are parsed, but a full collision world and player physics are not implemented. Binary IPL instance records are counted, but not yet converted into live renderable entities. Android folder selection/URI-backed archive access is also pending.

A successful scan is not proof that the entire map can be rendered. The complete San Andreas world requires all referenced IPL/IDE files, model archives, textures and collision data.
