/* OBJECT (Source) - Ethan Jones - object
 * DESCRIPTION:
 *
 */

/*======== HEADERS ==========================================================*/
#include "object.hpp"
/*===========================================================================*/

/*======== GLOBALS ==========================================================*/

/*===========================================================================*/

// object.cpp
#include <soil2/SOIL2.h>

#include <fstream>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

#include "entity.hpp"
#include "light.hpp"
#include "object.hpp"
#include "texture.hpp"
#include "model.hpp"
#include "model_registry.hpp"
#include "texture_registry.hpp"

#include "tiny_obj_loader.h"

// ------------------------------------------------------------
// public
// ------------------------------------------------------------

/*======== OBJECT: CONSTRUCTOR ==============================================*/
Object::Object(const std::string& name, const std::string& objName,
               const LitShader* inShader, const std::string& tex_path = "") : Entity::Entity(name) {
    shader = inShader;

    _model = modelRegistry.getModel(objName);
    assert(_model != nullptr);

    tex = textureRegistry.getTexture(tex_path);
}
/*===========================================================================*/

/*======== OBJECT: DESTRUCTOR ===============================================*/
Object::~Object() {

}
/*===========================================================================*/

/*======== OBJECT: SET COLOR ================================================*/
void Object::setColor(const glm::vec3& c) {
    color = c;
}

void Object::setColor(const float r, const float g, const float b) {
    color = glm::vec3(r, g, b);
}
/*===========================================================================*/

/*======== OBJECT: DRAW =====================================================*/
void Object::draw(double currentTime, const glm::mat4& view, const glm::mat4& projection, const PointLight& light, const glm::mat4& stk) const {
    shader->use(projection, view);

    shader->sendM(stk * modelMatrix * getInitialTransform());

    glm::mat3 n = glm::mat3(glm::transpose(glm::inverse(view * modelMatrix)));
    shader->sendN(n);

    shader->sendCol(color);

    // I guess I now know where Kotlin's elvis operator ( ?: ) comes from.
    shader->sendTex((tex != nullptr)? tex->texID() : 0);

    shader->sendLight(light, view);

    shader->sendShine(shininess);

    _model->drawModel();
}
/*===========================================================================*/

/*======== OBJECT: CLEANUP ==================================================*/
void Object::cleanup() {
}
/*===========================================================================*/

/*======== OBJECT: SET SHININESS ============================================*/
void Object::setShininess(float s) {
    shininess = s;
}
/*===========================================================================*/
