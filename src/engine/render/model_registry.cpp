/*======== HEADERS ==========================================================*/
#include "model_registry.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "model.hpp"
/*===========================================================================*/

/*======== GLOBALS ==========================================================*/
ModelRegistry modelRegistry;
/*===========================================================================*/

/*======== MODEL REGISTRY: REGISTER EFFECT ==================================*/
bool ModelRegistry::registerModel(const std::string& name, const std::string& path) {
    auto byName = [](const std::shared_ptr<const Model>& model, const std::string& targetName) {
        return model->name < targetName;
    };

    auto it = std::lower_bound(_models.begin(), _models.end(), name, byName);

    // Duplicate name already exists
    if (it != _models.end() && (*it)->name == name) {
        return false;
    }

    _models.push_back(std::make_shared<Model>(name, path));
    std::sort(_models.begin(), _models.end(),
              [](const std::shared_ptr<const Model>& a, const std::shared_ptr<const Model>& b) {
                  return a->name < b->name;
              });

    return true;
}
/*===========================================================================*/

/*======== MODEL REGISTRY: UNREGISTER MODEL =================================*/
bool ModelRegistry::unregisterModel(const std::string& name) {
    auto byName = [](const std::shared_ptr<const Model>& model, const std::string& targetName) {
        return model->name < targetName;
    };

    auto it = std::lower_bound(_models.begin(), _models.end(), name, byName);

    // We found a model. Delete it.
    if (it != _models.end() && (*it)->name == name) {
        _models.erase(it);
        return true;
    }

    return false;
}
/*===========================================================================*/

/*======== MODEL REGISTRY: GET MODEL ========================================*/
std::shared_ptr<const Model> ModelRegistry::getModel(const std::string& name) {
    auto byName = [](const std::shared_ptr<const Model>& model, const std::string& targetName) {
        return model->name < targetName;
    };

    auto it = std::lower_bound(_models.begin(), _models.end(), name, byName);

    // We found a model. Return it.
    if (it != _models.end() && (*it)->name == name) {
        return (*it);
    }

    return nullptr;
}
/*===========================================================================*/
