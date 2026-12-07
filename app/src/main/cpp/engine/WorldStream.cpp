#include "WorldStream.h"
#include <algorithm>
#include <cmath>

uint64_t WorldStream::nextId_=1;
static int32_t cellCoord(float value){return static_cast<int32_t>(std::floor(value/100.0f));}
void WorldStream::setCellRadius(int radius){radius_=std::clamp(radius,1,24);}
void WorldStream::update(float worldX,float worldY){
 centerX_=cellCoord(worldX);centerY_=cellCoord(worldY);cells_.clear();
 cells_.reserve(static_cast<std::size_t>((radius_*2+1)*(radius_*2+1)));
 for(int y=-radius_;y<=radius_;++y)for(int x=-radius_;x<=radius_;++x)cells_.push_back({centerX_+x,centerY_+y,true});
}
uint64_t WorldStream::addObject(const WorldObject& source){
 WorldObject object=source;object.instanceId=nextId_++;objects_.emplace(object.instanceId,object);return object.instanceId;
}
bool WorldStream::removeObject(uint64_t id){return objects_.erase(id)>0;}
bool WorldStream::setObjectEnabled(uint64_t id,bool enabled){auto it=objects_.find(id);if(it==objects_.end())return false;it->second.enabled=enabled;return true;}
bool WorldStream::moveObject(uint64_t id,const float p[3]){auto it=objects_.find(id);if(it==objects_.end()||!p)return false;std::copy(p,p+3,it->second.position);return true;}
const WorldObject* WorldStream::findObject(uint64_t id)const{auto it=objects_.find(id);return it==objects_.end()?nullptr:&it->second;}
std::vector<const WorldObject*> WorldStream::visibleObjects()const{
 std::vector<const WorldObject*> out;
 for(const auto& item:objects_){const auto& o=item.second;if(!o.enabled)continue;
  const int32_t x=cellCoord(o.position[0]),y=cellCoord(o.position[1]);
  if(std::abs(x-centerX_)<=radius_&&std::abs(y-centerY_)<=radius_)out.push_back(&o);
 }
 return out;
}
void WorldStream::clear(){cells_.clear();objects_.clear();}
