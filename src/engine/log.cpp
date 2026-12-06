#include "log.h"
#include "console-color.hpp"
#include <iostream>
#include <typeinfo>

#include "entity.hpp"
#include "entity_handle.hpp"

const console::color COL_ENTITY_TITLE = console::color(console::shade::white, console::shade::yellow);
const console::color COL_ENTITY = console::color(console::shade::yellow);

const console::color COL_AUDIO_TITLE = console::color(console::shade::white, console::shade::purple);
const console::color COL_AUDIO = console::color(console::shade::bright_purple);

void Log::entityCreated(const EntityHandle& handle, const Scene* scn) {
    const Entity* ent = scn->get(handle);

    std::cout << COL_ENTITY_TITLE << "Entity:" << COL_ENTITY << " Entity '" << ((ent) ? ent->name : "<Unknown Entity>") << "' created at Scene root." << console::reset << std::endl;
};
void Log::entityCreated(const EntityHandle& handle, const EntityHandle& pHandle, const Scene* scn) {
    const Entity* ent = scn->get(handle);
    const Entity* parent = scn->get(pHandle);

    std::cout << COL_ENTITY_TITLE << "Entity:" << COL_ENTITY << " Entity '" << ((ent) ? ent->name : "<Unknown Entity>") << "' created under parent '" << ((parent) ? parent->name : "<Invalid Entity>") << "'." << console::reset << std::endl;
};
void Log::entityDeparented(const EntityHandle& handle, const EntityHandle& pHandle, const Scene* scn) {
    const Entity* ent = scn->get(handle);
    const Entity* parent = scn->get(pHandle);

    std::cout << COL_ENTITY_TITLE << "Entity:" << COL_ENTITY << " Entity '" << ((ent) ? ent->name : "<Unknown Entity>") << "' deparented from '" << ((parent) ? parent->name : "<Invalid Entity>") << "'." << console::reset << std::endl;
}

void Log::entityDeparented(const std::string& eName, const std::string& pName) {
    std::cout << COL_ENTITY_TITLE << "Entity:" << COL_ENTITY << " Entity '" << eName << "' deparented from '" << pName << "'." << console::reset << std::endl;
}

void Log::entityDestroyed(const EntityHandle& handle, const Scene* scn) {
    const Entity* ent = scn->get(handle);

    std::cout << COL_ENTITY_TITLE << "Entity:" << COL_ENTITY << " Entity '" << ((ent) ? ent->name : "<Unknown Entity>") << "' destroyed." << console::reset << std::endl;
}
void Log::entityDestroyQueued(const EntityHandle& handle, const Scene* scn){
    const Entity* ent = scn->get(handle);

    std::cout << COL_ENTITY_TITLE << "Entity:" << COL_ENTITY << " Entity '" << ((ent) ? ent->name : "<Unknown Entity>") << "' queued for destruction." << console::reset << std::endl;
}
