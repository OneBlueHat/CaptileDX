/* MODE (Source) - Ethan Jones - CaptileDX
 * DESCRIPTION:
 *
 */

/*======== HEADERS ==========================================================*/
#include <algorithm>
#include <iostream>
#include <utility>

#include "log.h"
#include "entity_handle.hpp"
#include "entity.hpp"
#include "ui.hpp"
/*===========================================================================*/

/*%%%SCENE: NAMED CONSTRUCTOR%%%*/
Scene::Scene(const std::string& inname, std::shared_ptr<AudioEngine> audioEngine)
    : _audioEngine(std::move(audioEngine)), name(inname) {}
/*%%%%%%*/

/*%%%SCENE: CONSTRUCTOR%%%*/
Scene::Scene(std::shared_ptr<AudioEngine> audioEngine)
    : _audioEngine(std::move(audioEngine)), name("Entity") {}
/*%%%%%%*/

/*%%%SCENE: DESTRUCTOR%%%*/
Scene::~Scene() {
    /*%%DESTROY ALL ENTITIES%%*/
    for (EntityHandle ent : _roots) {
        requestDestroy(ent);
    }
    flushDestroyRequests();
    /*%%%%*/

    // WHY AREN'T ALL OF THE SLOTS GONE?
    assert(std::none_of(_slots.begin(), _slots.end(), [](const Slot& slot) {
        return static_cast<bool>(slot.entity);
    }));

    /*%%DESTROY THE HUD%%*/
    if (hud) {
        delete hud;
        hud = nullptr;
    }
    /*%%%%*/
    
    /*%%REMOVE SUBSCRIPTIONS%%*/
    for(EventSubscription& sub : _subscriptions){
        eventQueue.removeListener(sub.type,sub.handle);
    }
    /*%%%%*/
}
/*%%%%%%*/

/*%%%SCENE: ADD ENTITY%%%*/
EntityHandle Scene::add(std::unique_ptr<Entity> entity,
                        EntityHandle parent) {
    if (!entity)
        throw std::invalid_argument("Cannot create a null entity");

    if (parent && !get(parent))
        throw bad_handle("Parent handle is not valid");

    entity->scene._scene = this;
    std::uint32_t index;

    if (!_freeSlots.empty()) {
        index = _freeSlots.back();
        _freeSlots.pop_back();
    } else {
        index = static_cast<std::uint32_t>(_slots.size());
        _slots.emplace_back();
    }

    Slot& slot = _slots[index];
    slot.entity = std::move(entity);

    const EntityHandle handle{index, slot.generation};
    slot.entity->_handle = handle;
    slot.entity->_parent = parent;

    if (parent) {
        get(parent)->_children.push_back(handle);
        Log::entityCreated(handle, parent, this);
    } else{
        _roots.push_back(handle);
        Log::entityCreated(handle, this);
    }

    // Re-fetch by handle: onCreate may create more entities and grow slots_.
    get(handle)->onCreate(*this);
    _size++;
    return handle;
}
/*%%%%%%*/

/*%%%SCENE: GET ENTITY%%%*/
// Attempts to retrieve an Entity from this Scene by its EntityHandle.
// @param handle The EntityHandle refering to the target Entity.
// @returns A pointer to the entity if such an entity exists, or nullptr if
// it can't be found.
Entity* Scene::get(EntityHandle handle) {
    // Rule out the Invalid Handle
    if (!handle)
        return nullptr;

    // Find the slot in our slot.
    try {
        if (handle.generation != _slots.at(handle.slot).generation)
            return nullptr;
        return _slots.at(handle.slot).entity.get();
    } catch (const std::out_of_range& e) {
        return nullptr;
    }
}

// Attempts to retrieve an Entity from this Scene by its EntityHandle.
// @param handle The EntityHandle refering to the target Entity.
// @returns A pointer to the entity if such an entity exists, or nullptr if
// it can't be found.
const Entity* Scene::get(EntityHandle handle) const {
    // Rule out the Invalid Handle
    if (!handle)
        return nullptr;

    // Find the slot in our slot.
    try {
        if (handle.generation != _slots.at(handle.slot).generation)
            return nullptr;
        return _slots.at(handle.slot).entity.get();
    } catch (const std::out_of_range& e) {
        return nullptr;
    }
}
/*%%%%%%*/

/*%%%SCENE: GET ENTITY WITH ASSERTION%%%*/
// Attempts to retrieve an Entity from this Scene by its EntityHandle,
// asserting that such an Entity exists. Useful for debugging.
// @param handle The EntityHandle refering to the target Entity.
// @returns A pointer to the entity if such an entity exists.
// @throws `bad_handle` if the handle doesn't refer to an entity in this
// scene.
Entity* Scene::assert_get(EntityHandle handle) {
    // Rule out the Invalid Handle
    if (!handle)
        throw(bad_handle("EntityHandle is invalid."));

    // Find the slot in our slot.
    try {
        if (handle.generation != _slots.at(handle.slot).generation)
            throw("EntityHandle is of incorrect generation.");
        Entity* ent = _slots.at(handle.slot).entity.get();
        if (ent)
            return ent;
    } catch (const std::out_of_range& e) {
    }

    throw(bad_handle("No entity exists in this slot."));
}

// Attempts to retrieve an Entity from this Scene by its EntityHandle,
// asserting that such an Entity exists. Useful for debugging.
// @param handle The EntityHandle refering to the target Entity.
// @returns A pointer to the entity if such an entity exists.
// @throws `bad_handle` if the handle doesn't refer to an entity in this
// scene.
const Entity* Scene::assert_get(EntityHandle handle) const {
    // Rule out the Invalid Handle
    if (!handle)
        throw(bad_handle("EntityHandle is invalid."));

    // Find the slot in our slot.
    try {
        if (handle.generation != _slots.at(handle.slot).generation)
            throw("EntityHandle is of incorrect generation.");
        Entity* ent = _slots.at(handle.slot).entity.get();
        if (ent)
            return ent;
    } catch (const std::out_of_range& e) {
    }

    throw(bad_handle("No entity exists in this slot."));
}
/*%%%%%%*/

/*%%%SCENE: REQUEST ENTITY DESTRUCTION%%%*/
// Request an Entity belonging to this scene to be destroyed. Destruction is
// deferred until `Scene::flushDestroyRequests()` is run. Non-existent handles
// and repeated requests for the same Entity will be ignored.
void Scene::requestDestroy(EntityHandle handle) {
    Log::entityDestroyQueued(handle, this);
    Entity* target = get(handle);
    if (target) {
        // Request deletion of all children first.
        for (EntityHandle child : target->_children)
            requestDestroy(child);

        _destroyRequests.push(handle);
    }
}
/*%%%%%%*/

void Scene::_destroy(EntityHandle handle) {
    Entity* target = assert_get(handle);
    const std::string name = target->name;
    /*%%DEREGISTER FROM PARENT%%*/
    if (!target->_parent) {
        // Target doesn't have a parent. Find its entry in _roots
        auto rootListing = std::find(_roots.begin(), _roots.end(), handle);
        assert(rootListing != _roots.end());

        // Remove from the roots list.
        _roots.erase(rootListing);
    } else {
        // Target has a parent. Unregister its child.
        std::vector<EntityHandle>* parentList = &assert_get(target->_parent)->_children;

        auto childListing = std::find(parentList->begin(), parentList->end(), handle);
        assert(childListing != parentList->end());

        // Remove from the roots list.
        parentList->erase(childListing);

        Log::entityDeparented(name,assert_get(target->_parent)->name);
    }
    /*%%%%*/

    /*%%DELETE ENTITY%%*/
    Log::entityDestroyed(handle,this);
    _slots.at(handle.slot).entity.reset();
    _size--;
    /*%%%%*/

    /*%%CLEANUP SLOT%%*/
    _slots.at(handle.slot).generation++;
    _freeSlots.push_back(handle.slot);
    /*%%%%*/
}

void Scene::flushDestroyRequests() {
    while (!_destroyRequests.empty()) {
        const EntityHandle handle = _destroyRequests.front();
        _destroyRequests.pop();

        // The same entity can be queued more than once (for example, through
        // both an explicit request and a parent's recursive request).
        if (get(handle))
            _destroy(handle);
    }
}

void Scene::queueCreate(std::unique_ptr<Entity> entity, EntityHandle parent) {
    if (!entity)
        throw std::invalid_argument("Cannot queue a null entity");
    if (parent && !get(parent))
        throw bad_handle("Parent handle is not valid");

    _createQueue.push({std::move(entity), parent});
}

void Scene::flushCreateRequests() {
    // Requests added by onCreate are also handled here. This runs outside the
    // roots/children logic traversal, so additions cannot invalidate its iterators.
    while (!_createQueue.empty()) {
        CreateRequest request = std::move(_createQueue.front());
        _createQueue.pop();
        add(std::move(request.entity), request.parent);
    }
}

void Scene::logic(double time, double delta) {
    const auto roots = _roots;
    for (EntityHandle handle : _roots) {
        Entity* ent = assert_get(handle);
        ent->_do_logic(time, delta);
    }
}

void Scene::draw(double currentTime, const glm::mat4& view, const glm::mat4& projection, const PointLight& light) {
    const auto roots = _roots;
    for (EntityHandle handle : _roots) {
        Entity* ent = assert_get(handle);
        ent->_do_draw(currentTime, view, projection, light);
    }
}