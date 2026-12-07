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

/*======== FORWARD DECLARATIONS =============================================*/
class Entity;
class AudioEngine;
/*===========================================================================*/

/*======== SCENE ============================================================*/
/// @brief A `Scene` is the most basic form of logic the engine runs in. A `Scene` defines
/// a series of `Entity`s, UI elements, and the gameplay loop for the scene it
/// manages.
class Scene {
    friend class SceneProxy;

    /*-------- SCENE SLOT ---------------------------------------------------*/
    /// @brief Storage slot for an `Entity` and its generation counter.
    struct Slot {
        std::unique_ptr<Entity> entity;  //!< Owned `Entity` instance in this slot.
        std::uint32_t generation = 1;    //!< Generation index used to detect stale handles.
    };
    /*-----------------------------------------------------------------------*/

    /*======== CREATUION REQUEST ============================================*/
    /// @brief A request to create an `Entity`, and optionally which parent to
    /// give it to.
    struct CreationRequest {
        std::unique_ptr<Entity> entity;  //!< `Entity` to be created.
        EntityHandle parent;             //!< Optional parent `Entity`'s handle.
    };
    /*=======================================================================*/

    /*%%MEMBER VARIABLES%%%*/
   private:
    std::vector<Slot> _slots;               //!< `Entity` slots.
    std::vector<std::uint32_t> _freeSlots;  //!< Unordered list of open slots.
    std::vector<EntityHandle> _roots;       //!< List of root `Entity`s in this `Scene`.

    /// @brief Holds events this scene is subscribed to to clean them up on destruction.
    std::vector<EventSubscription> _subscriptions;

    /// @brief Used in `eventQueue` to test if this scene exists.
    std::shared_ptr<int> _aliveToken = std::make_shared<int>(1);

    std::queue<EntityHandle> _destroyRequests;      //!< Queue of `Entity` handles pending destruction.
    std::queue<CreationRequest> _creationRequests;  //!< Queue of `Entity` creation requests.
    uint32_t _size = 0;                             //!< Number of extant `Entity`s in this scene.

   protected:
    std::shared_ptr<AudioEngine> _audioEngine;  //!< Reference to global `AudioEngine`.
    HUD* hud = nullptr;                         //!< Reference to HUD.

    bool shouldUnload = false;  //!< Set to true when the `Scene` should unload.

   public:
    const std::string name;  //!< Name of this `Scene` for reference in logs.
                             /*-----------------------------------------------------------------------*/

    /*-------- MEMBER FUNCTION PROTOTYPES -----------------------------------*/
   private:
    /// @brief Immediately destroys an `Entity` and its descendants in the scene.
    /// @param handle Handle of the `Entity` to destroy.
    void _destroy(EntityHandle handle);

   protected:

    /// @brief Constructs a named `Scene` with an `AudioEngine` reference.
    /// @param name Name of the `Scene`.
    /// @param audioEngine Shared pointer to the `AudioEngine`.
    explicit Scene(const std::string& name, std::shared_ptr<AudioEngine> audioEngine);

    /// @brief Subscribes a callback to an event type while guarding against scene destruction.
    /// @tparam ArgsT Event argument type derived from `EventArgs`.
    /// @param type Event type to listen for.
    /// @param callback Function invoked with typed event arguments when triggered.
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

    /// @brief A `Scene`'s own internal logic to be run every frame.
    /// @param time Global timer
    /// @param delta Frame delta
    virtual void myLogic(double time, double delta) {};

   public:
    /// @brief Gets the number of active `Entity`s in the scene.
    /// @return Number of extant `Entity`s.
    uint32_t size() { return _size; };

    /// @brief Constructs an unnamed `Scene` with an `AudioEngine` reference.
    /// @param audioEngine Shared pointer to the `AudioEngine`.
    explicit Scene(std::shared_ptr<AudioEngine> audioEngine);

    /// @brief Destroys the `Scene` and unsubscribes from active events.
    ~Scene();

    /// @brief Adds an `Entity` directly to the scene, optionally under a parent.
    /// @param entity Owned `Entity` to add.
    /// @param parent Optional parent `Entity`'s handle.
    /// @return Handle assigned to the added `Entity`.
    EntityHandle add(std::unique_ptr<Entity> entity,
                     EntityHandle parent = {});

    /// @brief Queues creation of an `Entity` of type `T` at the scene root.
    /// @tparam T `Entity` subclass to instantiate.
    /// @tparam ...Args Constructor argument types forwarded to `T`.
    /// @param ...args Arguments forwarded to `T`'s constructor.
    template <class T, class... Args>
    void create(Args&&... args) {
        static_assert(std::is_base_of_v<Entity, T>);
        queueCreate(std::make_unique<T>(std::forward<Args>(args)...));
    }

    /// @brief Queues creation of an `Entity` of type `T` as a child of `parent`.
    /// @tparam T `Entity` subclass to instantiate.
    /// @tparam ...Args Constructor argument types forwarded to `T`.
    /// @param parent Parent `Entity`'s handle.
    /// @param ...args Arguments forwarded to `T`'s constructor.
    template <class T, class... Args>
    void createChild(EntityHandle parent, Args&&... args) {
        static_assert(std::is_base_of_v<Entity, T>);
        queueCreate(std::make_unique<T>(std::forward<Args>(args)...), parent);
    }

    /// @brief Retrieves a pointer to an `Entity` by handle.
    /// @param handle Handle of the target `Entity`.
    /// @return Pointer to the `Entity`, or `nullptr` if invalid or expired.
    Entity* get(EntityHandle handle);

    /// @brief Retrieves a const pointer to an `Entity` by handle.
    /// @param handle Handle of the target `Entity`.
    /// @return Const pointer to the `Entity`, or `nullptr` if invalid or expired.
    const Entity* get(EntityHandle handle) const;

    /// @brief Retrieves a pointer to an `Entity` by handle, asserting validity.
    /// @param handle Handle of the target `Entity`.
    /// @return Pointer to the `Entity`.
    Entity* assert_get(EntityHandle handle);

    /// @brief Retrieves a const pointer to an `Entity` by handle, asserting validity.
    /// @param handle Handle of the target `Entity`.
    /// @return Const pointer to the `Entity`.
    const Entity* assert_get(EntityHandle handle) const;

    /// @brief Queues an `Entity` for deferred destruction.
    /// @param handle Handle of the `Entity` to destroy.
    void requestDestroy(EntityHandle handle);

    /// @brief Processes and destroys all queued `Entity` destruction requests.
    void flushDestroyRequests();

    /// @brief Advances scene and `Entity` gameplay logic for the current frame.
    /// @param currentTime Total elapsed time in seconds.
    /// @param frameDelta Time elapsed since the previous frame in seconds.
    void logic(double currentTime, double frameDelta);

    /// @brief Renders visible `Entity`s in the scene.
    /// @param currentTime Total elapsed time in seconds.
    /// @param view View matrix for the active camera.
    /// @param projection Projection matrix for the active camera.
    /// @param light Active point light affecting the scene.
    void draw(double currentTime, const glm::mat4& view, const glm::mat4& projection, const PointLight& light);

    /// @brief Queues an `Entity` for creation, optionally under a parent.
    /// @param entity Owned `Entity` to create.
    /// @param parent Optional parent `Entity`'s handle.
    void queueCreate(std::unique_ptr<Entity> entity,
                     EntityHandle parent = {});

    /// @brief Processes and instantiates all queued `Entity` creation requests.
    void flushCreateRequests();
    /*-----------------------------------------------------------------------*/

    /*-------- DISABLE COPYING ----------------------------------------------*/
    Scene(const Scene&) = delete;
    Scene& operator=(const Scene&) = delete;
    /*-----------------------------------------------------------------------*/
};
/*===========================================================================*/

/*======== SCENE PROXY ======================================================*/
/// @brief Controlled interface exposing `Scene` operations to an owning `Entity`.
class SceneProxy {
    friend class Scene;

   private:
    Scene* _scene = nullptr;  //!< Pointer to the owning `Scene`.
    EntityHandle _owner;      //!< Handle of the `Entity` using this proxy.

   public:
    /// @brief Queues creation of an `Entity` of type `T` in the owning `Scene`.
    /// @tparam T `Entity` subclass to instantiate.
    /// @tparam ...Args Constructor argument types forwarded to `T`.
    /// @param ...args Arguments forwarded to `T`'s constructor.
    template <class T, class... Args>
    void create(Args&&... args) {
        _scene->create<T>(std::forward<Args>(args)...);
    }

    /// @brief Queues creation of an `Entity` of type `T` as a child of `_owner`.
    /// @tparam T `Entity` subclass to instantiate.
    /// @tparam ...Args Constructor argument types forwarded to `T`.
    /// @param ...args Arguments forwarded to `T`'s constructor.
    template <class T, class... Args>
    void createParent(Args&&... args) {
        _scene->createChild<T>(_owner, std::forward<Args>(args)...);
    }

    /// @brief Attempts to retrieve an `Entity` from this `Scene` by its `EntityHandle`.
    /// @param handle The `EntityHandle` referring to the target `Entity`.
    /// @return A pointer to the `Entity` if such an `Entity` exists, or `nullptr` if
    /// it can't be found.
    Entity* get(EntityHandle handle) { return _scene->get(handle); };

    /// @brief Attempts to retrieve an `Entity` from this `Scene` by its `EntityHandle`.
    /// @param handle The `EntityHandle` referring to the target `Entity`.
    /// @return A pointer to the `Entity` if such an `Entity` exists, or `nullptr` if
    /// it can't be found.
    const Entity* get(EntityHandle handle) const { return _scene->get(handle); };

    /// @brief Attempts to retrieve the `AudioEngine` owned by this `Scene`.
    /// @return Shared pointer to the `Scene`'s `AudioEngine`.
    std::shared_ptr<AudioEngine> getAudioEngine() const { return _scene->_audioEngine; };

    /// @brief Attempts to retrieve an `Entity` from this `Scene` by its `EntityHandle`,
    /// asserting that such an `Entity` exists. Useful for debugging.
    /// @param handle The `EntityHandle` referring to the target `Entity`.
    /// @return A pointer to the `Entity` if such an `Entity` exists.
    /// @throws `bad_handle` if the handle doesn't refer to an `Entity` in this
    /// scene.
    Entity* assert_get(EntityHandle handle) { return _scene->assert_get(handle); };

    /// @brief Attempts to retrieve an `Entity` from this `Scene` by its `EntityHandle`,
    /// asserting that such an `Entity` exists. Useful for debugging.
    /// @param handle The `EntityHandle` referring to the target `Entity`.
    /// @return A pointer to the `Entity` if such an `Entity` exists.
    /// @throws `bad_handle` if the handle doesn't refer to an `Entity` in this
    /// scene.
    const Entity* assert_get(EntityHandle handle) const { return _scene->assert_get(handle); };

    /// @brief Request that an `Entity` belonging to this scene be destroyed. Destruction is
    /// deferred until `Scene::flushDestroyRequests()` is run. Non-existent handles
    /// and repeated requests for the same `Entity` will be ignored. Children will also
    /// be queued for destruction.
    /// @param handle Handle of the `Entity` to destroy.
    void requestDestroy(EntityHandle handle) { _scene->requestDestroy(handle); };
};
/*===========================================================================*/

/*======= ENTITY =====================================================*/
/// @brief The base class for all objects in game.
class Entity {
    friend class Scene;
    /*-------- MEMBER VARIABLES ---------------------------------------------*/
   private:
    EntityHandle _handle;                    //!< Handle identifying this `Entity` in its `Scene`.
    std::vector<EventSubscription> _subscriptions;  //!< Active event subscriptions owned by this `Entity`.

    glm::vec3 _absPos{0.0f};  //!< Absolute world-space position.
    // I will not pretend I know how the hell this works. In fact, my code will
    // do its best to not interact with this eldritch abomination of
    // mathematics we signed our souls away in order to solve gimball lock.
    glm::quat _absRot{1.0f, 0.0f, 0.0f, 0.0f};  //!< Absolute world-space orientation quaternion.
    glm::vec3 _absScale{1.0f};                  //!< Absolute world-space scale.

   protected:
    EntityHandle _parent;               //!< Handle of this `Entity`'s parent, if any.
    std::vector<EntityHandle> _children;  //!< Handles of direct child `Entity`s.
    SceneProxy scene;                   //!< Proxy interface to the owning `Scene`.

   public:
    const std::string name;         //!< Name of this `Entity`.
    bool visible = true;            //!< Whether this `Entity` is drawn during rendering.
    glm::mat4 modelMatrix{1.0f};    //!< Local-to-world transformation matrix.
    /*-----------------------------------------------------------------------*/

    /*-------- MEMBER FUNCTIONS ---------------------------------------------*/
   private:
    /// @brief Internal helper that updates transform state and renders this `Entity` and its children.
    /// @param currentTime Total elapsed time in seconds.
    /// @param view View matrix for the active camera.
    /// @param projection Projection matrix for the active camera.
    /// @param light Active point light affecting the scene.
    /// @param parentModel Accumulated transform matrix from ancestors.
    void _do_draw(double currentTime, const glm::mat4& view, const glm::mat4& projection, const PointLight& light, const glm::mat4& = glm::mat4{1.0f});

    /// @brief Internal helper that runs logic for this `Entity` and its children.
    /// @param currentTime Total elapsed time in seconds.
    /// @param frameDelta Time elapsed since the previous frame in seconds.
    void _do_logic(double currentTime, double frameDelta);

    /// @brief Applies stored absolute position, rotation, and scale to `modelMatrix`.
    void _applyAbsTransform();

   protected:
    /// @brief Lifecycle hook invoked when the `Entity` is created in a `Scene`.
    virtual void onCreate(Scene&) {};

    /// @brief Subscribes a callback to an event type while verifying the `Entity` still exists.
    /// @tparam ArgsT Event argument type derived from `EventArgs`.
    /// @param type Event type to listen for.
    /// @param callback Function invoked with typed event arguments when triggered.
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

   public:
    /// @brief Gets this `Entity`'s handle within its `Scene`.
    /// @return This `Entity`'s `EntityHandle`.
    EntityHandle selfHandle() { return _handle; };

    /// @brief Constructs a named `Entity`.
    /// @param name Name of the `Entity`.
    Entity(const std::string& name) : name(name) {};

    /// @brief Constructs an `Entity` with the default name `"Entity"`.
    Entity() : name("Entity") {};

    /// @brief Destroys the `Entity` and cleans up its event subscriptions.
    ~Entity();

    // Absolute setters rebuild modelMatrix as translate * rotate * scale,
    // making the entity's origin the pivot for rotation and scaling.

    /// @brief Sets the `Entity`'s absolute position and updates its transform.
    /// @param position New position vector.
    virtual void setPos(const glm::vec3& position);

    /// @brief Translates the `Entity` by a relative offset from its current position.
    /// @param delta Offset vector to add to the current position.
    virtual void translate(const glm::vec3& delta);

    /// @brief Moves the `Entity` a given distance along a direction vector.
    /// @param direction Direction vector to move along.
    /// @param distance Distance to move along `direction`.
    virtual void moveAlong(const glm::vec3& direction, const float distance);

    /// @brief Sets the `Entity`'s absolute orientation using a quaternion.
    /// @param orientation New orientation quaternion.
    virtual void rotate(const glm::quat& orientation);

    /// @brief Rotates the `Entity` around an axis by an angle in degrees.
    /// @param degrees Rotation angle in degrees.
    /// @param axis Axis of rotation.
    virtual void rotate(float degrees, const glm::vec3& axis);

    /// @brief Sets the `Entity`'s non-uniform scale and updates its transform.
    /// @param scale Scale vector along each axis.
    virtual void scale(const glm::vec3& scale);

    /// @brief Sets the `Entity`'s uniform scale and updates its transform.
    /// @param scale Uniform scale factor.
    virtual void scale(const float scale);

    /// @brief Gets the `Entity`'s stored absolute position.
    /// @return Const reference to `_absPos`.
    const glm::vec3& getAbsPos() const { return _absPos; }

    /// @brief Gets the `Entity`'s stored absolute orientation.
    /// @return Const reference to `_absRot`.
    const glm::quat& getAbsRot() const { return _absRot; }

    /// @brief Gets the `Entity`'s stored absolute scale.
    /// @return Const reference to `_absScale`.
    const glm::vec3& getAbsScale() const { return _absScale; }

    // Returns a matrix composed from the stored absolute position, orientation,
    // and scale. The matrix uses the entity origin as its pivot.

    /// @brief Builds a transformation matrix from `_absPos`, `_absRot`, and `_absScale`.
    /// @return Composed transform matrix anchored at the `Entity`'s origin.
    glm::mat4 getInitialTransform() const;

    // Legacy incremental operations: these continue to mutate modelMatrix
    // directly and do not modify the stored absolute TRS values.

    /// @brief Directly sets the translation component of `modelMatrix`.
    /// @param pos Target position vector.
    virtual void matPosition(const glm::vec3& pos);

    /// @brief Directly translates `modelMatrix` by an offset.
    /// @param delta Offset vector to apply.
    virtual void matTranslate(const glm::vec3& delta);

    /// @brief Directly moves `modelMatrix` along a direction by a given distance.
    /// @param direction Direction vector to move along.
    /// @param distance Distance to move along `direction`.
    virtual void matMoveAlong(const glm::vec3& direction, const float distance);

    /// @brief Directly rotates `modelMatrix` around an axis by an angle in degrees.
    /// @param degrees Rotation angle in degrees.
    /// @param axis Axis of rotation.
    virtual void matRotate(float degrees, const glm::vec3& axis);

    /// @brief Directly scales `modelMatrix` along each axis.
    /// @param s Scale vector along each axis.
    virtual void matScale(const glm::vec3& s);

    /// @brief Directly applies a uniform scale to `modelMatrix`.
    /// @param s Uniform scale factor.
    virtual void matScale(const float s);  // Uniform scale

    /// @brief Resets `modelMatrix` back to the identity matrix.
    virtual void resetTransform();

    /// @brief Per-frame gameplay logic hook implemented by derived `Entity` types.
    /// @param currentTime Total elapsed time in seconds.
    /// @param frameDelta Time elapsed since the previous frame in seconds.
    virtual void logic(double currentTime, double frameDelta) = 0;

    /// @brief Per-frame rendering hook for derived `Entity` types.
    /// @param currentTime Total elapsed time in seconds.
    /// @param view View matrix for the active camera.
    /// @param projection Projection matrix for the active camera.
    /// @param light Active point light affecting the scene.
    virtual void draw(double currentTime, const glm::mat4& view, const glm::mat4& projection, const PointLight& light, const glm::mat4& = glm::mat4{1.0f}) const {};
    /*-----------------------------------------------------------------------*/

    /*-------- DISABLE COPYING ----------------------------------------------*/
    Entity(const Entity&) = delete;
    Entity& operator=(const Entity&) = delete;
    /*-----------------------------------------------------------------------*/
};
/*===========================================================================*/

#endif
