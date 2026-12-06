/* ENTITY (Header) - Ethan Jones - entity
 * DESCRIPTION:
 *
 * DEPENDENCIES:
 */

/*======== GUARDS ===========================================================*/
// These are generated on file creation.  Don't change them.
#ifndef ENTITY_H
#define ENTITY_H
/*===========================================================================*/

/*======== HEADERS ==========================================================*/
#include <functional>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <memory>
#include <queue>
#include <stack>
#include <stdexcept>
#include <string>
#include <vector>

#include "entity_handle.hpp"
#include "events.h"
#include "light.hpp"
#include "ui.hpp"
/*===========================================================================*/

class Entity;
class AudioEngine;

/*%%%SCENE%%%*/
// A Scene is the most basic form of logic the engine runs in. A Scene defines
// series of `Entity`s, UI elements, and the gameplay loop for the scene it
// manages.
class Scene {
    friend class SceneProxy;
    const std::string name;

    std::vector<EventSubscription> _subscriptions;

    /*%%SCENE SLOT%%*/
    struct Slot {
        std::unique_ptr<Entity> entity;
        std::uint32_t generation = 1;
    };
    /*%%%%*/

    struct CreateRequest {
        std::unique_ptr<Entity> entity;
        EntityHandle parent;
    };

    std::shared_ptr<int> _aliveToken = std::make_shared<int>(1);

    /*-------- MEMBER VARIABLES ---------------------------------------------*/
   private:
    std::vector<Slot> _slots;
    std::vector<std::uint32_t> _freeSlots;
    std::vector<EntityHandle> _roots;

    std::queue<EntityHandle> _destroyRequests;
    std::queue<CreateRequest> _createQueue;
    uint32_t _size = 0;

   protected:
    std::shared_ptr<AudioEngine> _audioEngine;
    HUD* hud = nullptr;

    bool shouldUnload = false;  // Set to true when the scene should unload.

    template <typename ArgsT>
    void subscribeEvent(Events type, std::function<void(const ArgsT&)> callback) {
        std::weak_ptr<int> weakAlive = _aliveToken;

        EQ::Handle eventHandle = eventQueue.appendListener(
            type,
            [weakAlive, cb = std::move(callback)](const std::shared_ptr<const EventArgs>& args) {
                // If the Scene has already been destroyed, do nothing.
                auto guard = weakAlive.lock();
                if (!guard) {
                    return;
                }

                const auto typedArgs = std::dynamic_pointer_cast<const ArgsT>(args);
                if (!typedArgs) {
                    return;
                }

                cb(*typedArgs);
            });
        _subscriptions.push_back({type, eventHandle});
    };
    /*-----------------------------------------------------------------------*/

    /*-------- MEMBER FUNCTION PROTOTYPES -----------------------------------*/
   private:
    void _destroy(EntityHandle handle);

   protected:
    explicit Scene(const std::string& name, std::shared_ptr<AudioEngine> audioEngine);

   public:
    uint32_t size() { return _size; };
    explicit Scene(std::shared_ptr<AudioEngine> audioEngine);
    ~Scene();
    EntityHandle add(std::unique_ptr<Entity> entity,
                     EntityHandle parent = {});

    template <class T, class... Args>
    void create(Args&&... args) {
        static_assert(std::is_base_of_v<Entity, T>);
        queueCreate(std::make_unique<T>(std::forward<Args>(args)...));
    }

    template <class T, class... Args>
    void createChild(EntityHandle parent, Args&&... args) {
        static_assert(std::is_base_of_v<Entity, T>);
        queueCreate(std::make_unique<T>(std::forward<Args>(args)...), parent);
    }

    Entity* get(EntityHandle handle);
    const Entity* get(EntityHandle handle) const;

    Entity* assert_get(EntityHandle handle);
    const Entity* assert_get(EntityHandle handle) const;

    void requestDestroy(EntityHandle handle);
    void flushDestroyRequests();

    void logic(double currentTime, double frameDelta);
    void draw(double currentTime, const glm::mat4& view, const glm::mat4& projection, const PointLight& light);

    void queueCreate(std::unique_ptr<Entity> entity,
                     EntityHandle parent = {});
    void flushCreateRequests();
    /*-----------------------------------------------------------------------*/

    /*%%DISABLE COPYING%%*/
    Scene(const Scene&) = delete;
    Scene& operator=(const Scene&) = delete;
    /*%%%%*/
};
/*===========================================================================*/

// A scene proxy allows a Scene to control what members its Entities can access
class SceneProxy {
    friend class Scene;

   private:
    Scene* _scene = nullptr;
    EntityHandle _owner;

   public:
    // Create a root Entity in this Scene.
    template <class T, class... Args>
    void create(Args&&... args) {
        _scene->create<T>(std::forward<Args>(args)...);
    }

    // Create an Entity with the owning Entity as its parent.
    template <class T, class... Args>
    void createParent(Args&&... args) {
        _scene->createChild<T>(_owner, std::forward<Args>(args)...);
    }

    /// @brief Attempts to retrieve an Entity from this Scene by its EntityHandle.
    /// @param handle The EntityHandle refering to the target Entity.
    /// @returns A pointer to the entity if such an entity exists, or nullptr if
    /// it can't be found.
    Entity* get(EntityHandle handle) { return _scene->get(handle); };
    /// @brief Attempts to retrieve an Entity from this Scene by its EntityHandle.
    /// @param handle The EntityHandle refering to the target Entity.
    /// @returns A pointer to the entity if such an entity exists, or nullptr if
    /// it can't be found.
    const Entity* get(EntityHandle handle) const { return _scene->get(handle); };
    /// @brief Attempts to retrieve the AudioEngine owned by this Scene.
    std::shared_ptr<AudioEngine> getAudioEngine() const { return _scene->_audioEngine; };
    /// @brief Attempts to retrieve an Entity from this Scene by its EntityHandle,
    /// asserting that such an Entity exists. Useful for debugging.
    /// @param handle The EntityHandle refering to the target Entity.
    /// @returns a pointer to the entity if such an entity exists.
    /// @throws `bad_handle` if the handle doesn't refer to an entity in this
    /// scene.
    Entity* assert_get(EntityHandle handle) { return _scene->assert_get(handle); };
    /// @brief Attempts to retrieve an Entity from this Scene by its EntityHandle,
    /// asserting that such an Entity exists. Useful for debugging.
    /// @param handle The EntityHandle refering to the target Entity.
    /// @returns a pointer to the entity if such an entity exists.
    /// @throws `bad_handle` if the handle doesn't refer to an entity in this
    /// scene.
    const Entity* assert_get(EntityHandle handle) const { return _scene->assert_get(handle); };
    /// @brief Request that an Entity belonging to this scene be destroyed. Destruction is
    /// deferred until `Scene::flushDestroyRequests()` is run. Non-existent handles
    /// and repeated requests for the same Entity will be ignored. Children will also
    /// be queued for destruction.
    void requestDestroy(EntityHandle handle) { _scene->requestDestroy(handle); };
};

/*======= ENTITY =====================================================*/
// The base class for all objects in game.
class Entity {
    friend class Scene;

    EntityHandle _handle;
    void _do_draw(double currentTime, const glm::mat4& view, const glm::mat4& projection, const PointLight& light, const glm::mat4& = glm::mat4{1.0f});
    void _do_logic(double currentTime, double frameDelta);

    std::vector<EventSubscription> _subscriptions;

   protected:
    EntityHandle _parent;
    std::vector<EntityHandle> _children;

    SceneProxy scene;

    virtual void onCreate(Scene&) {};
    virtual EntityHandle selfHandle() { return _handle; };

    template <typename ArgsT>
    void subscribeEvent(Events type, std::function<void(const ArgsT&)> callback) {
        const EntityHandle self = selfHandle();
        SceneProxy proxy = scene;

        EQ::Handle eventHandle = eventQueue.appendListener(
            type,
            [self, proxy, cb = std::move(callback)](const std::shared_ptr<const EventArgs>& args) mutable {
                if (!proxy.get(self)) {
                    return;
                }

                const auto typedArgs = std::dynamic_pointer_cast<const ArgsT>(args);
                if (!typedArgs) {
                    return;
                }

                cb(*typedArgs);
            });

        _subscriptions.push_back({type, eventHandle});
    };

   private:
    glm::vec3 _absPos{0.0f};
    // I will not pretend I know how the hell this works. In fact, my code will
    // do its best to not interact with this eldritch abomination of
    // mathematics we signed our souls away in order to solve gimball lock.
    glm::quat _absRot{1.0f, 0.0f, 0.0f, 0.0f};
    glm::vec3 _absScale{1.0f};

    void _applyAbsTransform();

   public:
    const std::string name;

    bool visible = true;
    glm::mat4 modelMatrix{1.0f};

    Entity(const std::string& name) : name(name) {};
    Entity() : name("Entity") {};
    ~Entity();

    // Absolute setters rebuild modelMatrix as translate * rotate * scale,
    // making the entity's origin the pivot for rotation and scaling.
    virtual void setPos(const glm::vec3& position);
    virtual void translate(const glm::vec3& delta);
    virtual void moveAlong(const glm::vec3& direction, const float distance);
    virtual void rotate(const glm::quat& orientation);
    virtual void rotate(float degrees, const glm::vec3& axis);
    virtual void scale(const glm::vec3& scale);
    virtual void scale(const float scale);

    const glm::vec3& getAbsPos() const { return _absPos; }
    const glm::quat& getAbsRot() const { return _absRot; }
    const glm::vec3& getAbsScale() const { return _absScale; }

    // Returns a matrix composed from the stored absolute position, orientation,
    // and scale. The matrix uses the entity origin as its pivot.
    glm::mat4 getInitialTransform() const;

    // Legacy incremental operations: these continue to mutate modelMatrix
    // directly and do not modify the stored absolute TRS values.
    virtual void matPosition(const glm::vec3& pos);
    virtual void matTranslate(const glm::vec3& delta);
    virtual void matMoveAlong(const glm::vec3& direction, const float distance);
    virtual void matRotate(float degrees, const glm::vec3& axis);
    virtual void matScale(const glm::vec3& s);
    virtual void matScale(const float s);  // Uniform scale
    virtual void resetTransform();

    virtual void logic(double currentTime, double frameDelta) = 0;
    virtual void draw(double currentTime, const glm::mat4& view, const glm::mat4& projection, const PointLight& light, const glm::mat4& = glm::mat4{1.0f}) const {};

    Entity(const Entity&) = delete;
    Entity& operator=(const Entity&) = delete;
};
/*===========================================================================*/

#endif
