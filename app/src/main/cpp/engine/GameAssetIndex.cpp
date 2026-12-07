#include "GameAssetIndex.h"
#include "../vendor/opensA/ImgV2.h"
#include "../vendor/opensA/TextData.h"
#include "../vendor/opensA/BinaryIpl.h"
#include "../vendor/opensA/ColBounds.h"
#include "../vendor/opensA/RwChunks.h"
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <string>
#include <vector>
namespace fs=std::filesystem;
static std::string lower(std::string s){std::transform(s.begin(),s.end(),s.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});return s;}
static fs::path resolvePath(const fs::path& root,std::string rel){std::replace(rel.begin(),rel.end(),'\\','/');return root/fs::path(rel);}
GameAssetIndex IndexGameDataDirectory(const std::string& rootText){
 GameAssetIndex r; const fs::path root(rootText);
 if(!fs::exists(root/"data/default.dat")||!fs::exists(root/"data/gta.dat")){r.error="Missing data/default.dat or data/gta.dat";return r;}
 std::vector<sa::DatDirective> ds;
 if(!sa::LoadGtaDat((root/"data/default.dat").string(),ds)||!sa::LoadGtaDat((root/"data/gta.dat").string(),ds)){r.error="Unable to read GTA DAT files";return r;}
 sa::IdeDb ide; std::vector<fs::path> ipls,imgs;
 for(const auto& d:ds){auto k=lower(d.kind);auto p=resolvePath(root,d.arg);
  if(k=="ide"){if(ide.LoadFile(p.string()))++r.ideFiles;}
  else if(k=="ipl"){if(fs::exists(p))ipls.push_back(p);}
  else if(k=="img"){if(fs::exists(p))imgs.push_back(p);}
 }
 r.objectDefinitions=ide.ObjectCount();r.vehicleDefinitions=ide.VehicleCount();r.pedDefinitions=ide.PedCount();
 for(const auto& p:ipls){sa::IplText ipl;bool binary=false;if(!sa::LoadIplText(p.string(),ipl,binary))continue;++r.iplFiles;if(binary)++r.binaryIplFiles;else r.textInstances+=ipl.insts.size();}
 for(const auto& p:imgs){sa::ImgV2 a;if(a.Open(p.string())){++r.imgArchives;r.imgEntries+=a.Entries().size();}}
 for(const char* rel:{"models/gta3.img","models/gta_int.img","models/player.img"}){auto p=root/rel;if(!fs::exists(p))continue;bool seen=std::any_of(imgs.begin(),imgs.end(),[&](const fs::path& x){return x==p;});if(seen)continue;sa::ImgV2 a;if(a.Open(p.string())){++r.imgArchives;r.imgEntries+=a.Entries().size();}}
 r.valid=r.ideFiles>0&&r.imgArchives>0;if(!r.valid)r.error="No readable IDE definitions or IMG archives found";return r;
}
