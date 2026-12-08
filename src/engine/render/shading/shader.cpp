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
#include <vector>

#include "inits.h"
#include "light.hpp"
#include "texture.hpp"
/*===========================================================================*/

GLuint _camUBO = 0;
GLuint _lightUBO = 0;

namespace {
bool checkShaderCompile(GLuint shader, const char* path) {
    GLint ok = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (ok == GL_TRUE) return true;

    GLint logLen = 0;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLen);
    std::vector<char> log(logLen > 1 ? logLen : 1, '\0');
    glGetShaderInfoLog(shader, logLen, nullptr, log.data());
    std::cerr << "Shader compile error (" << path << "):\n" << log.data() << std::endl;
    return false;
}

bool checkProgramLink(GLuint program) {
    GLint ok = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &ok);
    if (ok == GL_TRUE) return true;

    GLint logLen = 0;
    glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLen);
    std::vector<char> log(logLen > 1 ? logLen : 1, '\0');
    glGetProgramInfoLog(program, logLen, nullptr, log.data());
    std::cerr << "Shader link error:\n" << log.data() << std::endl;
    return false;
}
}  // namespace

/*======== UBO INITIALIZATION / CLEANUP =====================================*/
void initUBOs() {
    if (_camUBO == 0) {
        glGenBuffers(1, &_camUBO);
        glBindBuffer(GL_UNIFORM_BUFFER, _camUBO);
        glBufferData(GL_UNIFORM_BUFFER, 2 * sizeof(glm::mat4), nullptr, GL_DYNAMIC_DRAW);
        glBindBufferBase(GL_UNIFORM_BUFFER, CAMERA_BINDING_POINT, _camUBO);
    }

    if (_lightUBO == 0) {
        glGenBuffers(1, &_lightUBO);
        glBindBuffer(GL_UNIFORM_BUFFER, _lightUBO);
        glBufferData(GL_UNIFORM_BUFFER, sizeof(LightUBO), nullptr, GL_DYNAMIC_DRAW);
        glBindBufferBase(GL_UNIFORM_BUFFER, LIGHT_BINDING_POINT, _lightUBO);
    }

    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

void destroyUBOs() {
    if (_camUBO != 0) {
        glDeleteBuffers(1, &_camUBO);
        _camUBO = 0;
    }
    if (_lightUBO != 0) {
        glDeleteBuffers(1, &_lightUBO);
        _lightUBO = 0;
    }
}
/*===========================================================================*/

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
    checkShaderCompile(_vProgLoc, vertexPath);
    glCompileShader(_fProgLoc);
    checkShaderCompile(_fProgLoc, fragmentPath);

    // We need to create our program and attach our shader
    _vfProgLoc = glCreateProgram();
    glAttachShader(_vfProgLoc, _vProgLoc);
    glAttachShader(_vfProgLoc, _fProgLoc);

    // We need to link the compiled shaders into a single program
    glLinkProgram(_vfProgLoc);
    checkProgramLink(_vfProgLoc);

    // Clean up individual shaders after linking
    glDeleteShader(_vProgLoc);
    glDeleteShader(_fProgLoc);
    _vProgLoc = 0;
    _fProgLoc = 0;

    GLuint camIdx = glGetUniformBlockIndex(_vfProgLoc, "Camera");
    if (camIdx != GL_INVALID_INDEX) {
        glUniformBlockBinding(_vfProgLoc, camIdx, CAMERA_BINDING_POINT);
    }
    _mLoc = glGetUniformLocation(_vfProgLoc, "uM");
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
void sendCam(const glm::mat4& proj, const glm::mat4& v) {
    if (_camUBO == 0) initUBOs();
    glBindBuffer(GL_UNIFORM_BUFFER, _camUBO);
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
