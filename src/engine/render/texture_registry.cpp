/*======== HEADERS ==========================================================*/
#include "texture_registry.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "model.hpp"
/*===========================================================================*/

/*======== GLOBALS ==========================================================*/
TextureRegistry textureRegistry;
/*===========================================================================*/

/*======== TEXTURE REGISTRY: REGISTER EFFECT ================================*/
bool TextureRegistry::registerTexture(const std::string& name, const std::string& path) {
    auto byName = [](const std::shared_ptr<const Texture>& model, const std::string& targetName) {
        return model->name < targetName;
    };

    auto it = std::lower_bound(_texs.begin(), _texs.end(), name, byName);

    // Duplicate name already exists
    if (it != _texs.end() && (*it)->name == name) {
        return false;
    }

    _texs.push_back(std::make_shared<Texture>(name, path));
    std::sort(_texs.begin(), _texs.end(),
              [](const std::shared_ptr<const Texture>& a, const std::shared_ptr<const Texture>& b) {
                  return a->name < b->name;
              });

    return true;
}
/*===========================================================================*/

/*======== TEXTURE REGISTRY: UNREGISTER MODEL ===============================*/
bool TextureRegistry::unregisterTexture(const std::string& name) {
    auto byName = [](const std::shared_ptr<const Texture>& model, const std::string& targetName) {
        return model->name < targetName;
    };

    auto it = std::lower_bound(_texs.begin(), _texs.end(), name, byName);

    // We found a model. Delete it.
    if (it != _texs.end() && (*it)->name == name) {
        _texs.erase(it);
        return true;
    }

    return false;
}
/*===========================================================================*/

/*======== TEXTURE REGISTRY: GET MODEL ======================================*/
std::shared_ptr<const Texture> TextureRegistry::getTexture(const std::string& name) {
    auto byName = [](const std::shared_ptr<const Texture>& model, const std::string& targetName) {
        return model->name < targetName;
    };

    auto it = std::lower_bound(_texs.begin(), _texs.end(), name, byName);

    // We found a model. Return it.
    if (it != _texs.end() && (*it)->name == name) {
        return (*it);
    }

    return nullptr;
}
/*===========================================================================*/
