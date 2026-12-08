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

#pragma pack(push, 1) // Not taking any risks here.
struct LightUBO{
    /// @brief Position of the light in world space.
    glm::vec3 pos{0.0f, 0.0f, 0.0f};
    float dunk;
    /// @brief Ambient color intensity of the light.
    glm::vec3 amb{0.15f, 0.15f, 0.15f};
    float funk;
    /// @brief Diffuse color intensity of the light.
    glm::vec3 diff{0.8f, 0.8f, 0.8f};
    float punk;
    /// @brief Specular color intensity of the light.
    glm::vec3 spec{1.0f, 1.0f, 1.0f};
    float sunk;
    /// @brief Attenuation of the light.
    glm::vec3 _att{ 0.5f, 0.03f, 0.003f };
    float wunk;
};
#pragma pack(pop)

/*======= POINT LIGHT =====================================================*/
/// @brief A light that shines from a point.
class PointLight {
    private:
    /*-------- MEMBER VARIABLES ---------------------------------------------*/
    /// @brief Position of the light in world space.
    glm::vec3 _pos{-1.64355, 0.925622, 0.235682};
    /// @brief Ambient color intensity of the light.
    glm::vec3 _amb{0.15f, 0.15f, 0.15f};
    /// @brief Diffuse color intensity of the light.
    glm::vec3 _diff{0.8f, 0.8f, 0.8f};
    /// @brief Specular color intensity of the light.
    glm::vec3 _spec{1.0f, 1.0f, 1.0f};
    /// @brief Attenuation of the light.
    glm::vec3 _att{ 0.6f, 0.03f, 0.003f };
    /*-----------------------------------------------------------------------*/

   public:
    /// @brief Constructs a default `PointLight` at the origin with standard intensities.
    PointLight() = default;

    /// @brief Constructs a `PointLight` with custom position and lighting components.
    /// @param position Position of the light in world space.
    /// @param ambient Ambient color intensity of the light.
    /// @param diffuse Diffuse color intensity of the light.
    /// @param specular Specular color intensity of the light.
    /// @param attenuation Attenuation of the light.
    PointLight(
        const glm::vec3& position,
        const glm::vec3& ambient,
        const glm::vec3& diffuse,
        const glm::vec3& specular,
        const glm::vec3& attenuation);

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

    /// @brief Sets the light's attenuation coefficients.
    /// @param attenuation New attenuation coefficients.
    void setAtt(const glm::vec3& attenuation);

    /// @brief Gets the light's attenuation coefficients.
    /// @return Light's attenuation coefficients.
    glm::vec3 att() const;

    LightUBO pack() const;
};
/*===========================================================================*/

#endif
