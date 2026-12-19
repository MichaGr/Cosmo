#include "MeshComponent.h"


namespace Cosmo
{
namespace Components
{

//------------------------------------------------------------------------------

Mesh::Mesh()
{}

//------------------------------------------------------------------------------

void Mesh::render()
{
    for (unsigned int i = 0 ; i < m_entries.size() ; i++)
    {

        glBindVertexArray(m_entries[i].VAO);
        glEnableVertexAttribArray(0);
        glEnableVertexAttribArray(1);
        glEnableVertexAttribArray(2);
        glEnableVertexAttribArray(3);
//        glBindBuffer(GL_ARRAY_BUFFER, m_entries[i].VB);

//        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_entries[i].IB);

        //                const unsigned int MaterialIndex = m_entries[i].MaterialIndex;

        //                if (MaterialIndex < m_Textures.size() && m_Textures[MaterialIndex]) {
        //                    m_Textures[MaterialIndex]->Bind(GL_TEXTURE0);
        //                }

        glDrawElements(GL_TRIANGLES, m_entries[i].numIndices, GL_UNSIGNED_INT, 0);

        glDisableVertexAttribArray(3);
        glDisableVertexAttribArray(2);
        glDisableVertexAttribArray(1);
        glDisableVertexAttribArray(0);
        glBindVertexArray(0);
    }


}

//------------------------------------------------------------------------------

void Mesh::clear()
{
    m_entries.clear();
    m_textures.clear();
}

//------------------------------------------------------------------------------

Mesh::MeshEntry::MeshEntry()
{
    VAO = 0;
    VB = 0;
    IB = 0;
    numIndices  = 0;
    materialIndex = INVALID_MATERIAL;

}

//------------------------------------------------------------------------------

Mesh::MeshEntry::~MeshEntry()
{
    if(VAO)
    {
        glDeleteVertexArrays(1, &VAO);
    }
    if(VB)
    {
        glDeleteBuffers(1,&VB);
    }
    if(IB)
    {
        glDeleteBuffers(1,&IB);
    }
}

//------------------------------------------------------------------------------

bool Mesh::MeshEntry::init(const std::vector<Vertex> &vertices,
                           const std::vector<unsigned int> &indices)
{
    numIndices = static_cast<unsigned int>(indices.size());

    glGenVertexArrays(1,&VAO);
    glBindVertexArray(VAO);
    glGenBuffers(1, &VB);
    glBindBuffer(GL_ARRAY_BUFFER, VB);
    glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * vertices.size(), &vertices[0], GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), 0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (const GLvoid*)12);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (const GLvoid*)20);
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (const GLvoid*)32);

    glGenBuffers(1, &IB);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IB);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * numIndices, &indices[0], GL_STATIC_DRAW);
    glBindVertexArray(0);

    return true;
}

//------------------------------------------------------------------------------

} //namespace Components
} //namespace Cosmo
