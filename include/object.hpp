/* OBJECT (Header) - Ethan Jones - object
 * DESCRIPTION:
 *
 * DEPENDENCIES:
 */

/*======== GUARDS ===========================================================*/
// These are generated on file creation.  Don't change them.
#ifndef OBJECT_H
#define OBJECT_H
/*===========================================================================*/

/*======== HEADERS ==========================================================*/
#include <GL/glew.h>

#include <functional>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <memory>
#include <stack>
#include <stdexcept>
#include <string>
#include <vector>

#include "color.h"
#include "entity.hpp"
#include "light.hpp"
#include "shader.hpp"
#include "texture.hpp"
/*===========================================================================*/

/*======== EXCEPTION: BAD OBJECT ============================================*/
// Throws an error when an object is wrong. I like the more visceral crashing,
// okay?
class bad_object : public std::runtime_error {
   public:
    explicit bad_object(const std::string& message) : std::runtime_error(message) {};
};
/*===========================================================================*/

#define numVAOs 1
#define numVBOs
/*======== OBJECT ===========================================================*/
// In proper implementation, Object will be a virtual class that other classes
// inherit from. But this requires a better sense of how Scenes and such will
// be handled here. Essentially, I am building this into an engine of sorts.
class Object : public Entity {
    /*-------- MEMBER VARIABLES ---------------------------------------------*/
   private:
    // TODO: Replace with Model*.
    std::vector<float> vertices;
    std::vector<float> normals;
    std::vector<float> texCoords;

   public:
    int numVertices = 0;  // TODO: Replace with functionality in Model
    float shininess;      //!< The shininess of the object in GL.

    // The intent of splitting these is so subclasses can have their own
    // vao and vbo entries, which will be important when it comes to
    // shaders.
    GLuint vao = 0;  //!< Points to the VAO for this specific object.

    GLuint vboVertex = 0;    //!< Points to the Vertex VBO for this object
    GLuint vboNormal = 0;    //!< Points to the Normal VBO for this object
    GLuint vboTexCoord = 0;  //!< Points to the Texture Coordinate VBO for this object

    const LitShader* shader = nullptr;  //!< Points to the shader this object is using.

    GLuint textureID = 0;
    std::shared_ptr<Texture> tex;       //!< The texture this `Object` is using.
    glm::vec3 color{1.0f, 1.0f, 1.0f};  //!< The color of this `Object`
    /*-----------------------------------------------------------------------*/

    /*-------- MEMBER FUNCTIONS ---------------------------------------------*/
   private:
    bool loadOBJ(const std::string& path); //TODO: Move into the Model class
    void setupBuffers();

   public:
    explicit Object(const std::string& name, const std::string& objPath, const LitShader* in_shader);
    explicit Object(const std::string& name, const std::string& objPath,
                    const LitShader* in_shader, const std::string& tex_path);
    explicit Object(const std::string& name, const std::string& objPath,
                    const LitShader* in_shader, const std::shared_ptr<Texture> in_tex);

    Object(const std::string& objPath, const LitShader* in_shader) : Object("unnamed Object", objPath, in_shader) {};
    Object(const std::string& objPath, const LitShader* in_shader, const std::string& tex_path) : Object("unnamed Object", objPath, in_shader, tex_path) {};
    Object(const std::string& objPath,
           const LitShader* in_shader, const std::shared_ptr<Texture> in_tex) : Object("unnamed Object", objPath, in_shader, in_tex) {};

    virtual ~Object();
    void cleanup();

    void draw(double currentTime, const glm::mat4& view, const glm::mat4& projection, const PointLight& light, const glm::mat4& = glm::mat4{1.0f}) const override;
    virtual void logic(double currentTime, double frameDelta) override {};

    void setColor(const glm::vec3& c);
    void setColor(const float r, const float g, const float b);
    void setShininess(float);

    Object(const Object&) = delete;
    Object& operator=(const Object&) = delete;
};
/*===========================================================================*/
#endif
