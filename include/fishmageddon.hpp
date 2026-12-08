#include <iostream>

#include "audioengine.hpp"
#include "camera.hpp"
#include "entity.hpp"
#include "light.hpp"
#include "model_registry.hpp"
#include "object.hpp"
#include "shader.hpp"
#include "texture_registry.hpp"

#define FISHRATE 0.25f

class Projectile : public Object {
    float spawnTime;
    glm::vec3 direction;

   public:
    Projectile(double spawnT, const std::string& name, const std::string& objName, const std::string& texture) : Object(name, objName, shaderRegistry.phongShader.get(), texture) {
        setShininess(100.0f);
        direction = glm::vec3(
            2 * static_cast<float>(rand()) / static_cast<float>(RAND_MAX) - 1,
            2 * static_cast<float>(rand()) / static_cast<float>(RAND_MAX) - 1,
            static_cast<float>(rand()) / static_cast<float>(RAND_MAX) - 1);
        spawnTime = spawnT;
    };

    virtual void onCreate(Scene&) = 0;

    void logic(double time, double delta) override {
        moveAlong(direction, 3 * delta);

        if (time > spawnTime + 10.0f)
            scene.requestDestroy(selfHandle());
    };
};

class TamosPlush : public Projectile {
   public:
    TamosPlush(double spawnT) : Projectile(spawnT, "Tamos Plush", "plush", "plush") {
        setColor(HEX2GL(0xf62225));
    }

    void onCreate(Scene&) override {
        scene.getAudioEngine()->playEffect("bauie");
    }
};

class Clownfish : public Projectile {
   public:
    Clownfish(double spawnT) : Projectile(spawnT, "clownfish", "clownfish", "clownfish") {
        setColor(HEX2GL(0xf60000));
        scale(5.0f);
    }

    void onCreate(Scene&) override {
        scene.getAudioEngine()->playEffect("fish");
    }
};

class FishCube : public Object {
    float next = 0.0f;
    bool fishtime = false;

   public:
    FishCube() : Object("unnamed FishCube", "cube", shaderRegistry.phongShader.get(), "tamos") {
        setShininess(100);
    }

    void onCreate(Scene&) override {
        subscribeEvent<EventFishTost>(FISH, [this](const EventFishTost& ev) {
            if (ev.fishMode == 2) {
                fishtime = true;
                std::cout << "FISH ENGAGED" << std::endl;
            }
            if (ev.fishMode == 1) {
                std::cout << "FISH DISENGAGED" << std::endl;
                fishtime = false;
            }
        });
    }

    void logic(double time, double delta) override {
        rotate(delta * 20, glm::vec3(1.0f, 1.0f, 0.0f));
        if (time > next && fishtime) {
            next = time + FISHRATE;
            if (rand() % 10 == 1)
                scene.create<TamosPlush>(time);
            else
                scene.create<Clownfish>(time);
        }
    }
};

/// @brief A class to put my model sharing code to the test! Spawns a fish
/// every quarter second.
class Fishmageddon : public Scene {
   public:
    Camera cam;
    PointLight l;
    Fishmageddon(std::shared_ptr<AudioEngine> audio) : Scene(audio) {
        modelRegistry.registerModel("plush", "../models/tamosPlush.obj");
        modelRegistry.registerModel("clownfish", "../models/clownfish.obj");
        modelRegistry.registerModel("cube", "../models/tamosCube.obj");

        textureRegistry.registerTexture("plush", "../models/tamosPlush.png");
        textureRegistry.registerTexture("clownfish", "../models/clownfish.jpg");
        textureRegistry.registerTexture("tamos", "../models/tamos.png");

        _audioEngine->registerEffect("fish", "/home/LaserBread/Music/Soundboard/Fish.mp3", 32);
        _audioEngine->registerEffect("bauie", "/home/LaserBread/Music/Soundboard/Bauieeeeeee.mp3", 32);

        l = PointLight(glm::vec3(5.0f), glm::vec3(0.60f, 0.3f, 0.3f), glm::vec3(2.0f, 0.9f, 0.9f), glm::vec3(0.8f, 0.4f, 0.5f), glm::vec3(0.5f, 0.03f, 0.003f));

        create<FishCube>();
    };
};
