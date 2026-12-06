/*======== HEADERS ==========================================================*/
#include "model.hpp"

#include <GL/glew.h>
#include <string>
#include <vector>
#include <stdexcept>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

#include "log.h"

#define TINYOBJLOADER_IMPLEMENTATION
#define TINYOBJLOADER_DISABLE_FAST_FLOAT
#include "tiny_obj_loader.h"
/*===========================================================================*/

/*======== MODEL: CONSTRUCTOR ===============================================*/
// This is mostly unmodified from the LoadObj function.
Model::Model(const std::string& name, const std::string& path): name(name), path(path) {
    static_assert(sizeof(name) > 1, "Name must not be empty");


}
/*===========================================================================*/

/*======== MODEL: DESTRUCTOR ================================================*/
Model::~Model(){
    glDeleteBuffers(1, &_vboVert);
    glDeleteBuffers(1, &_vboNorm);
    glDeleteBuffers(1, &_vboTexCoord);

    glDeleteVertexArrays(1, &_vao);
}
/*===========================================================================*/

/*======== MODEL: DRAW ======================================================*/
void Model::drawModel() const{
    glBindVertexArray(_vao);
    glDrawArrays(GL_TRIANGLES, 0, _size);
    glBindVertexArray(0);
}
/*===========================================================================*/

/*======== MODEL: LOAD OBJECT ===============================================*/
void Model::_load(){
    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;
    std::string warn, err;

    bool ok = tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, path.c_str());
    if (!warn.empty())
        std::cout << "WARN: " << warn << "\n";
    if (!err.empty())
        std::cerr << "ERR: " << err << "\n";
    if (!ok)
        throw std::runtime_error("Could not load model '" + name +"' ("+path+")!");

    _verts.clear();
    _norms.clear();
    _texCoords.clear();

    for (const auto& shape : shapes) {
        size_t index_offset = 0;
        for (size_t f = 0; f < shape.mesh.num_face_vertices.size(); f++) {
            int fv = shape.mesh.num_face_vertices[f];

            for (size_t v = 0; v < fv; v++) {
                tinyobj::index_t idx = shape.mesh.indices[index_offset + v];

                _verts.push_back(attrib.vertices[3 * idx.vertex_index + 0]);
                _verts.push_back(attrib.vertices[3 * idx.vertex_index + 1]);
                _verts.push_back(attrib.vertices[3 * idx.vertex_index + 2]);

                if (idx.normal_index >= 0) {
                    _norms.push_back(attrib.normals[3 * idx.normal_index + 0]);
                    _norms.push_back(attrib.normals[3 * idx.normal_index + 1]);
                    _norms.push_back(attrib.normals[3 * idx.normal_index + 2]);
                } else {
                    _norms.push_back(0.0f);
                    _norms.push_back(0.0f);
                    _norms.push_back(1.0f);
                }

                if (idx.texcoord_index >= 0) {
                    _texCoords.push_back(attrib.texcoords[2 * idx.texcoord_index + 0]);
                    _texCoords.push_back(attrib.texcoords[2 * idx.texcoord_index + 1]);
                } else {
                    _texCoords.push_back(0.0f);
                    _texCoords.push_back(0.0f);
                }
            }
            index_offset += fv;
        }
    }

    _size = static_cast<int>(_verts.size() / 3);
}
/*===========================================================================*/

/*======== MODEL: BIND TO GL ================================================*/
void Model::_bind() {
    // glGenVertexArrays(numVAOs, VAO);
    glGenVertexArrays(1, &_vao);

    glGenBuffers(1, &_vboVert);
    glGenBuffers(1, &_vboNorm);
    glGenBuffers(1, &_vboTexCoord);

    glBindVertexArray(_vao);

    // Position → location 0
    glBindBuffer(GL_ARRAY_BUFFER, _vboVert);
    glBufferData(GL_ARRAY_BUFFER,
                 _verts.size() * sizeof(float),
                 _verts.data(),
                 GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Normal → location 1
    glBindBuffer(GL_ARRAY_BUFFER, _vboNorm);
    glBufferData(GL_ARRAY_BUFFER,
                 _norms.size() * sizeof(float),
                 _norms.data(),
                 GL_STATIC_DRAW);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);

    // TexCoord → location 2
    glBindBuffer(GL_ARRAY_BUFFER, _vboTexCoord);
    glBufferData(GL_ARRAY_BUFFER,
                 _texCoords.size() * sizeof(float),
                 _texCoords.data(),
                 GL_STATIC_DRAW);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}
/*===========================================================================*/

/*======== MODEL: COMPARISON OPERATORS ======================================*/
bool Model::operator==(Model& that) const {
    return name == that.name;
}

bool Model::operator!=(Model& that) const {
    return name != that.name;
}

bool Model::operator>(Model& that) const {
    return name > that.name;
}

bool Model::operator<(Model& that) const {
    return name < that.name;
}

bool Model::operator<=(Model& that) const {
    return name <= that.name;
}

bool Model::operator>=(Model& that) const {
    return name >= that.name;
}
/*===========================================================================*/
