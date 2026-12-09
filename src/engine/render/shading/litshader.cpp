/* LIT SHADER (Source) - Ethan Jones - shader
 * DESCRIPTION:
 *
 */

/*======== HEADERS ==========================================================*/
#include <GL/glew.h>

#include <glm/glm.hpp>  // Basic include for GLM
#include <glm/gtc/type_ptr.hpp>
#include <string>

#include "inits.h"
#include "light.hpp"
#include "shader.hpp"
/*===========================================================================*/

/*======== LITSHADER: CONSTRUCTOR ===========================================*/
LitShader::LitShader(const char* v, const char* f) : Shader(v, f) {
    _mLoc = glGetUniformLocation(_vfProgLoc, "uM");

    _useTexLoc = glGetUniformLocation(_vfProgLoc, "useTexture");
    _colLoc = glGetUniformLocation(_vfProgLoc, "uObjectColor");
    _texLoc = glGetUniformLocation(_vfProgLoc, "uTex");

    _shineLoc = glGetUniformLocation(_vfProgLoc, "uShininess");

    GLuint lightIdx = glGetUniformBlockIndex(_vfProgLoc, "LightBlock");
    if (lightIdx != GL_INVALID_INDEX) {
        glUniformBlockBinding(_vfProgLoc, lightIdx, LIGHT_BINDING_POINT);
    }
};
/*===========================================================================*/

/*======== LITSHADER: SEND TEXTURE ==========================================*/
// Tell the GPU to use a texture.
void LitShader::sendTex(GLuint texID) const {
    glUniform1i(_useTexLoc, (texID != 0) ? 1 : 0);

    if (texID != 0) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texID);
        glUniform1i(_texLoc, 0);
    }
}
/*===========================================================================*/

/*======== LITSHADER: SEND COLOR ============================================*/
// Send the desired color of an object to the GPU
void LitShader::sendCol(const glm::vec3& color) const {
    glUniform3fv(_colLoc, 1, glm::value_ptr(color));
}
/*===========================================================================*/

/*======== LITSHADER: SEND SHININESS ========================================*/
// Send the shininess value of an object to the GPU.
void LitShader::sendShine(const float s) const {
    glUniform1f(_shineLoc, s);
}
/*===========================================================================*/

/*%%%SEND LIGHT UBO%%%*/
void sendLight(const PointLight& l, const glm::mat4& v) {
    // Set up the UBOs if they weren't already.
    if (_lightUBO == 0) initUBOs();
    
    LightUBO data = l.pack();
    data.pos = glm::vec3(v * glm::vec4(l.pos(), 1.0f));

    glBindBuffer(GL_UNIFORM_BUFFER, _lightUBO);
    glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(LightUBO), &data);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}
/*%%%%%%*/
