# GTA SA asset import pipeline

This repository does not ship Rockstar game data. Supply game files you are entitled to use; do not publish proprietary archives here.

## Implemented stage

GameAssetIndex validates data/default.dat and data/gta.dat, follows IDE/IPL/IMG directives, reads IDE object/vehicle/ped definitions, counts text IPL instances, identifies binary IPLs, and indexes IMG v2 entries. Parser sources derive from the MIT-licensed openSA sa_port data parser. See vendor/opensA/UPSTREAM.md.

## Not implemented yet

This index does not render the world. Binary IPL decoding, DFF/TXD decoding, COL collision loading, LOD selection, spatial streaming, Android document-provider access and GPU upload remain future stages. A successful index does not prove that every map sector renders correctly.
