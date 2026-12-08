/*
#pragma once

#include "entity.hpp"
#include "model_registry.hpp"
#include "audioengine.hpp"
#include "object.hpp"
#include "camera.hpp"
#include "events.h"
#include <random>

class FishBall : public Object{
    float spawnTime;
    glm::vec3 direction;
    public:
    FishBall(double spawnT): Object("unnamed FishBall", "sphere",shaderRegistry.phongShader.get(),"../models/tamos.png"){
        setShininess(100.0f);
        direction = glm::vec3(
            static_cast <float> (rand()) / static_cast <float> (RAND_MAX),
            static_cast <float> (rand()) / static_cast <float> (RAND_MAX),
            static_cast <float> (rand()) / static_cast <float> (RAND_MAX)
        );
        spawnTime = spawnT;
    };

    void onCreate(Scene&) override {
        subscribeEvent<EventFishTost>(FISH, [this](const EventFishTost& ev) {
            std::cout << name << " received FISH event with mode " << ev.fishMode << "\n";
        });
    }

    void logic(double time, double delta) override{
        moveAlong(direction, 3*delta);

        if(time > spawnTime + 30.0f)
            scene.requestDestroy(selfHandle());
    };
};

class FishCube : public Object{
    float next = 0.0f;
    public:
    FishCube(): Object("unnamed FishCube", "cube", shaderRegistry.phongShader.get(), "../models/tamos.png"){
        setShininess(100);
    }

    void logic(double time, double delta) override{
        rotate(delta*20, glm::vec3(1.0f,1.0f,0.0f));
        if(time > next){
            next = time +20;
            scene.create<FishBall>(time);
            scene.getAudioEngine()->playEffect("fish");
        }
    }
};


// A test Entity that fires an event and deletes itself immediately afterward.
// Checks to see if the EventQueue properly handes destroyed objects
class MrExplodey : public Entity{
    public:
    MrExplodey():Entity("unnamed MrExplodey"){}
    void onCreate(Scene&) override {
        subscribeEvent<EventExplode>(EXPLODED, [this](const EventExplode& ev) {
            assert(false); // TEST FAILED
        });
    }

    void logic(double time, double delta) override {
        // Fire event
        eventQueue.enqueue(EXPLODED, std::make_shared<const EventExplode>(2));

        // Delete
        scene.requestDestroy(selfHandle());
    }
};

class Fishinator : public Scene{
    void event_exploded(EventExplode fish){
        std::cout << "Welp, there he goes!" << std::endl;
    };
    public:
    Camera cam;
    PointLight l;
    Fishinator(std::shared_ptr<AudioEngine> audio) : Scene(audio){
        modelRegistry.registerModel("cube","../models/tamosCube.obj");
        modelRegistry.registerModel("sphere","../models/sphere.obj");

        _audioEngine->registerEffect("fish", "/home/LaserBread/Music/Soundboard/Fish.mp3", 1);
        create<FishCube>();
        create<MrExplodey>();

        subscribeEvent<EventExplode>(EXPLODED, [this](const EventExplode& ev){
            event_exploded(ev);
        });
    };
};

// A Scene that immediately deletes itelf to test how the queue handles Scene transitions
class MrWorldExplodey : public Scene{
    void event_exploded(EventExplode fish){
        std::cout << "Welp, there he goes!" << std::endl;
    };

    public:
    Camera cam;
    PointLight l;
    MrWorldExplodey(std::shared_ptr<AudioEngine> audio) : Scene(audio){
        create<MrExplodey>();

        subscribeEvent<EventExplode>(EXPLODED, [this](const EventExplode& ev){
            event_exploded(ev);
        });
    };
};
*/
