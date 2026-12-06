/* TEXTURE (Header) - Ethan Jones - texture
 * DESCRIPTION: Extends the RAII model to textures

 *
 * DEPENDENCIES:
*/

/*======== GUARDS ===========================================================*/
// These are generated on file creation.  Don't change them.
#ifndef TEXTURE_H
#define TEXTURE_H
/*===========================================================================*/

/*======== HEADERS ==========================================================*/
#include <GL/glew.h>

#include <glm/glm.hpp>
#include <memory>
#include <string>

#include "color.h"
/*===========================================================================*/

/*======== FORWARD DECLARATIONS =============================================*/
class LitShader;
/*===========================================================================*/

/*======== TEXTURE ==========================================================*/
/// @brief A `Texture` is the RAII representation of a Texture held in memory.
/// It is used to reference the stored texture in OpenGL as well as some of its
/// properties.
class Texture {
    /*-------- MEMBER VARIABLES ---------------------------------------------*/
   private:
    std::string _path;                  //!< File path to the image this texture uses.
    GLuint _texID;                      //!< OpenGL's internal ID of this texture.
    int _wrapModeS = GL_CLAMP_TO_EDGE;  //!< Wrap behavior on the texture U axis
    int _wrapModeT = GL_CLAMP_TO_EDGE;  //!< Wrap behavior on the texture V axis

    /// @brief The color of the border if there is one.
    glm::vec4 _borderCol = glm::vec4(HEX2GL(0x000000), 1.0f);

   public:
    const std::string name;  //<! Name of ths texture for reference
    /*-----------------------------------------------------------------------*/

    /*-------- MEMBER FUNCTION PROTOTYPES -----------------------------------*/
   public:
    /// @brief Uploads current wrap modes and border color parameters to the OpenGL texture.
    void updateTex();

    /// @brief Loads an image from disk and creates an OpenGL texture with mipmaps.
    /// @param inpath File path to the texture image.
    /// @throws std::runtime_error if loading the texture fails.
    Texture(const std::string& name, const std::string& inpath);

    /// @brief Deletes the underlying OpenGL texture object.
    ~Texture();

    /// @brief Gets the path for this texture.
    /// @return File path string used to load the texture.
    std::string path() const;

    /// @brief Gets the border color for border clamp mode.
    /// @return Border color vector.
    glm::vec4 borderCol() const;

    /// @brief Gets the texture ID.
    /// @return OpenGL texture object ID.
    GLuint texID() const;

    /// @brief Gets the wrap mode for the S direction.
    /// @return OpenGL wrap mode for the S axis.
    int wrapModeS() const;

    /// @brief Gets the wrap mode for the T direction.
    /// @return OpenGL wrap mode for the T axis.
    int wrapModeT() const;

    /// @brief Sets the wrap mode for the S and T individually.
    /// @param s Wrap mode for the S direction.
    /// @param t Wrap mode for the T direction.
    /// @throws std::invalid_argument if not a valid wrap mode.
    void setWrapMode(const int s, const int t);

    /// @brief Sets the wrap mode for the S and T uniformally.
    /// @param m Wrap mode applied to both S and T directions.
    /// @throws std::invalid_argument if not a valid wrap mode.
    void setWrapMode(const int m);

    /// @brief Sets the wrap mode for the S direction.
    /// @param s Wrap mode for the S direction.
    /// @throws std::invalid_argument if not a valid wrap mode.
    void setWrapModeS(const int s);

    /// @brief Sets the wrap mode for the T direction.
    /// @param t Wrap mode for the T direction.
    /// @throws std::invalid_argument if not a valid wrap mode.
    void setWrapModeT(const int t);

    /// @brief Sets an opaque border color from an RGB vector.
    /// @param color RGB border color with alpha set to `1.0f`.
    void setBorderCol(const glm::vec3&);

    /// @brief Sets the border color from an RGBA vector.
    /// @param color RGBA border color.
    void setBorderCol(const glm::vec4&);

    /// @brief Sets an opaque border color from RGB components.
    /// @param r Red channel value.
    /// @param g Green channel value.
    /// @param b Blue channel value.
    void setBorderCol(const float, const float, const float);

    /// @brief Sets the border color from RGBA components.
    /// @param r Red channel value.
    /// @param g Green channel value.
    /// @param b Blue channel value.
    /// @param a Alpha channel value.
    void setBorderCol(const float, const float, const float, const float);
    /*-----------------------------------------------------------------------*/
};
/*===========================================================================*/

#endif
