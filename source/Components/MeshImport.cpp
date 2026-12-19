#include "MeshComponent.h"
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <iostream>

namespace Cosmo {
namespace Components {
bool Mesh::loadMesh(const std::string &filepath)
{
    clear();

    const auto& filename = filepath;
    bool ret = false;
    Assimp::Importer importer;

    const aiScene* pScene = importer.ReadFile(filename.c_str(),
                                              aiProcess_Triangulate |
                                              aiProcess_GenSmoothNormals |
                                              aiProcess_FlipUVs |
                                              aiProcess_JoinIdenticalVertices);

    if(pScene)
    {
        ret = initFromScene(pScene,filename);
    }
    else
    {
        std::cout << "Error parsing: " << filename << " " << importer.GetErrorString() << std::endl;
    }


    return ret;
}

//------------------------------------------------------------------------------

bool Mesh::initFromScene(const aiScene *pScene,
                         const std::string &filepath)
{
    m_entries.resize(pScene->mNumMeshes);
    m_textures.resize(pScene->mNumMaterials);

    for(unsigned int i = 0; i < m_entries.size();++i)
    {
        const aiMesh* paiMesh = pScene->mMeshes[i];
        initMesh(i,paiMesh);
    }

    return initMaterials(pScene, filepath);
}

//------------------------------------------------------------------------------

void Mesh::initMesh(unsigned int index,
                    const aiMesh *paiMesh)
{
    m_entries[index].materialIndex = paiMesh->mMaterialIndex;

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    const aiVector3D zero(0.0f,0.0f,0.0f);

    for(unsigned int i = 0; i < paiMesh->mNumVertices;++i)
    {
        const aiVector3D* pPos = &(paiMesh->mVertices[i]);
        const aiVector3D* pNormal = paiMesh->mNormals ? &(paiMesh->mNormals[i]) : &zero;
        const aiVector3D* pTexCoord = paiMesh->HasTextureCoords(0) ? &(paiMesh->mTextureCoords[0][i]) : &zero;

        Vertex v;
        v.position = glm::vec3(pPos->x,pPos->y,pPos->z);
        v.texCoords = glm::vec2(pTexCoord->x,pTexCoord->y);
        v.normal = glm::vec3(pNormal->x,pNormal->y,pNormal->z);
        v.color = glm::vec3(1.0f,1.0f,1.0f);

        vertices.push_back(v);
    }

    for(unsigned int i = 0; i < paiMesh->mNumFaces;++i)
    {
        const aiFace& face = paiMesh->mFaces[i];
        indices.push_back(face.mIndices[0]);
        indices.push_back(face.mIndices[1]);
        indices.push_back(face.mIndices[2]);
    }

    std::cout << index << std::endl;
    m_entries[index].init(vertices,indices);
}

//------------------------------------------------------------------------------

bool Mesh::initMaterials(const aiScene *pScene,
                         const std::string &filepath)
{
    return true;
    //            std::string::size_type SlashIndex = filepath.find_last_of("/");
    //            std::string dir;

    //            if (SlashIndex == std::string::npos) {
    //                dir = ".";
    //            }
    //            else if (SlashIndex == 0) {
    //                dir = "/";
    //            }
    //            else {
    //                dir = filepath.substr(0, SlashIndex);
    //            }

    //            bool Ret = true;

    //            for(unsigned int i = 0; i < pScene->mNumMaterials;++i)
    //            {
    //                const aiMaterial* pMaterial = pScene->mMaterials[i];

    //                m_textures[i] = 0;

    //                if(pMaterial->GetTextureCount(aiTextureType_DIFFUSE) > 0)
    //                {
    //                    aiString path;

    //                    if(pMaterial->GetTexture(aiTextureType_DIFFUSE,
    //                                             0,
    //                                             &path,
    //                                             nullptr,
    //                                             nullptr,
    //                                             nullptr,
    //                                             nullptr,
    //                                             nullptr) == AI_SUCCESS)
    //                    {
    //                        std::string fullpath = dir + "/" + path.data;

    ////                        m_textures[i] = new Texture(GL_TEXTURE_2D, fullpath.c_str());
    //                    }
    //                }
    //            }
}

//------------------------------------------------------------------------------

} // namespace Components
} // namespace Cosmo
