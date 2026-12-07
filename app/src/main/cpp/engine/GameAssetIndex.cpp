#include "GameAssetIndex.h"
#include "../vendor/opensA/ImgV2.h"
#include "../vendor/opensA/TextData.h"
#include "../vendor/opensA/BinaryIpl.h"
#include "../vendor/opensA/ColBounds.h"
#include "../vendor/opensA/RwChunks.h"
#include "RenderWareModel.h"
#include "../vendor/opensA/StreamingWorld.h"
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <unordered_map>
#include <cstdint>
#include <string>
#include <vector>
namespace fs=std::filesystem;
static std::string lower(std::string s){std::transform(s.begin(),s.end(),s.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});return s;}
static fs::path resolvePath(const fs::path& root,std::string rel){std::replace(rel.begin(),rel.end(),'\\','/');return root/fs::path(rel);}
GameAssetIndex IndexGameDataDirectory(const std::string& rootText){
 GameAssetIndex r; const fs::path root(rootText); std::size_t dffDecodeAttempts=0;
 if(!fs::exists(root/"data/default.dat")||!fs::exists(root/"data/gta.dat")){r.error="Missing data/default.dat or data/gta.dat";return r;}
 std::vector<sa::DatDirective> ds;
 if(!sa::LoadGtaDat((root/"data/default.dat").string(),ds)||!sa::LoadGtaDat((root/"data/gta.dat").string(),ds)){r.error="Unable to read GTA DAT files";return r;}
 sa::IdeDb ide; std::vector<fs::path> ipls,imgs;
 for(const auto& d:ds){auto k=lower(d.kind);auto p=resolvePath(root,d.arg);
  if(k=="ide"){if(ide.LoadFile(p.string()))++r.ideFiles;}
  else if(k=="ipl"){if(fs::exists(p))ipls.push_back(p);}
  else if(k=="img"){if(fs::exists(p))imgs.push_back(p);}
 }
 for(const char* rel:{"models/gta3.img","models/gta_int.img","models/player.img"}){
  auto path=root/rel;
  if(fs::exists(path)&&std::find(imgs.begin(),imgs.end(),path)==imgs.end()) imgs.push_back(path);
 }
 r.objectDefinitions=ide.ObjectCount();r.vehicleDefinitions=ide.VehicleCount();r.pedDefinitions=ide.PedCount();
 for(const auto& p:ipls){
  sa::IplText ipl; bool binary=false;
  if(!sa::LoadIplText(p.string(),ipl,binary)) continue;
  ++r.iplFiles;
  if(binary){
   ++r.binaryIplFiles;
   std::ifstream f(p,std::ios::binary);
   std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(f)),{});
   sa::BinaryIpl parsed; const char* err=nullptr;
   if(sa::ParseBinaryIpl(bytes.data(),bytes.size(),parsed,&err)) r.binaryInstances+=parsed.insts.size();
  } else r.textInstances+=ipl.insts.size();
 }
 for(const auto& p:imgs){
  sa::ImgV2 archive; if(!archive.Open(p.string())) continue;
  ++r.imgArchives; r.imgEntries+=archive.Entries().size();
  for(const auto& entry:archive.Entries()){
   auto dot=entry.name.find_last_of('.');
   if(dot==std::string::npos) continue;
   auto ext=lower(entry.name.substr(dot+1));
   if(ext=="ipl"){
    std::vector<uint8_t> bytes;
    if(!archive.Read(entry,bytes)) continue;
    sa::BinaryIpl parsed; const char* err=nullptr;
    if(sa::ParseBinaryIpl(bytes.data(),bytes.size(),parsed,&err)){++r.binaryIplFiles;r.binaryInstances+=parsed.insts.size();}
   } else if(ext=="col"){
    std::vector<uint8_t> bytes;
    if(!archive.Read(entry,bytes)) continue;
    std::unordered_map<std::string,sa::ColModel> models;
    r.collisionModels+=sa::ParseColModels(bytes.data(),bytes.size(),models);
   } else if(ext=="dff" || ext=="txd"){
    // Index every resource cheaply; fully decode only a small sample during import diagnostics.
    ++r.renderWareFiles;
    if(ext=="dff" && dffDecodeAttempts<3){
     ++dffDecodeAttempts;
     std::vector<uint8_t> bytes;
     DecodedDff decoded;
     std::string decodeError;
     if(archive.Read(entry,bytes) && DecodeDff(bytes.data(),bytes.size(),decoded,&decodeError)){
      ++r.decodedDffModels;
      r.decodedDffVertices+=decoded.vertices;
      r.decodedDffTriangles+=decoded.triangles;
     }
    }
   }
  }
 }
 sa::StreamingWorld streamingWorld;
 if(streamingWorld.Build(rootText,&r.streamingError)){
  r.streamingArchives=streamingWorld.archives.size();
  r.streamingResources=static_cast<std::size_t>(streamingWorld.store.CountWithArchiveEntry());
 }
 r.valid=r.ideFiles>0&&r.imgArchives>0;
 if(!r.valid)r.error="No readable IDE definitions or IMG archives found";
 return r;
}
