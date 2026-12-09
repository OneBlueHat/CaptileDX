#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <soil2/SOIL2.h>  // For SOIL2

#include <cmath>
#include <fstream>
#include <glm/glm.hpp>  // Basic include for GLM
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <memory>
#include <random>
#include <string>

#include "animation.hpp"
#include "audioengine.hpp"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#include "camera.hpp"
#include "captilegame.hpp"
#include "color.h"
#include "control.hpp"
#include "entity.hpp"
#include "eventpp/eventqueue.h"
#include "imgui.h"
#include "inits.h"
#include "model.hpp"
#include "object.hpp"
#include "shader.hpp"
#include "ui.hpp"

/*======== GLOBALS ==========================================================*/
std::shared_ptr<AudioEngine> audio;

std::unique_ptr<CaptileGame> scene;
/*===========================================================================*/

/*======== INITIALIZE OPENGL ================================================*/
void init(GLFWwindow* window) {
    proj = glm::perspective(
        glm::radians(45.0f),  // FOV
        aspect,               // aspect ratio (hard-coded for now)
        0.1f,                 // near plane
        1000.0f               // far plane
    );
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    initUBOs();
    shaderRegistry.loadShaders();

    audio = std::make_shared<AudioEngine>();

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 410 core");
    loadFonts();

    scene = std::make_unique<CaptileGame>(audio);
}
/*===========================================================================*/
void imguiDisp(GLFWwindow* window, double frame) {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    scene->drawHud(frame);

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
/*======== DISPLAY ==========================================================*/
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
/*===========================================================================*/

/*======== MAIN =============================================================*/
int main() {
    std::cout << "Starting up\n";
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    /*-------- CREATE GLFW WINDOW -------------------------------------------*/
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);  // Needed for MacOS`
    GLFWwindow* window = glfwCreateWindow(windowWd, windowHt, "OpenGL Test", NULL, NULL);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        return -1;
    }
    /*-----------------------------------------------------------------------*/

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, whenWindowResized);
    setControls(window);

    if (startGlew() != 0) return 1;  // Try to start GLEW
    glfwSwapInterval(1);             // enables Vsync3

    init(window);

    setCamera(&scene->cam);
    /*-------- RUN PROGRAM --------------------------------------------------*/
    scene->flushCreateRequests();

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
    scene.reset();
    /*-----------------------------------------------------------------------*/

    /*-------- CLOSE PROGRAM ------------------------------------------------*/
    destroyUBOs();
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;

    /*-----------------------------------------------------------------------*/
}
/*===========================================================================*/