#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

struct RenderVertex {
    float position[3]{};
    float normal[3]{};
    float uv[2]{};
    float color[4]{1.f,1.f,1.f,1.f};
};
struct RenderMaterial {
    std::string textureName;
    float color[4]{1.f,1.f,1.f,1.f};
};
struct RenderMeshPart {
    RenderMaterial material;
    std::vector<RenderVertex> vertices;
    std::vector<uint32_t> indices;
};
struct DecodedDff {
    std::vector<RenderMeshPart> parts;
    std::size_t atomics=0;
    std::size_t vertices=0;
    std::size_t triangles=0;
};

// Initializes the headless RenderWare reader once. Returns false if librw cannot initialize.
bool InitializeRenderWare(std::string* error=nullptr);

// Decodes a RenderWare DFF clump into CPU-side mesh parts. GPU upload and draw submission
// are intentionally owned by the Android OpenGL ES renderer.
bool DecodeDff(const uint8_t* bytes,std::size_t size,DecodedDff& output,std::string* error=nullptr);
