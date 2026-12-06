#pragma once

/*======== HEADERS ==========================================================*/
#include <string>
#include <vector>
#include <memory>
#include "texture.hpp"
/*===========================================================================*/

/*======== FORWARD CLASS DECLARATIONS =======================================*/
class Texture;
/*===========================================================================*/

/*======= TEXTURE REGISTRY ==================================================*/
/// @brief Manages instances of shared models for `Texture`s.
class TextureRegistry {
    /*-------- MEMBER VARIABLES ---------------------------------------------*/
   private:
    std::vector<std::shared_ptr<Texture>> _texs; //!< Sorted collection of registered `Texture`s.
    /*-----------------------------------------------------------------------*/

    /*-------- MEMBER FUNCTION PROTOTYPES -----------------------------------*/
   public:
    /// @brief Registers a new Texture` to be loaded.
    /// @param name The name of this `Texture`. Used to reference when
    /// retrieving it. This name must not already exist or registration will
    /// fail.
    /// @param path The path to the model. Supports .OBJ.
    bool registerTexture(const std::string& name, const std::string& path);

    /// @brief Unregisters a `Texture` matching the name and deallocates its
    /// resources.
    /// @param name Name of the `Texture` to be unregistered.
    /// @return `true` if the `Texture` was deleted. `false` if no matching
    /// `Texture` could be found.
    bool unregisterTexture(const std::string& name);

    /// @brief Get a Texture.
    /// @param name Name of the `Texture` to be gotten.
    /// @return A `std::shared_ptr<const Texture>` reference. This will point
    /// to `nullptr` if the `Texture` wasn't found
    std::shared_ptr<const Texture> getTexture(const std::string& name);
    /*-----------------------------------------------------------------------*/
};
/*===========================================================================*/


/// @brief The global `TextureRegistry`
extern TextureRegistry textureRegistry;