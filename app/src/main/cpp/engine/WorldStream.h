#pragma once
#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <vector>

struct WorldCell { int32_t x=0, y=0; bool loaded=false; };
struct WorldObject {
    uint64_t instanceId=0;
    int32_t modelId=0;
    float position[3]={};
    float rotation[4]={0,0,0,1};
    int32_t lodIndex=-1;
    uint32_t flags=0;
    bool enabled=true;
};

// World-object registry only: deliberately no NPC, pedestrian population or vehicle spawning.
class WorldStream {
public:
    void setCellRadius(int radius);
    void update(float worldX,float worldY);
    uint64_t addObject(const WorldObject& object);
    bool removeObject(uint64_t instanceId);
    bool setObjectEnabled(uint64_t instanceId,bool enabled);
    bool moveObject(uint64_t instanceId,const float position[3]);
    const WorldObject* findObject(uint64_t instanceId) const;
    std::vector<const WorldObject*> visibleObjects() const;
    void clear();
    const std::vector<WorldCell>& cells() const noexcept { return cells_; }
    std::size_t objectCount() const noexcept { return objects_.size(); }
private:
    static constexpr float kCellSize=100.0f;
    static uint64_t nextId_;
    int radius_=3;
    int32_t centerX_=0,centerY_=0;
    std::vector<WorldCell> cells_;
    std::unordered_map<uint64_t,WorldObject> objects_;
};
