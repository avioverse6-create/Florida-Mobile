#include "RenderWareModel.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <mutex>
#include <rw.h>

namespace {
std::mutex g_rwMutex;
bool g_rwReady=false;

void SetError(std::string* error,const char* message){if(error)*error=message?message:"RenderWare decode failed";}

RenderVertex MakeVertex(const rw::Geometry* geometry,const rw::MorphTarget& morph,uint16_t index,const rw::Matrix* transform,const rw::RGBA& materialColor){
    RenderVertex out{};
    const rw::V3d& p=morph.vertices[index];
    rw::V3d world=p;
    if(transform) rw::V3d::transformPoints(&world,&p,1,transform);
    out.position[0]=world.x;out.position[1]=world.y;out.position[2]=world.z;
    if(morph.normals){
        rw::V3d n=morph.normals[index];
        if(transform) rw::V3d::transformVectors(&n,&n,1,transform);
        const float length=std::sqrt(n.x*n.x+n.y*n.y+n.z*n.z);
        if(length>0.00001f){n.x/=length;n.y/=length;n.z/=length;}
        out.normal[0]=n.x;out.normal[1]=n.y;out.normal[2]=n.z;
    }
    if(geometry->numTexCoordSets>0&&geometry->texCoords[0]){
        out.uv[0]=geometry->texCoords[0][index].u;
        out.uv[1]=geometry->texCoords[0][index].v;
    }
    out.color[0]=materialColor.red/255.f;
    out.color[1]=materialColor.green/255.f;
    out.color[2]=materialColor.blue/255.f;
    out.color[3]=materialColor.alpha/255.f;
    if(geometry->colors){
        const rw::RGBA& prelight=geometry->colors[index];
        out.color[0]*=prelight.red/255.f;
        out.color[1]*=prelight.green/255.f;
        out.color[2]*=prelight.blue/255.f;
        out.color[3]*=prelight.alpha/255.f;
    }
    return out;
}
}

bool InitializeRenderWare(std::string* error){
    std::lock_guard<std::mutex> lock(g_rwMutex);
    if(g_rwReady)return true;
    if(!rw::Engine::init()){SetError(error,"librw Engine::init failed");return false;}
    rw::registerHAnimPlugin();
    rw::registerMatFXPlugin();
    rw::registerSkinPlugin();
    if(!rw::Engine::open(nullptr)){SetError(error,"librw Engine::open failed");rw::Engine::term();return false;}
    if(!rw::Engine::start()){SetError(error,"librw Engine::start failed");rw::Engine::close();rw::Engine::term();return false;}
    g_rwReady=true;
    return true;
}

bool DecodeDff(const uint8_t* bytes,std::size_t size,DecodedDff& output,std::string* error){
    output=DecodedDff{};
    if(!bytes||size<12||size>0xffffffffu){SetError(error,"DFF buffer size is invalid");return false;}
    std::lock_guard<std::mutex> lock(g_rwMutex);
    if(!g_rwReady){SetError(error,"RenderWare runtime is not initialized");return false;}
    rw::StreamMemory stream;
    stream.open(const_cast<uint8_t*>(bytes),static_cast<rw::uint32>(size));
    rw::uint32 chunkLength=0,version=0;
    if(!rw::findChunk(&stream,rw::ID_CLUMP,&chunkLength,&version)){
        stream.close();SetError(error,"DFF has no RenderWare clump chunk");return false;
    }
    rw::Clump* clump=rw::Clump::streamRead(&stream);
    stream.close();
    if(!clump){SetError(error,"librw could not decode DFF clump");return false;}
    rw::Frame::syncDirty();
    rw::FORLIST(link,clump->atomics){
        rw::Atomic* atomic=rw::Atomic::fromClump(link);
        if(!atomic||!atomic->geometry)continue;
        ++output.atomics;
        rw::Geometry* geometry=atomic->geometry;
        if(geometry->numMorphTargets<1||!geometry->morphTargets||!geometry->morphTargets[0].vertices||!geometry->triangles)continue;
        rw::MorphTarget& morph=geometry->morphTargets[0];
        rw::Matrix* transform=atomic->getFrame()?atomic->getFrame()->getLTM():nullptr;
        const int materialCount=std::max(geometry->matList.numMaterials,0);
        std::vector<RenderMeshPart> parts(static_cast<std::size_t>(materialCount));
        for(int m=0;m<materialCount;++m){
            rw::Material* material=geometry->matList.materials?geometry->matList.materials[m]:nullptr;
            if(material){
                const rw::RGBA& color=material->color;
                parts[m].material.color[0]=color.red/255.f;
                parts[m].material.color[1]=color.green/255.f;
                parts[m].material.color[2]=color.blue/255.f;
                parts[m].material.color[3]=color.alpha/255.f;
                if(material->texture)parts[m].material.textureName.assign(material->texture->name,strnlen(material->texture->name,sizeof(material->texture->name)));
            }
        }
        for(int t=0;t<geometry->numTriangles;++t){
            const rw::Triangle& tri=geometry->triangles[t];
            const std::size_t mat=tri.matId<parts.size()?tri.matId:0;
            if(parts.empty())parts.emplace_back();
            RenderMeshPart& part=parts[mat];
            rw::RGBA materialColor=rw::makeRGBA(255,255,255,255);
            if(geometry->matList.materials&&mat<static_cast<std::size_t>(geometry->matList.numMaterials)&&geometry->matList.materials[mat])
                materialColor=geometry->matList.materials[mat]->color;
            if(tri.v[0]>=geometry->numVertices||tri.v[1]>=geometry->numVertices||tri.v[2]>=geometry->numVertices)continue;
            for(int corner=0;corner<3;++corner){
                const uint16_t index=tri.v[corner];
                part.indices.push_back(static_cast<uint32_t>(part.vertices.size()));
                part.vertices.push_back(MakeVertex(geometry,morph,index,transform,materialColor));
            }
            ++output.triangles;
        }
        for(auto& part:parts){
            if(!part.indices.empty()){
                output.vertices+=part.vertices.size();
                output.parts.push_back(std::move(part));
            }
        }
    }
    clump->destroy();
    if(output.parts.empty()){SetError(error,"DFF decoded but contains no CPU-readable triangle geometry");return false;}
    return true;
}
