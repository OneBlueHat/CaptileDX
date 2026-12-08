/* SHADER (Source) - Ethan Jones - shader
 * DESCRIPTION:
 *
 */

/*======== HEADERS ==========================================================*/
#include "shader.hpp"

#include <GL/glew.h>

#include <fstream>
#include <glm/glm.hpp>  // Basic include for GLM
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <string>

#include "inits.h"
#include "light.hpp"
#include "texture.hpp"
/*===========================================================================*/

GLuint _camIdx = GL_INVALID_INDEX;
GLuint _lightIdx = GL_INVALID_INDEX;

/*======== SHADER: CONSTRUCTOR ==============================================*/
// Compiles shaders specified into a shader.
Shader::Shader(const char* vertexPath, const char* fragmentPath) {
    // We need create our shader programs and save the ID number for each
    _vProgLoc = glCreateShader(GL_VERTEX_SHADER);
    _fProgLoc = glCreateShader(GL_FRAGMENT_SHADER);

    std::string vertShaderStr = loadShaderSource(vertexPath);
    std::string fragShaderStr = loadShaderSource(fragmentPath);

    // We need to convert our strings into c-strings
    const char* vertShaderSrc = vertShaderStr.c_str();
    const char* fragShaderSrc = fragShaderStr.c_str();

    // We need to load the shader source code into the shader program itself
    glShaderSource(_vProgLoc, 1, &vertShaderSrc, NULL);
    glShaderSource(_fProgLoc, 1, &fragShaderSrc, NULL);

    // We need to compile the shader source code
    glCompileShader(_vProgLoc);
    glCompileShader(_fProgLoc);

    // We need to create our program and attach our shader
    _vfProgLoc = glCreateProgram();
    glAttachShader(_vfProgLoc, _vProgLoc);
    glAttachShader(_vfProgLoc, _fProgLoc);

    // We need to link the compiled shaders into a single program
    glLinkProgram(_vfProgLoc);

    // Clean up individual shaders after linking
    glDeleteShader(_vProgLoc);
    glDeleteShader(_fProgLoc);
    _vProgLoc = 0;
    _fProgLoc = 0;

    _camIdx = glGetUniformBlockIndex(_vfProgLoc, "Camera");
    if (_camIdx != GL_INVALID_INDEX) {
        glUniformBlockBinding(_vfProgLoc, _camIdx, CAMERA_BINDING_POINT);
    }
    _mLoc = glGetUniformLocation(_vfProgLoc, "m");
}
/*===========================================================================*/

/*======== SHADER: DESTRUCTOR ===============================================*/
Shader::~Shader() {
    if (_vfProgLoc != 0) {
        glDeleteProgram(_vfProgLoc);
        _vfProgLoc = 0;  // Prevent accidental reuse or double deletion
    }
}
/*===========================================================================*/

/*======== SHADER: GET MODEL MATRIX LOCATION ================================*/
// Returns the model matrix
GLint Shader::mLoc() const {
    return _mLoc;
}
/*===========================================================================*/

/*======== SHADER: GET PROGRAM LOCATION =====================================*/
// Returns the program location
GLuint Shader::progLoc() const {
    return _vfProgLoc;
}
/*===========================================================================*/

/*======== SHADER: SEND MODEL MATRIX ========================================*/
// Send the model matrix to the GPU for this shader.
void Shader::sendM(const glm::mat4& m) const {
    glUniformMatrix4fv(_mLoc, 1, GL_FALSE, glm::value_ptr(m));
}
/*===========================================================================*/

/*%%%SHADER: SEND CAMERA UBO%%%*/
void sendCam(const glm::mat4& proj, const glm::mat4& v){
    glBindBuffer(GL_UNIFORM_BUFFER, _camIdx);
    glBufferSubData(GL_UNIFORM_BUFFER,
                    0,
                    sizeof(glm::mat4),
                    glm::value_ptr(v));
    glBufferSubData(GL_UNIFORM_BUFFER,
                    sizeof(glm::mat4),
                    sizeof(glm::mat4), 
                    glm::value_ptr(proj));
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}
/*%%%%%%*/