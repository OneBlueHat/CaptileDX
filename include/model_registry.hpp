#pragma once

/*======== HEADERS ==========================================================*/
#include <string>
#include <vector>
#include <memory>
#include "model.hpp"
/*===========================================================================*/

/*======== FORWARD CLASS DECLARATIONS =======================================*/
class Model;
/*===========================================================================*/

/*======= MODEL REGISTRY ====================================================*/
/// @brief Manages instances of shared models for `Entity`s.
class ModelRegistry {
    /*-------- MEMBER VARIABLES ---------------------------------------------*/
   private:
    std::vector<std::shared_ptr<Model>> _models; //!< Sorted collection of registered `Model`s.
    /*-----------------------------------------------------------------------*/

    /*-------- MEMBER FUNCTION PROTOTYPES -----------------------------------*/
   public:
    /// @brief Initializes the `miniaudio` engine for audio playback.
    ModelRegistry();

    /// @brief Clears all registered sound effects and uninitializes the audio engine.
    ~ModelRegistry();

    /// @brief Registers a new `Model` to be loaded.
    /// @param name The name of this `Model`. Used to reference when
    /// retrieving it. This name must not already exist or registration will
    /// fail.
    /// @param path The path to the model. Supports .OBJ.
    bool registerModel(const std::string& name, const std::string& path);

    /// @brief Unregisters a `Model` matching the name and deallocates its
    /// resources.
    /// @param name Name of the `SoundEffect` to be unregistered.
    /// @return `true` if the `Model` was deleted. `false` if no matching
    /// `Model` could be found.
    bool unregisterModel(const std::string& name);

    /// @brief Get a model.
    /// @param name Name of the `Model` to be gotten.
    /// @return A `std::shared_ptr<const Model>` reference. This will point
    /// to `nullptr` if the `Model` wasn't found
    std::shared_ptr<const Model> getModel(const std::string& name);
    /*-----------------------------------------------------------------------*/
};
/*===========================================================================*/
