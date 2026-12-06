#pragma once

/*======== HEADERS ==========================================================*/
#include <GL/glew.h>

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <stdexcept>
#include <string>
#include <vector>
/*===========================================================================*/

/*======== MODEL ============================================================*/
/// @brief Represents a shared 3D model loaded into memory from a file
class Model {
    /*-------- MEMBER VARIABLES ---------------------------------------------*/
   private:
    size_t _size;  //!< The number of vertices in this model.

    GLuint _vao = 0;  //!< Points to the VAO for this specific object.

    GLuint _vboVert = 0;      //!< Points to the Vertex VBO for this object
    GLuint _vboNorm = 0;      //!< Points to the Normal VBO for this object
    GLuint _vboTexCoord = 0;  //!< Points to the Texture Coordinate VBO for this object

    std::vector<float> _verts;      //!< The Vertices of this `Model`
    std::vector<float> _norms;      //!< The Normals of this `Model`
    std::vector<float> _texCoords;  //!< The Texture Coordinates of this `Model`

   public:
    const std::string name;  //!< The name of this `Model`
    const std::string path;  //!< The path to the .obj file this model holds
    /*-----------------------------------------------------------------------*/

    /*-------- MEMBER FUNCTIONS ---------------------------------------------*/
   private:
    /// @brief Loads the model
    void _load();

    /// @brief Binds the model to GL
    void _bind();

   public:
    /// @brief Creates a `Model` object with a loaded model
    /// @param name The short name of this model. Must not be empty.
    /// @param path The path to a .obj file to load.
    /// @throws `runtime_error` when the file cannot loaded.
    Model(const std::string& name, const std::string& path);
    ~Model();

    /// @brief Instructs GL to draw this model.
    /// @important Make sure you have provided your shader and matrix
    /// parameters before drawing.
    void drawModel() const;
    /*-----------------------------------------------------------------------*/

    /*-------- COMPARISON OVERLOADS -----------------------------------------*/
    bool operator==(Model&) const;
    bool operator<(Model&) const;
    bool operator>(Model&) const;
    bool operator<=(Model&) const;
    bool operator>=(Model&) const;
    bool operator!=(Model&) const;
    /*-----------------------------------------------------------------------*/

    /*-------- DISABLE COPYING ----------------------------------------------*/
    Model(const Model&) = delete;
    Model& operator=(const Model&) = delete;
    /*-----------------------------------------------------------------------*/
};
/*===========================================================================*/
