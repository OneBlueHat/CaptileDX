/* ENTITY (Source) - Ethan Jones - entity
 * DESCRIPTION:
 *
 */

/*======== HEADERS ==========================================================*/
#include "entity.hpp"

#include <cassert>
#include <functional>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <memory>
#include <stack>
#include <stdexcept>
#include <string>
#include <vector>

#include "light.hpp"
/*===========================================================================*/

/*======== GLOBALS ==========================================================*/

/*===========================================================================*/

void Entity::_applyAbsTransform() {
    modelMatrix = getInitialTransform();
}

void Entity::setPos(const glm::vec3& position) {
    _absPos = position;
}

void Entity::translate(const glm::vec3& delta){
    _absPos += delta;
}

void Entity::moveAlong(const glm::vec3& direction, const float distance){
    translate(glm::normalize(direction) * distance);
}

void Entity::rotate(const glm::quat& orientation) {
    _absRot = glm::normalize(orientation);
}

void Entity::rotate(float degrees, const glm::vec3& axis) {
    const glm::quat delta = glm::angleAxis(glm::radians(degrees), glm::normalize(axis));

    // Rotate relative to current orientation (local-style)
    _absRot = glm::normalize(_absRot * delta);

    // Or rotate around a world/parent axis instead:
    // absRot = glm::normalize(delta * absRot);
}

void Entity::scale(const glm::vec3& scale) {
    _absScale = scale;
}

void Entity::scale(const float scale) {
    _absScale = glm::vec3{scale};
}

glm::mat4 Entity::getInitialTransform() const {
    const glm::mat4 translation = glm::translate(glm::mat4(1.0f), _absPos);
    const glm::mat4 rotation = glm::mat4_cast(_absRot);
    const glm::mat4 scaleMatrix = glm::scale(glm::mat4(1.0f), _absScale);
    return translation * rotation * scaleMatrix;
}

/// @brief Move this Entity to an absolute position.
/// @note If this Entity has a parent, its displayed position will be
/// determined as an offset of its parent's position.
/// @param pos The absolute position to move to.
void Entity::matPosition(const glm::vec3& pos) {
    modelMatrix[3] = glm::vec4(pos, 1.0f);
}

/// @brief Move this Entity a specified distance in a certian direction.
/// @param direction The direction to move along. Will automatically be
/// normalized
/// @param distance The distance to move along the vector defined in direction
void Entity::matMoveAlong(const glm::vec3& direction, const float distance){
    matTranslate(glm::normalize(direction) * distance);
}

/// @brief Move
/// @param delta
void Entity::matTranslate(const glm::vec3& delta) {
    modelMatrix = glm::translate(modelMatrix, delta);
}

void Entity::matRotate(float degrees, const glm::vec3& axis) {
    modelMatrix = glm::rotate(modelMatrix, glm::radians(degrees), axis);
}

void Entity::matScale(const glm::vec3& s) {
    modelMatrix = glm::scale(modelMatrix, s);
}

void Entity::matScale(float s) {
    modelMatrix = glm::scale(modelMatrix, glm::vec3(s));
}

void Entity::resetTransform() {
    modelMatrix = glm::mat4(1.0f);
    _absPos = glm::vec3(0.0f);
    _absRot = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
    _absScale = glm::vec3(1.0f);
}

Entity::~Entity() {
    /*%%REMOVE SUBSCRIPTIONS%%*/
    for(EventSubscription& sub : _subscriptions){
        eventQueue.removeListener(sub.type,sub.handle);
    }
    /*%%%%*/

    assert(_children.empty());  // ENTITY SHOULD NOT HAVE ANY CHILDREN AT THIS POINT!

    // DO NOT MODIFY THIS FUNCTION TO DELETE CHILDREN. THE SCENE THIS ENTITY
    // BELONGS TO IS SUPPOSED TO DO THAT.
}

void Entity::_do_draw(double currentTime, const glm::mat4& view, const glm::mat4& projection, const PointLight& light, const glm::mat4& stk) {
    draw(currentTime, view, projection, light, stk);
    for (EntityHandle child : _children) {
        scene.assert_get(child)->_do_draw(currentTime, view, projection, light, stk);
    }
}

void Entity::_do_logic(double currentTime, double frameDelta) {
    // Run the children's logic first in case the parent needs to check something about the children.
    for (EntityHandle child : _children) {
        scene.assert_get(child)->_do_logic(currentTime, frameDelta);
    }
    logic(currentTime, frameDelta);
}