#define ASSETS_FOLDER "../../../assets/"


#include <iostream>
#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include "json/json.hpp"
int windowWidth = 800;
int windowHeight = 600;
#include "render/objects.cpp"

Camera camera;
double lastCursorX;
double lastCursorY;
double cursorX;
double cursorY;
double deltaX;
double deltaY;

void updateCursor(GLFWwindow* window)
{
	glfwGetCursorPos(window, &cursorX, &cursorY);
	deltaX = cursorX - lastCursorX;
	deltaY = lastCursorY - cursorY;
	lastCursorX = cursorX;
	lastCursorY = cursorY;
}
#include "render/window.cpp"

void processInput(GLFWwindow* window)
{
    float speed = 0.008f;
    updateCursor(window);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        camera.position.x += speed * glm::sin(glm::radians(camera.rotation.y));
        camera.position.z -= speed * glm::cos(glm::radians(camera.rotation.y));
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        camera.position.x -= speed * glm::sin(glm::radians(camera.rotation.y));
        camera.position.z += speed * glm::cos(glm::radians(camera.rotation.y));
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        camera.position.x -= speed * glm::cos(glm::radians(camera.rotation.y));
        camera.position.z -= speed * glm::sin(glm::radians(camera.rotation.y));
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        camera.position.x += speed * glm::cos(glm::radians(camera.rotation.y));
        camera.position.z += speed * glm::sin(glm::radians(camera.rotation.y));
    }
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        camera.position.y += speed;
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        camera.position.y -= speed;
    if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS)
            Billboard point(camera.position);
 
    camera.rotation.y += deltaX * 0.5f;
	camera.rotation.x -= deltaY * 0.5f;
}

int main()
{
    Window window("Quicksilver Engine");
    // VBO VBO(rectangleVBO, sizeof(rectangleVBO));
    // EBO EBO(rectangleEBO, sizeof(rectangleEBO));
    // VAO VAO(&VBO, &EBO);
    // Shader Shader;
    // Object rectangle(&Shader, &VAO);
    glActiveTexture(GL_TEXTURE0);
    Texture teapot("teapotNormals atlas.png");
    Billboard first(glm::vec3(0, 10, 0));
    Billboard second(glm::vec3(0, 0, 0));
    Billboard third(glm::vec3(0, 0, 5));
    glEnable(GL_DEPTH_TEST);
    while (!glfwWindowShouldClose(window.windowID))
    {
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        Renderable::renderAll(&camera);
		processInput(window.windowID);
		camera.updateView();
        
        glfwSwapBuffers(window.windowID);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}