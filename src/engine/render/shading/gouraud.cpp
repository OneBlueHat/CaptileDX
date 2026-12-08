/* GOURAUD SHADER (Source) - Ethan Jones - shader
 * DESCRIPTION:
 *
 */

/*======== HEADERS ==========================================================*/
#include "shader.hpp"

#include <GL/glew.h>
#include <glm/glm.hpp>  // Basic include for GLM

#include "inits.h"
/*===========================================================================*/

/*======== GOURAUDSHADER: CONSTRUCTOR =======================================*/
// New GouraudShader
GouraudShader::GouraudShader() : LitShader(GOURAUD_V, GOURAUD_F) {};
/*===========================================================================*/

/*======== GOURAUDSHADER: USE SHADER ========================================*/
void GouraudShader::use() const {
    glUseProgram(_vfProgLoc);
}
/*===========================================================================*/
