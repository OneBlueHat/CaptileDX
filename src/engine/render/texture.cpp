/* TEXTURE (Source) - Ethan Jones - texture
 * DESCRIPTION:
 *
 */

/*======== HEADERS ==========================================================*/
#include "texture.hpp"

#include <GL/glew.h>
#include <soil2/SOIL2.h>

#include <glm/glm.hpp>
#include <stdexcept>
/*===========================================================================*/

/*======== GLOBALS ==========================================================*/

/*===========================================================================*/

/*======== TEXTURE: TEXTURE =================================================*/
Texture::Texture(const std::string& name, const std::string& path) : name(name) {
    _path = path;
    _texID = SOIL_load_OGL_texture(
        path.c_str(),
        SOIL_LOAD_AUTO,
        SOIL_CREATE_NEW_ID,
        SOIL_FLAG_INVERT_Y | SOIL_FLAG_MIPMAPS);
    if (_texID == 0) throw std::runtime_error("Couldn't load the texture at " + path);
}
/*===========================================================================*/

/*======== TEXTURE: ~ TEXTURE ===============================================*/
Texture::~Texture() {
    glDeleteTextures(1, &_texID);
    _texID = 0;
}
/*===========================================================================*/

/*======== TEXTURE: UPDATE TEX ==============================================*/
void Texture::updateTex() {
    glBindTexture(GL_TEXTURE_2D, _texID);  // required to set params
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, _wrapModeS);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, _wrapModeT);
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, glm::value_ptr(_borderCol));
    glBindTexture(GL_TEXTURE_2D, 0); // Unbind the texture
}
/*===========================================================================*/

/*======== VALIDATE =========================================================*/
/// @brief Validates that a value is a supported OpenGL texture wrap mode.
/// @param x Wrap mode enum value to validate.
/// @param t Axis or parameter identifier character for error messages.
/// @throws std::invalid_argument if `x` is not a valid OpenGL wrap mode.
void validate(int x, char t) {
    if (!(
            x == GL_REPEAT ||
            x == GL_MIRRORED_REPEAT ||
            x == GL_CLAMP_TO_EDGE ||
            x == GL_CLAMP_TO_BORDER))
        throw std::invalid_argument(
            "Argument " + std::to_string(t) + " (" +
            std::to_string(x) +
            ") does not represent a valid OpenGL wrap mode!");
}
/*===========================================================================*/

/*======== TEXTURE: SET WRAP MODE ===========================================*/
void Texture::setWrapMode(const int s, const int t) {
    validate(s, 's');
    validate(t, 't');

    _wrapModeS = s;
    _wrapModeT = t;
}

void Texture::setWrapMode(const int m) {
    validate(m, 'm');

    _wrapModeS = m;
    _wrapModeT = m;
}
/*===========================================================================*/

/*======== TEXTURE: SET WRAP MODE S =========================================*/
void Texture::setWrapModeS(const int s) {
    validate(s, 's');

    _wrapModeS = s;
}
/*===========================================================================*/

/*======== TEXTURE: SET WRAP MODE T =========================================*/
void Texture::setWrapModeT(const int t) {
    validate(t, 't');

    _wrapModeT = t;
}
/*===========================================================================*/

/*======== TEXTURE: SET BORDER COL ==========================================*/
void Texture::setBorderCol(const glm::vec3& color) {
    _borderCol = glm::vec4(color, 1.0f);
}

void Texture::setBorderCol(const glm::vec4& color) {
    _borderCol = color;
}

void Texture::setBorderCol(const float r, const float g, const float b) {
    _borderCol = glm::vec4(r, g, b, 1.0f);
}

void Texture::setBorderCol(const float r, const float g, const float b, const float a) {
    _borderCol = glm::vec4(r, g, b, a);
}
/*===========================================================================*/

/*======== TEXTURE: PATH ====================================================*/
std::string Texture::path() const {
    return _path;
}
/*===========================================================================*/

/*======== TEXTURE: BORDER COL ==============================================*/
glm::vec4 Texture::borderCol() const {
    return _borderCol;
}
/*===========================================================================*/

/*======== TEXTURE: TEX ID ==================================================*/
GLuint Texture::texID() const {
    return _texID;
}
/*===========================================================================*/

/*======== TEXTURE: WRAP MODE S =============================================*/
int Texture::wrapModeS() const {
    return _wrapModeS;
}
/*===========================================================================*/

/*======== TEXTURE: WRAP MODE T =============================================*/
int Texture::wrapModeT() const {
    return _wrapModeT;
}
/*===========================================================================*/
