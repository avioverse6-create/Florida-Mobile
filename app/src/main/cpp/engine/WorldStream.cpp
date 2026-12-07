#include "WorldStream.h"
#include <algorithm>
#include <cmath>
void WorldStream::setCellRadius(int radius) { radius_=std::clamp(radius,1,16); }
void WorldStream::update(float worldX,float worldY) {
 const auto cx=static_cast<int32_t>(std::floor(worldX));
 const auto cy=static_cast<int32_t>(std::floor(worldY));
 cells_.clear();
 cells_.reserve(static_cast<std::size_t>((radius_*2+1)*(radius_*2+1)));
 for(int y=-radius_;y<=radius_;++y) for(int x=-radius_;x<=radius_;++x) cells_.push_back(WorldCell{cx+x,cy+y,false});
}
void WorldStream::clear(){cells_.clear();}
