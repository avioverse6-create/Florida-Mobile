#pragma once
#include <cstdint>
#include <vector>
struct WorldCell { int32_t x=0; int32_t y=0; bool loaded=false; };
class WorldStream {
public:
 void setCellRadius(int radius);
 void update(float worldX, float worldY);
 void clear();
 const std::vector<WorldCell>& cells() const noexcept { return cells_; }
private:
 int radius_=2;
 std::vector<WorldCell> cells_;
};
