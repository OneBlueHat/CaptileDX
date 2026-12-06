/* LIGHT (Header) - Ethan Jones - light
 * DESCRIPTION:
 *
 * DEPENDENCIES:
 */

/*======== GUARDS ===========================================================*/
// These are generated on file creation.  Don't change them.
#ifndef LIGHT_H
#define LIGHT_H
/*===========================================================================*/

/*======== HEADERS ==========================================================*/
#include <glm/gtc/type_ptr.hpp>
/*===========================================================================*/

/*======= POINT LIGHT =====================================================*/
/// @brief A light that shines from a point.
class PointLight {
    private:
    /*-------- MEMBER VARIABLES ---------------------------------------------*/
    /// @brief Position of the light in world space.
    glm::vec3 _pos{0.0f, 0.0f, 0.0f};
    /// @brief Ambient color intensity of the light.
    glm::vec3 _amb{0.15f, 0.15f, 0.15f};
    /// @brief Diffuse color intensity of the light.
    glm::vec3 _diff{0.8f, 0.8f, 0.8f};
    /// @brief Specular color intensity of the light.
    glm::vec3 _spec{1.0f, 1.0f, 1.0f};
    /*-----------------------------------------------------------------------*/

   public:
    /// @brief Constructs a default `PointLight` at the origin with standard intensities.
    PointLight() = default;

    /// @brief Constructs a `PointLight` with custom position and lighting components.
    /// @param position Position of the light in world space.
    /// @param ambient Ambient color intensity of the light.
    /// @param diffuse Diffuse color intensity of the light.
    /// @param specular Specular color intensity of the light.
    PointLight(
        const glm::vec3& position,
        const glm::vec3& ambient,
        const glm::vec3& diffuse,
        const glm::vec3& specular);

    /// @brief Moves the light by a relative offset.
    /// @param delta Offset to add to the current position.
    void translate(const glm::vec3& delta);

    /// @brief Sets the light's position.
    /// @param position New position in world space.
    void setPos(const glm::vec3& position);

    /// @brief Gets the light's current position.
    /// @return Light's position in world space.
    glm::vec3 pos() const;

    /// @brief Sets the light's ambient color intensity.
    /// @param ambient New ambient color intensity.
    void setAmb(const glm::vec3& ambient);

    /// @brief Gets the light's ambient color intensity.
    /// @return Light's ambient color intensity.
    glm::vec3 amb() const;

    /// @brief Sets the light's diffuse color intensity.
    /// @param diffuse New diffuse color intensity.
    void setDiff(const glm::vec3& diffuse);

    /// @brief Gets the light's diffuse color intensity.
    /// @return Light's diffuse color intensity.
    glm::vec3 diff() const;

    /// @brief Sets the light's specular color intensity.
    /// @param specular New specular color intensity.
    void setSpec(const glm::vec3& specular);

    /// @brief Gets the light's specular color intensity.
    /// @return Light's specular color intensity.
    glm::vec3 spec() const;
};
/*===========================================================================*/

#endif
