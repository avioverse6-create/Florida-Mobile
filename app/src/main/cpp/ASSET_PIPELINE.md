# GTA SA asset import pipeline

No Rockstar game data is bundled. The player selects a local game-data directory; only files they are entitled to use should be imported.

## Implemented

- Android folder selection through the Storage Access Framework.
- Copy selected `data/` and `models/` directories into app-scoped storage.
- Read `data/default.dat` and `data/gta.dat`.
- Follow IDE/IPL/IMG references and include core model archives.
- Parse IDE object, vehicle and pedestrian definitions as metadata only. This does not spawn NPCs or vehicles.
- Parse text IPL placements and binary IPL instance tables from standalone files and IMG entries.
- Parse COL collision records into collision metadata.
- Build an openSA streaming directory over IMG archives and map resource names to streaming IDs.
- Include RenderWare chunk inspection utilities.
- Integrate pinned MIT-licensed librw in headless mode and expose CPU-side DFF clump/triangle extraction for CPU-readable geometry. The import diagnostic attempts a small sample of DFF models rather than decoding every model.
- Build an editable runtime object registry with spatial visibility queries.

## Important limitations

The current app is not yet a playable renderer. The DFF decoder does not yet cover every native platform geometry format, and extracted CPU mesh data is not yet uploaded to OpenGL ES or drawn. TXD native texture decoding, GPU texture upload, and material binding are not implemented. Binary IPL instances are parsed/countable, but not yet transformed into all live renderable entities. COL records are parsed, but a full collision world and player physics are not implemented.

The import process copies the full selected `data/` and `models/` directories and may need several gigabytes of free device storage. It does not import audio or unrelated game folders.

A successful scan is not proof that the entire map can be rendered. The complete San Andreas world requires all referenced IPL/IDE files, model archives, textures and collision data.
