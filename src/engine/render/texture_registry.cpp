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

/*======== TEXTURE REGISTRY: REGISTER TEXTURE ===============================*/
bool TextureRegistry::registerTexture(const std::string& name, const std::string& path) {
    auto byName = [](const std::shared_ptr<const Texture>& tex, const std::string& targetName) {
        return tex->name < targetName;
    };

    auto it = std::lower_bound(_texs.begin(), _texs.end(), name, byName);

    // Duplicate name already exists
    if (it != _texs.end() && (*it)->name == name) {
        return false;
    }

    _texs.insert(it, std::make_shared<Texture>(name, path));
    return true;
}

bool TextureRegistry::registerTexture(const std::string& name, const std::string& path, int s, int t) {
    auto byName = [](const std::shared_ptr<const Texture>& tex, const std::string& targetName) {
        return tex->name < targetName;
    };

    auto it = std::lower_bound(_texs.begin(), _texs.end(), name, byName);

    // Duplicate name already exists
    if (it != _texs.end() && (*it)->name == name) {
        return false;
    }

    auto tex = std::make_shared<Texture>(name, path);
    tex->setWrapMode(s, t);
    tex->updateTex();

    _texs.insert(it, tex);
    return true;
}

bool TextureRegistry::registerTexture(const std::string& name, const std::string& path, int wrapMode) {
    return registerTexture(name, path, wrapMode, wrapMode);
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
