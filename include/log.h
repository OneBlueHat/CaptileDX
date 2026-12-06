#pragma once

#include <string>
#include "entity.hpp"
#include "entity_handle.hpp"

namespace Log{

    /// @brief Logs an `Entity`'s creation and placement in scene root.
    /// Overload supports parent.
    /// @param handle Created `Entity`'s handle.
    /// @param scn `Scene` the `Entity` belongs to.
    void entityCreated(const EntityHandle& handle, const Scene* scn);

    /// @brief Logs an `Entity`'s creation and placement under a parent `Entity`.
    /// @param handle Created `Entity`'s handle.
    /// @param pHandle Parent `Entity`'s handle.
    /// @param scn `Scene` the `Entity` belongs to.
    void entityCreated(const EntityHandle& handle, const EntityHandle& pHandle, const Scene* scn);

    /// @brief Logs an `Entity` being deparented from a parent `Entity`.
    /// @param handle Deparented `Entity`'s handle.
    /// @param pHandle Former parent `Entity`'s handle.
    /// @param scn `Scene` the `Entity` belongs to.
    void entityDeparented(const EntityHandle& handle, const EntityHandle& pHandle, const Scene* scn);

    /// @brief Logs an `Entity`'s destruction.
    /// @param handle Destroyed `Entity`'s handle.
    /// @param scn `Scene` the `Entity` belongs to.
    void entityDestroyed(const EntityHandle& handle, const Scene* scn);

    /// @brief Logs an `Entity` being queued for destruction.
    /// @param handle Queued `Entity`'s handle.
    /// @param scn `Scene` the `Entity` belongs to.
    void entityDestroyQueued(const EntityHandle& handle, const Scene* scn);

    /// @brief Logs an entity being deparented from a parent entity by name.
    /// @param eName Deparented entity's name.
    /// @param pName Former parent entity's name.
    void entityDeparented(const std::string& eName, const std::string& pName);
}
