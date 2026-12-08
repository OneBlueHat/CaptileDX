/* SHADER (Header) - Ethan Jones - shader
 * DESCRIPTION:
 *
 * DEPENDENCIES:
 */

/*======== GUARDS ===========================================================*/
// These are generated on file creation.  Don't change them.
#ifndef SHADER_H
#define SHADER_H
/*===========================================================================*/

/*======== HEADERS ==========================================================*/
#include <GL/glew.h>

#include <glm/glm.hpp>  // Basic include for GLM
#include <memory>
/*===========================================================================*/

/*======== LOCATIONS ========================================================*/
#define FLAT_V "shaders/flat.vert"
#define FLAT_F "shaders/flat.frag"

#define GOURAUD_V "shaders/gouraud.vert"
#define GOURAUD_F "shaders/gouraud.frag"

#define PHONG_V "shaders/phong.vert"
#define PHONG_F "shaders/phong.frag"

#define TEXTURED_V "shaders/textured.vert"
#define TEXTURED_F "shaders/textured.frag"
/*===========================================================================*/

class PointLight;

#define CAMERA_BINDING_POINT 0
#define LIGHT_BINDING_POINT 1

extern GLuint _lightIdx;
extern GLuint _camIdx;

void sendLight(const PointLight& l, const glm::mat4& v);
void sendCam(const glm::mat4& proj, const glm::mat4& v);

/*======== SHADER ===========================================================*/
class Shader {
   protected:
    /*-------- MEMBER VARIABLES ---------------------------------------------*/
    GLint _camIdx;

    GLint _mLoc;  //!< The internal ID of the Projection Matrix uniform

    GLuint _vProgLoc;   //!< The internal ID of the Vertex Shader program
    GLuint _fProgLoc;   //!< The internal ID of the Fragment Shader program
    GLuint _vfProgLoc;  //!< The internal ID of the compiled Shader
    /*-----------------------------------------------------------------------*/

    Shader(const char* vertPath, const char* fragPath);

   public:
    /*-------- MEMBER FUNCTION PROTOTYPES -----------------------------------*/
    ~Shader();

    GLint mLoc() const;
    GLuint progLoc() const;

    void sendM(const glm::mat4&) const;

    /// @brief Tells OpenGL to switch to this shader, and passes basic camera
    /// and screen info
    /// @param proj The Projection Matrix to give to OpenGL
    /// @param v The View Matrix to give to OpenGL
    virtual void use(const glm::mat4& proj, const glm::mat4& v) const = 0;

    // Disable copy constructor/assignment to prevent double-freeing GPU handles
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    /*-----------------------------------------------------------------------*/
};
/*===========================================================================*/

/*======== SOLID SHADER =====================================================*/
class SolidShader : public Shader {
   public:
    SolidShader();

    void use(const glm::mat4& proj, const glm::mat4& v) const override;

    SolidShader(const SolidShader&) = delete;
    SolidShader& operator=(const SolidShader&) = delete;
};
/*===========================================================================*/

/*======== LIT SHADER =======================================================*/
/// @brief A shader that accepts light and texture as parameters.
class LitShader : public Shader {
   protected:
    /*-------- MEMBER VARIABLES ---------------------------------------------*/
    GLint _shineLoc;   //!< The internal ID of the Object Shininess uniform
    GLint _colLoc;     //!< The internal ID of the Object Color uniform
    GLint _useTexLoc;  //!< The internal ID of the uniform telling GL what texture to use
    GLint _texLoc;     //!< The internal ID of the Texture Coordinates buffer object
    /*=======================================================================*/

   public:
    /*-------- MEMBER FUNCTIONS ---------------------------------------------*/
    LitShader(const char* vertPath, const char* fragPath);

    /// @brief Tells OpenGL to switch to this shader, and passes basic camera
    /// and screen info
    /// @param proj The Projection Matrix to give to OpenGL
    /// @param v The View Matrix to give to OpenGL
    void use(const glm::mat4& proj, const glm::mat4& v) const override = 0;

    void sendTex(GLuint texID) const;
    void sendCol(const glm::vec3&) const;
    

    void sendShine(const float) const;
    /*-----------------------------------------------------------------------*/

    /*-------- DISABLE COPY AND ASSIGNMENT CONSTRUCTORS ---------------------*/
    LitShader(const LitShader&) = delete;
    LitShader& operator=(const LitShader&) = delete;
    /*-----------------------------------------------------------------------*/
};
/*===========================================================================*/

/*======== FLAT SHADER ======================================================*/
/// @brief A shader that uniformally applies light across the surface of
/// a polygon. Used for a "retro" look.
class FlatShader : public LitShader {
    /*-------- MEMBER FUNCTIONS ---------------------------------------------*/
   public:
    FlatShader();

    /// @brief Tells OpenGL to switch to this shader, and passes basic camera
    /// and screen info
    /// @param proj The Projection Matrix to give to OpenGL
    /// @param v The View Matrix to give to OpenGL
    void use(const glm::mat4& proj, const glm::mat4& v) const override;
    /*-----------------------------------------------------------------------*/

    /*-------- DISABLE COPY AND ASSIGNMENT CONSTRUCTORS ---------------------*/
    FlatShader(const FlatShader&) = delete;
    FlatShader& operator=(const FlatShader&) = delete;
    /*-----------------------------------------------------------------------*/
};
/*===========================================================================*/

/*======== GOURAUD SHADER ===================================================*/
/// @brief A shader that calculates light in the vertex shader, allowing
/// light to illuminate, but still shows polygon edges.
class GouraudShader : public LitShader {
   public:
    /*-------- MEMBER FUNCTIONS ---------------------------------------------*/
    GouraudShader();

    /// @brief Tells OpenGL to switch to this shader, and passes basic camera
    /// and screen info
    /// @param proj The Projection Matrix to give to OpenGL
    /// @param v The View Matrix to give to OpenGL
    void use(const glm::mat4& proj, const glm::mat4& v) const override;
    /*-----------------------------------------------------------------------*/

    /*-------- DISABLE COPY AND ASSIGNMENT CONSTRUCTORS ---------------------*/
    GouraudShader(const GouraudShader&) = delete;
    GouraudShader& operator=(const GouraudShader&) = delete;
    /*-----------------------------------------------------------------------*/
};
/*===========================================================================*/

/*======== PHONG SHADER =====================================================*/
/// @brief A shader that calculates light in the fragment shader, creating
/// smooth-looking objects that make objects look smoother than their model
/// would show.
class PhongShader : public LitShader {
   public:
    /*-------- MEMBER FUNCTIONS ---------------------------------------------*/
    PhongShader();

    /// @brief Tells OpenGL to switch to this shader, and passes basic camera
    /// and screen info
    /// @param proj The Projection Matrix to give to OpenGL
    /// @param v The View Matrix to give to OpenGL
    void use(const glm::mat4& proj, const glm::mat4& v) const override;
    /*-----------------------------------------------------------------------*/

    /*-------- DISABLE COPY AND ASSIGNMENT CONSTRUCTORS ---------------------*/
    PhongShader(const PhongShader&) = delete;
    PhongShader& operator=(const PhongShader&) = delete;
    /*-----------------------------------------------------------------------*/
};
/*===========================================================================*/

/*======== SHADER REGISTRY ==================================================*/
/// @brief Holds a reference to all shaders, such that they may be compiled on
/// program load, not each time an object uses them.
struct ShaderRegistry {
    std::unique_ptr<PhongShader> phongShader;
    //std::unique_ptr<FlatShader> flatShader;
    //std::unique_ptr<GouraudShader> gouraudShader;

    void loadShaders();
};
/*===========================================================================*/

/// @brief Use to get a shader.
/// @attention Make sure you initialize it with `shaderRegistry.loadShaders()`
/// before use.
extern ShaderRegistry shaderRegistry;

#endif
