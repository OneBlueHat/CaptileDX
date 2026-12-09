One common theme you will see throughout this document is a technique called [Resource Acquisition is Initialization](https://en.wikipedia.org/wiki/Resource_acquisition_is_initialization) or RAII for short. In RAII, the your program's lease on a resource is tied to the lifetime of an object representing that resource. The resource is acquired in the constructor and released in the destructor. It's an incredibly powerful usage of the object-oriented paradigm that also ensures memory safety.

However, copy constructors and copy assignment can break RAII, since now two objects are managing one resource, and things can go wrong when one is destroyed and the other is still alive. That's I always use shared/unique pointers when resources need to be shared, and why in all the RAII classes, copy constructor and assignment constructor are disabled:

```cpp
LitShader(const LitShader&) = delete;
LitShader& operator=(const LitShader&) = delete;
```

# Scene and Entity
The meat and potatoes of this engine lie in the `Scene` and `Entity` classes. An `Entity` is the equivalent of a [Unity `GameObject`] or [Godot `Node`](https://docs.godotengine.org/en/stable/classes/class_node.html). But without the editors that can structure classes, I had to get a bit creative with how I structured my engine. Unlike the above two where a `Scene` can be nested into another scene (eg, an enemy, their attacks and weapons could be a scene in and of itself and then loaded into a battlefield scene), this engine has `Scenes` at the root of everything.

In fact, the beauty of this system is that *main.cpp* never has to interact with `Entity`s at all. Here is *main.cpp*:`display()` in its entirety:
```cpp
// main.cpp
void display(GLFWwindow* window, double currentTime, Camera* cam) {
    /*-------- CLEAR SCREEN -------------------------------------------------*/
    glClearColor(HEX2GLA(0x000000));
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    /*-----------------------------------------------------------------------*/

    // Load UBOs
    sendLight(scene->l, scene->cam.lookAt());
    sendCam(proj, scene->cam.lookAt());

    // This is the draw command for every object.
    scene->draw(currentTime);
}
```

## Slots and Handles
I had a problem: I wanted `Entity`s to be able to dynamically create and destroy children (for things like particles and projectiles) and have an arbitrary number of children without causing weird dependency nonsense. Because of this, I needed a solution. Instead of having `Entity`s as arbitrary class members, `Entity` does not exist as a static member. In fact, a parent `Entity` doesn't actually have any ownership over its children. `Entity`s are owned by a `Scene`, but are referred to each other and to the scene's logic using `EntityHandle`s.

```cpp
// entity_handle.hpp
struct EntityHandle {
    /// @brief The magic number representing an invalid index number.
    static constexpr std::uint32_t invalidSlot =
        std::numeric_limits<std::uint32_t>::max();

    std::uint32_t slot = invalidSlot;

    std::uint32_t generation = 0;

    explicit operator bool() const {
        return slot != invalidSlot;
    }

    friend bool operator==(const EntityHandle& lhs, const EntityHandle& rhs) {
        return lhs.slot == rhs.slot && lhs.generation == rhs.generation;
    }

    friend bool operator!=(const EntityHandle& lhs, const EntityHandle& rhs) {
        return !(lhs == rhs);
    }
};
```

A Scene is how the main program interfaces with the scene. Inside a scene, there is a HUD pointer, as well as `Slot`s. Each `Slot` holds all extant `Entity`s. 

```cpp
// entity.hpp
struct Slot {
    std::unique_ptr<Entity> entity;  //!< Owned `Entity` instance in this slot.
    std::uint32_t generation = 1;    //!< Generation index used to detect stale handles.
};
```

Scene stores each slot in a vector called `_slots`. When an `Entity` is created using the templated functions, the `Scene` will either reuse a slot index it has already used up by searching `_freeSlots` for indices of vacant `Slots` in `_slots`, or pushes a new `Slot` into `_slots` if all of them are taken. When an `Entity` is destroyed, the `Scene` will clean up its `Slot`, increment the generation, and add the index to `_freeSlots`.

So what happens when you want to find an `Entity`? Well, use its `EntityHandle` with the `Scene`'s `get()` function, which returns the Entity in that slot *if it exists*. 

```cpp
// Get the first child of this entity.
Entity* firstChild = scene.get(_children[0]);
// Center it around this entity
if (firstChild) firstChild->setPos({0.0f, 0.0f, 0.0f});
```

That *"if it exists"* is really important, and means all references to `Entity`s through their  `EntityHandle`s have to be null-safe. You *can* also use `assert_get()` if you're in a situation where that `Entity` not existing means your program is in an invalid sate (inspired by Kotlin's [Not-null assertion operator](https://kotlinlang.org/docs/null-safety.html#not-null-assertion-operator)). I use this when iterating through children of both `Scene` and `Entity` since their children lists *should never* contain stale handles—removing the parent's handles is part of the procedure for deleting an `Entity`.

Since we reuse slots, how do we prevent a stale handle from pulling an unrelated `Entity`? Well, the `generation`! If you have the right `slot` index but the wrong `generation`, the `Scene` will still reject your handle.

```cpp
EntityHandle myEntHandle = /*some valid Entity*/;
requestDestroy(myEntHandle);

// On the next tick after the deletion queue has been run
Entity* myEnt = scene.get(myEntHandle); // myEnt = nullptr
```

To create an `Entity`, you run
```cpp
create<EntityClass>(/* Args for this constructor */);
```

To create with a parent, you run
```cpp
createParent<EntityClass>(desiredParentHandle, /* Args for this constructor */);
```

And like you saw before, deleting an `Entity` uses
```cpp
requestDestroy(myEntHandle);
```

Deletion and Creation are deferred and placed in their respective queues, which are handled outside the logic routine where this can ruin everything. What's cool about deletion requests specifically is that if the entity you wanted to delete has children, `requestDestroy()` is run on their children first (applies recursively), meaning there will never be orphaned `Entity`s causing memory leaks. Separate requests to delete a child's parent first and delete the child indivudually afterward will only create duplicate requests that `flushDestroyRequests()` will ignore because the `EntityHandle`s are stale.

I'm not quite happy with this system. The way creation requests are deferred means that `create<>()` and `createParent<>()` can never return an `EntityHandle` an `Entity`-derived class could use as a more stable reference if you ever wanted to emulate having an `Entity` as a member diretctly. I would love to update this system such that the create functions can reserve a handle to return, but I don't know how to do that and ran out of time. As much as I want to finish this engine, I would probably be better off moving to Godot for the game itself.

## Entity
An `Entity` is the base class for all objects in the scene. In fact, the `Object` class we use is an `Entity` (to future-proof other kinds of non-model `Entity`s existing in the future, making multiple `PointLight`s and then tying them to parents).

`Entity`s also have overridable `draw()` and `logic()` functions to handle how they are drawn on screen and steady per-frame logic. This is separate from the base-only `_do_draw()` and `_do_logic()` functions which recurse throughout the Scene tree running logic as well as handling matrix stacking.

## How Frames Work
Since I don't hate myself enough to make this engine multi-threaded (the third-party libraries notwithstaning), everything runs in specific phases in the window loop.

1. Check if paused. If so, do only steps 10 and 12.
2. Calculate pause-offset global time
3. Calculate the frame delta
4. Handle all events
5. Handle `Scene` logic
6. Handle creation requests
7. Handle destruction requests
8. Draw to the screen
9. Draw the HUD
10. Handle per-frame inputs
11. Swap display buffers
12. Poll GLFW events.

```cpp
// main.cpp
while (!glfwWindowShouldClose(window)) {
    if (!paused) {
        float currentFrame = static_cast<float>(getTime());
        delta = currentFrame - lastFrame;
        lastFrame = currentFrame;
        eventQueue.process();
        scene->logic(currentFrame, delta);
        scene->flushCreateRequests();
        scene->flushDestroyRequests();
        display(window, currentFrame, nullptr);
        if (!hideHUD) imguiDisp(window, currentFrame);
    }
    frameDispatch(window, delta);
    if(!paused) glfwSwapBuffers(window);
    glfwPollEvents();
}
```

## A Brief Aside on Events
To do proper game stuff, an event handler is absolutely required. And so, my time-strapped self found the eventpp library and imported it.

Events run in a queue, and are subscribe to through the `subscribeEvent<EventType>(EVENT_ENUM, callback)` pattern you see. We always pass an `EventArgs` class or derivative to represent the args of the event. When an event fires, the queue doesn't call our callback directly. Instead, it calls a wrapper function containing that function, which checks if the `EntityHandle` exists before running the function. Events allow entities to alter their behavior when events happen.

All of the `AnimatedObjs` will speed up whenever the player scores and the bigger the score, the faster they go.

```cpp
// captilegame.hpp
void setMultiplier(double frameDelta) {
    if (actionTimer > 0.0) {
        actionTimer -= frameDelta;
        if (actionTimer <= 0.0) {
            actionTimer = 0.0;
            targetMultiplier = 1.0f;
        }
    }
    
    // Smoothly accelerate toward the current event response, then return to baseline.
    float blend = 1.0f - std::exp(-ACCEL_RATE * static_cast<float>(frameDelta));
    speedMultiplier += (targetMultiplier - speedMultiplier) * blend;
}

// captile_game.hpp
subscribeEvent<EventScore>(SCORE, [this](const EventScore& ev) {
    float newTarget = 1.0f;
    switch (ev.size) {
        case EventScore::SMALL:
            newTarget = 1.25f;
            break;
        case EventScore::MEDIUM:
            newTarget = 1.50f;
            break;
        case EventScore::BIG:
            newTarget = 7.0f;
            break;
        case EventScore::HUGE:
            newTarget = 12.0f;
            break;
    }

    // Larger scores make it spin faster; smaller scores never make it spin slower.
    targetMultiplier = std::max(targetMultiplier, newTarget);
    actionTimer = ACTION_DURATION;
});

subscribeEvent<EventBomb>(CAPBOMB, [this](const EventBomb&) {
    targetMultiplier = 1.0f;
    actionTimer = 0.0;
});
```

# Loading Shaders
Shaders are held in a unified `Shader` class. A `Shader` is the RAII representation of an OpenGL shader. It is also what it is passed around into objects to get their desired results without having a bunch of copies of the same shader.

```cpp
// shader.hpp
class Shader {
   protected:
    /*-------- MEMBER VARIABLES ---------------------------------------------*/
    GLint _mLoc;  //!< The internal ID of the Model Matrix uniform

    GLuint _vProgLoc;   //!< The internal ID of the Vertex Shader program
    GLuint _fProgLoc;   //!< The internal ID of the Fragment Shader program
    GLuint _vfProgLoc;  //!< The internal ID of the compiled Shader
    /*-----------------------------------------------------------------------*/

    Shader(const char* vertPath, const char* fragPath);

   public:
    /*-------- MEMBER FUNCTION PROTOTYPES -----------------------------------*/
    ~Shader();

    GLint mLoc() const;
    GLuint progLoc() const;

    void sendM(const glm::mat4&) const;

    /// @brief Tells OpenGL to switch to this shader.
    virtual void use() const = 0;

    // Disable copy constructor/assignment to prevent double-freeing GPU handles
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    /*-----------------------------------------------------------------------*/
};
```

The `LitShader` is a derivative of `Shader` with all the fun lighting stuff

```cpp
// shader.hpp

/// @brief A shader that accepts light and texture as parameters.
class LitShader : public Shader {
   protected:
    /*-------- MEMBER VARIABLES ---------------------------------------------*/
    GLint _ambLoc;     //!< The internal ID of the Light Ambience uniform
    GLint _lPosLoc;    //!< The internal ID of the Light Position uniform
    GLint _diffLoc;    //!< The internal ID of the Light Diffusion uniform
    GLint _specLoc;    //!< The internal ID of the Light Spectral uniform
    GLint _shineLoc;   //!< The internal ID of the Object Shininess uniform
    GLint _colLoc;     //!< The internal ID of the Object Color uniform
    GLint _useTexLoc;  //!< The internal ID of the uniform telling GL what texture to use
    GLint _texLoc;     //!< The internal ID of the Texture Coordinates buffer object
    /*=======================================================================*/

   public:
    /*-------- MEMBER FUNCTIONS ---------------------------------------------*/
    LitShader(const char* vertPath, const char* fragPath);

    /// @brief Tells OpenGL to switch to this shader.
    void use() const override = 0;

    void sendTex(GLuint texID) const;
    void sendCol(const glm::vec3&) const;
    void sendN(const glm::mat3&) const;
    void sendLight(const PointLight& l, const glm::mat4& v) const;
    void sendLight(const glm::vec3& pos, const glm::vec3& amb, const glm::vec3& diff, const glm::vec3& spec, const glm::mat4& view) const;

    void sendShine(const float) const;
    /*-----------------------------------------------------------------------*/

    /*-------- DISABLE COPY AND ASSIGNMENT CONSTRUCTORS ---------------------*/
    LitShader(const LitShader&) = delete;
    LitShader& operator=(const LitShader&) = delete;
    /*-----------------------------------------------------------------------*/
};
```

The `PhongShader` simply is the representation of a the Phong shader program. Flat and Gouraud could be used, but their GLSL hasn't been updated to fit the new UBO stuff. 

## Using Shaders
The `Shader` interface is set up in a way such that `Objects` never have to interact with GL directly, they can just call their bound `Shader`.

```cpp
// object.cpp
void Object::draw(double currentTime, const glm::mat4& stk) const {
    if (shader != nullptr) {
        shader->use();
        shader->sendM(stk * modelMatrix * getInitialTransform());
        shader->sendCol(color);
        shader->sendTex((tex != nullptr) ? tex->texID() : 0);
        shader->sendShine(shininess);
    }

    _model->drawModel();
}
```

These functions `Shader` members send stuff to GL directly

```cpp
// shader.cpp
void Shader::sendM(const glm::mat4& m) const {
    glUniformMatrix4fv(_mLoc, 1, GL_FALSE, glm::value_ptr(m));
}
```

# Transforms
This system uses a hybrid of absolute stored positions and the standard matrix transforms, which are all stored in `Entity`. 
```cpp
// entity.hpp
class Entity{
/* snip */
    glm::vec3 _absPos{0.0f};  //!< Absolute world-space position.
    // I will not pretend I know how the hell this works. In fact, my code will
    // do its best to not interact with this eldritch abomination of
    // mathematics we signed our souls away in order to solve gimball lock.
    glm::quat _absRot{1.0f, 0.0f, 0.0f, 0.0f};  //!< Absolute world-space orientation quaternion.
    glm::vec3 _absScale{1.0f};                  //!< Absolute world-space scale.
    
/* snip */

glm::mat4 modelMatrix{1.0f};    //!< Local-to-world 
}
```

The "absolute" TRS values (they're still relative to the parent due to matrix stacking) persist through `resetTransform()` calls.

## Matrix Stacking
Matrix stacking is implemented through the `Entity`'s `_do_draw()` function, which passes matrix stacking through the call stack, as well as iterating through children all children
and passing the matrix we got from the stack as an argument multiplied with our own transformations.

```cpp
//entity.cpp
void Entity::_do_draw(double currentTime, const glm::mat4& stk) {
    draw(currentTime, stk);
    for (EntityHandle child : _children) {
        scene.assert_get(child)->_do_draw(currentTime, stk * modelMatrix * getInitialTransform());
    }
}
```

The hirearchy is as follows
```
Dragon Egg
    Sphere 1
        Teapot
    Sphere 2
        Turtle
            Clownfish
```

### Animations Used
**Dragon Egg:** Spins around
**Sphere 1:** Moves back and forth on the x-axis
**Sphere 2:** Moves back and forth on the x-axis, but starts moving the oppsoite direction
**Teapot:** Orbits the sphere
**Turtle:** Orbits the sphere
**Clownfish:** Orbits the turtle

# Camera and Keyboard Controls
Camera and keyboard controls work the same way they always did. I found no need to change them. Key callbacks are handled in the now inappropriately-named eventDispatch.

```cpp
// control.cpp
void eventDispatch(
    GLFWwindow* window,
    int key,
    int scancode,
    int action,
    int mods) {
    if (action == GLFW_PRESS)
        switch (key) {
            /*-------- PAUSE ANIMATION --------------------------------------*/
            case GLFW_KEY_P:
                pause();
                break;
            /*-------- TOGGLE MOUSE LOOK ------------------------------------*/
            case GLFW_KEY_M:
                mouseLookEnabled = !mouseLookEnabled;
                if (mouseLookEnabled) {
                    std::cout << "Mouse-look: ENABLED" << std::endl;
                    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
                    firstMouse = true;  // prevent jump when re-enabling
                } else {
                    std::cout << "Mouse-look: DISABLED" << std::endl;
                    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
                }
                break;
            /*-------- SHOW/HIDE HUD ---------------------------------------*/
            case GLFW_KEY_E:
                hideHUD = !hideHUD;
                if (hideHUD) {
                    std::cout << "Hid HUD" << std::endl;
                } else {
                    std::cout << "Unhid HUD" << std::endl;
                }
                break;
            /*-------- DUMP POSITION AND FACING -----------------------------*/
            case GLFW_KEY_X:
                if (cam)
                    std::cout << "Position: " << cam->getPos().x << ", " << cam->getPos().y << ", " << cam->getPos().z << std::endl
                              << "Facing: " << cam->getDirect().x << ", " << cam->getDirect().y << ", " << cam->getDirect().z << std::endl;
                else
                    std::cout << "No Camera" << std::endl;
                break;
            /*---------------------------------------------------------------*/
        }
}
```

Freecam mouse look, while not great for a cursor based game and only here to meet the requirements, is done through the `mouse_callback()`
```cpp
// control.cpp
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn) {
    if (!mouseLookEnabled || !cam) {
        return;
    }

    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;  // reversed

    lastX = xpos;
    lastY = ypos;

    xoffset *= mouseSensitivity;
    yoffset *= mouseSensitivity;
    cam->rotate(xoffset, yoffset);
}
```

The camera is assigned to control.cpp through its `setCamera` function, which sets the file-global `Camera* cam`.

```cpp
void setCamera(Camera* inCam) {
    cam = inCam;
}
```

No camera? No problem. All camera functions are null safe.

Pausing works with the P key, and sets the pause variable

```cpp
// control.cpp
void pause() {
    if (!paused) {
        pauseStart = glfwGetTime();
        paused = true;
        std::cout << T_ACT << "Paused at " << pauseStart << T_R << std::endl;
    } else {
        paused = false;
        pauseTotal += glfwGetTime() - pauseStart;
        std::cout << T_ACT << "Unpaused at " << pauseTotal << T_R << std::endl;
    }
};
```

And `getTime()` compensates for the pause time
```cpp
//control.cpp
double getTime() {
    assert(!paused);  // DO NOT CALL THIS FUNCTION WHILE PAUSED!

    assert(glfwGetTime() - pauseTotal >= 0);  // WHY IS THE TOTAL PAUSE TIME LONGER THAN THE PROGRAM HAS BEEN RUNNING?

    /*-------- UNPAUSED, SEND PAUSE-COMPENSATED TIME ------------------------*/
    return glfwGetTime() - pauseTotal;
    /*-----------------------------------------------------------------------*/
}
```

# UI
I needed a good UI to use with my game, which is an arcade-style game. For this, I used Dear ImGUI. This library allowed me to overlay a UI right on top of my game, and would render mostly independently. The code lives in *captilegameui.cpp*, and it is a mess. The key points to pull out are that buttons the game labels the buttons whenever tiles are rolled or captured, and that each button, when clicked, will fire an `EventClick` event for my game scene to handle.

```cpp
// captilegameui.cpp
CaptileGameHUD::CaptileGameHUD() {
    for (int col = 0; col < kGridCols; ++col) {
        for (int row = 0; row < kGridRows; ++row) {
            Button& btn = tiles[col][row].button;
            char idBuf[32];
            std::snprintf(idBuf, sizeof(idBuf), "###tile_%d_%d", col, row);
            btn.id = idBuf;
            btn.label = "";
            btn.color = ImVec4(0.22f, 0.25f, 0.31f, 1.0f);
            btn.onClick = [col,row]{ eventQueue.enqueue(CLICK, std::make_shared<const EventClick>(col,row)); };
        }
    }
}
```

Score is nice though. I managed to get a fading effect working with it.

# Lighting
My engine uses a simple lighting system that currently only supports point lights. They are held in the `PointLight` class. Like `Objects` I'll talk about later, `PointLight` doesn't interact with GL at all. To send a PointLight to GL, it is first converted to a `LightUBO` struct using its `PointLight::pack()`, which is then sent to the UBO in `sendLight()`.

```cpp
void sendLight(const PointLight& l, const glm::mat4& v) {
    // Set up the UBOs if they weren't already.
    if (_lightUBO == 0) initUBOs();
    
    LightUBO data = l.pack();
    data.pos = glm::vec3(v * glm::vec4(l.pos(), 1.0f));

    glBindBuffer(GL_UNIFORM_BUFFER, _lightUBO);
    glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(LightUBO), &data);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}
```

# Loading Data
The first thing I noticed when messing around with my Entity/Scene was that whenever a model or texture had to be loaded, there would be a massive lag spike whenever it did. Additionally, having multiple duplicates of models and textures was a waste of memory.

This is where, inspired by the `AudioEngine`, I created a `ModelRegistry` and `TextureRegistry`.

Each registry parents a `Model` and `Texture` object respectively as constant shared pointers. When you want to load something, you tell the registry to load it.

```cpp
modelRegistry.registerModel("boat", "assets/mdl/rowboat.obj");
textureRegistry.registerTexture("boat", "assets/tex/rowboat.jpg");
create<Rowboat>();
```

To get a reference to the object, use the `getXXXX()` functions
```cpp
std::shared_ptr<const Model> mdl = modelRegistry.getModel("boat");
std::shared_ptr<const Texture> tex = textureRegistry.getTexture("boat");
```

A non-existent registry entry returns `nullptr`.

The stored objects have a constant string name parameter that is stored and referred to.

This also means that `Entity`s and `Scene`s are no longer responsible for maintaining the lifetime of these objects, but also means that models and textures can be shared between Objects. Neat.

# UBOs
UBOs were very hacked-together towards the end. Fortunately, not much had to change since my RAII classes are responsible for everyhing! That's called good design!

The UBO indices are declared in the top of shader.hpp and defined in shader.cpp. They are loaded when `initUBOs()` is called.

Data is sent to the UBOs in the main display loop as seen above, and the only changes I had to make to Object are removing the redundant projection matrix, view matrix, and light values.

The draw calls alone went from
```cpp
void draw(double currentTime, const glm::mat4& view, const glm::mat4& projection, const PointLight& light, const glm::mat4& = glm::mat4{1.0f}) const override;
```
to
```cpp
void draw(double currentTime, const glm::mat4& = glm::mat4{1.0f}) const override;
```

Cutting out all the unwanted stuff was very important.
