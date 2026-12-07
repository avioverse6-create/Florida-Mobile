#pragma once
#include <cstddef>
#include <string>
struct GameAssetIndex { bool valid=false; std::string error; std::size_t ideFiles=0, iplFiles=0, textInstances=0, binaryIplFiles=0, imgArchives=0, imgEntries=0, objectDefinitions=0, vehicleDefinitions=0, pedDefinitions=0, binaryInstances=0, collisionModels=0, renderWareFiles=0, renderWareGeometries=0, renderWareTextures=0, decodedDffModels=0, decodedDffVertices=0, decodedDffTriangles=0, streamingArchives=0, streamingResources=0; std::string streamingError; };
GameAssetIndex IndexGameDataDirectory(const std::string& gameRoot);
