#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include "shader.h"

constexpr int windowWidth = 800;
constexpr int windowHeight = 600;
constexpr int textureWidth = 16;
constexpr int textureHeight = 16;
constexpr glm::vec3 worldUp{0.0f, 1.0f, 0.0f};

double cursorLastX = 0.0;
double cursorLastY = 0.0;
bool firstMouse = true;
float yaw = -90.0f;
float pitch = 0.0f;
float fov = 45.f;

struct Camera {
    glm::vec3 cameraPos;
    glm::vec3 cameraFront;
    glm::vec3 cameraUp;

    Camera(const glm::vec3& position, const glm::vec3& front)
        : cameraPos(position), cameraFront(front),
          cameraUp(glm::normalize(glm::cross(glm::cross(front, worldUp), front))) {}
};

Camera camera({0.0f, 0.0f, 3.0f}, {0.0f, 0.0f, -1.0f});

void framebufferSizeCallback(GLFWwindow*, int width, int height)
{
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window, Camera& camera, float deltaTime)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    const float cameraSpeed = 2.5f * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.cameraPos += cameraSpeed * camera.cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.cameraPos -= cameraSpeed * camera.cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.cameraPos -= glm::normalize(glm::cross(camera.cameraFront, worldUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.cameraPos += glm::normalize(glm::cross(camera.cameraFront, worldUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        camera.cameraPos += camera.cameraUp * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
        camera.cameraPos -= camera.cameraUp * cameraSpeed;
}

enum PT : GLuint{ // Pumpkin block texture types
    FACE,
    SIDE,
    TOP_BOTTOM
};

struct Vertex {
    glm::vec3 position;
    glm::vec2 uv;
    PT mId;
    glm::vec3 normal;
};

Vertex vertices[] = {
    {glm::vec3{-0.5f, -0.5f, -0.5f},  glm::vec2{0.0f, 0.0f}, PT::SIDE, glm::vec3{0.0f, 0.0f, -1.0f}},
    {glm::vec3{ 0.5f, -0.5f, -0.5f},  glm::vec2{1.0f, 0.0f}, PT::SIDE, glm::vec3{0.0f, 0.0f, -1.0f}},
    {glm::vec3{ 0.5f,  0.5f, -0.5f},  glm::vec2{1.0f, 1.0f}, PT::SIDE, glm::vec3{0.0f, 0.0f, -1.0f}},
    {glm::vec3{ 0.5f,  0.5f, -0.5f},  glm::vec2{1.0f, 1.0f}, PT::SIDE, glm::vec3{0.0f, 0.0f, -1.0f}},
    {glm::vec3{-0.5f,  0.5f, -0.5f},  glm::vec2{0.0f, 1.0f}, PT::SIDE, glm::vec3{0.0f, 0.0f, -1.0f}},
    {glm::vec3{-0.5f, -0.5f, -0.5f},  glm::vec2{0.0f, 0.0f}, PT::SIDE, glm::vec3{0.0f, 0.0f, -1.0f}},

    {glm::vec3{-0.5f, -0.5f,  0.5f},  glm::vec2{0.0f, 0.0f}, PT::FACE, glm::vec3{0.0f, 0.0f, 1.0f}},
    {glm::vec3{ 0.5f, -0.5f,  0.5f},  glm::vec2{1.0f, 0.0f}, PT::FACE, glm::vec3{0.0f, 0.0f, 1.0f}},
    {glm::vec3{ 0.5f,  0.5f,  0.5f},  glm::vec2{1.0f, 1.0f}, PT::FACE, glm::vec3{0.0f, 0.0f, 1.0f}},
    {glm::vec3{ 0.5f,  0.5f,  0.5f},  glm::vec2{1.0f, 1.0f}, PT::FACE, glm::vec3{0.0f, 0.0f, 1.0f}},
    {glm::vec3{-0.5f,  0.5f,  0.5f},  glm::vec2{0.0f, 1.0f}, PT::FACE, glm::vec3{0.0f, 0.0f, 1.0f}},
    {glm::vec3{-0.5f, -0.5f,  0.5f},  glm::vec2{0.0f, 0.0f}, PT::FACE, glm::vec3{0.0f, 0.0f, 1.0f}},

    {glm::vec3{-0.5f,  0.5f,  0.5f},  glm::vec2{1.0f, 1.0f}, PT::SIDE, glm::vec3{-1.0f, 0.0f, 0.0f}},
    {glm::vec3{-0.5f,  0.5f, -0.5f},  glm::vec2{0.0f, 1.0f}, PT::SIDE, glm::vec3{-1.0f, 0.0f, 0.0f}},
    {glm::vec3{-0.5f, -0.5f, -0.5f},  glm::vec2{0.0f, 0.0f}, PT::SIDE, glm::vec3{-1.0f, 0.0f, 0.0f}},
    {glm::vec3{-0.5f, -0.5f, -0.5f},  glm::vec2{0.0f, 0.0f}, PT::SIDE, glm::vec3{-1.0f, 0.0f, 0.0f}},
    {glm::vec3{-0.5f, -0.5f,  0.5f},  glm::vec2{1.0f, 0.0f}, PT::SIDE, glm::vec3{-1.0f, 0.0f, 0.0f}},
    {glm::vec3{-0.5f,  0.5f,  0.5f},  glm::vec2{1.0f, 1.0f}, PT::SIDE, glm::vec3{-1.0f, 0.0f, 0.0f}},

    {glm::vec3{0.5f,  0.5f,  0.5f},   glm::vec2{0.0f, 1.0f}, PT::SIDE, glm::vec3{1.0f, 0.0f, 0.0f}},
    {glm::vec3{ 0.5f,  0.5f, -0.5f},  glm::vec2{1.0f, 1.0f}, PT::SIDE, glm::vec3{1.0f, 0.0f, 0.0f}},
    {glm::vec3{ 0.5f, -0.5f, -0.5f},  glm::vec2{1.0f, 0.0f}, PT::SIDE, glm::vec3{1.0f, 0.0f, 0.0f}},
    {glm::vec3{ 0.5f, -0.5f, -0.5f},  glm::vec2{1.0f, 0.0f}, PT::SIDE, glm::vec3{1.0f, 0.0f, 0.0f}},
    {glm::vec3{ 0.5f, -0.5f,  0.5f},  glm::vec2{0.0f, 0.0f}, PT::SIDE, glm::vec3{1.0f, 0.0f, 0.0f}},
    {glm::vec3{ 0.5f,  0.5f,  0.5f},  glm::vec2{0.0f, 1.0f}, PT::SIDE, glm::vec3{1.0f, 0.0f, 0.0f}},

    {glm::vec3{-0.5f, -0.5f, -0.5f},  glm::vec2{1.0f, 1.0f}, PT::TOP_BOTTOM, glm::vec3{0.0f, -1.0f, 0.0f}},
    {glm::vec3{ 0.5f, -0.5f, -0.5f},  glm::vec2{1.0f, 0.0f}, PT::TOP_BOTTOM, glm::vec3{0.0f, -1.0f, 0.0f}},
    {glm::vec3{ 0.5f, -0.5f,  0.5f},  glm::vec2{0.0f, 0.0f}, PT::TOP_BOTTOM, glm::vec3{0.0f, -1.0f, 0.0f}},
    {glm::vec3{ 0.5f, -0.5f,  0.5f},  glm::vec2{0.0f, 0.0f}, PT::TOP_BOTTOM, glm::vec3{0.0f, -1.0f, 0.0f}},
    {glm::vec3{-0.5f, -0.5f,  0.5f},  glm::vec2{0.0f, 1.0f}, PT::TOP_BOTTOM, glm::vec3{0.0f, -1.0f, 0.0f}},
    {glm::vec3{-0.5f, -0.5f, -0.5f},  glm::vec2{1.0f, 1.0f}, PT::TOP_BOTTOM, glm::vec3{0.0f, -1.0f, 0.0f}},

    {glm::vec3{-0.5f,  0.5f, -0.5f},  glm::vec2{0.0f, 1.0f}, PT::TOP_BOTTOM, glm::vec3{0.0f, 1.0f, 0.0f}},
    {glm::vec3{ 0.5f,  0.5f, -0.5f},  glm::vec2{1.0f, 1.0f}, PT::TOP_BOTTOM, glm::vec3{0.0f, 1.0f, 0.0f}},
    {glm::vec3{ 0.5f,  0.5f,  0.5f},  glm::vec2{1.0f, 0.0f}, PT::TOP_BOTTOM, glm::vec3{0.0f, 1.0f, 0.0f}},
    {glm::vec3{ 0.5f,  0.5f,  0.5f},  glm::vec2{1.0f, 0.0f}, PT::TOP_BOTTOM, glm::vec3{0.0f, 1.0f, 0.0f}},
    {glm::vec3{-0.5f,  0.5f,  0.5f},  glm::vec2{0.0f, 0.0f}, PT::TOP_BOTTOM, glm::vec3{0.0f, 1.0f, 0.0f}},
    {glm::vec3{-0.5f,  0.5f, -0.5f},  glm::vec2{0.0f, 1.0f}, PT::TOP_BOTTOM, glm::vec3{0.0f, 1.0f, 0.0f}}
};

const glm::vec3 cubePositions[] = {
    glm::vec3( 0.0f,  0.0f,  0.0f),
    glm::vec3( 2.0f,  5.0f, -15.0f),
    glm::vec3(-1.5f, -2.2f, -2.5f),
    glm::vec3(-3.8f, -2.0f, -12.3f),
    glm::vec3( 2.4f, -0.4f, -3.5f),
    glm::vec3(-1.7f,  3.0f, -7.5f),
    glm::vec3( 1.3f, -2.0f, -2.5f),
    glm::vec3( 1.5f,  2.0f, -2.5f),
    glm::vec3( 1.5f,  0.2f, -1.5f),
    glm::vec3(-1.3f,  1.0f, -1.5f)
};

GLuint loadTextureArray()
{
    const std::array<const char*, 3> textureNames{
        "assets/carved_pumpkin.png", "assets/pumpkin_side.png", "assets/pumpkin_top.png"
    };

    GLuint texture = 0;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D_ARRAY, texture);
    glTexStorage3D(GL_TEXTURE_2D_ARRAY, 1, GL_RGB8, textureWidth, textureHeight,
                   static_cast<GLsizei>(textureNames.size()));

    stbi_set_flip_vertically_on_load(true);

    for (std::size_t layer = 0; layer < textureNames.size(); ++layer)
    {
        int width = 0;
        int height = 0;
        int channels = 0;
        unsigned char* pixels = stbi_load(textureNames[layer], &width, &height, &channels, 0);

        if (!pixels || width != textureWidth || height != textureHeight || channels != 3)
        {
            std::cerr << "Invalid 16x16 RGB texture: " << textureNames[layer] << '\n';
            stbi_image_free(pixels);
            glDeleteTextures(1, &texture);
            return 0;
        }

        glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, static_cast<GLint>(layer),
                        textureWidth, textureHeight, 1, GL_RGB, GL_UNSIGNED_BYTE, pixels);
        stbi_image_free(pixels);
    }

    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    return texture;
}

void mouse_callback(GLFWwindow*, double xpos, double ypos) {
    if (firstMouse)
    {
        cursorLastX = xpos;
        cursorLastY = ypos;
        firstMouse = false;
    }

    float xoffset = static_cast<float>(xpos - cursorLastX);
    float yoffset = static_cast<float>(cursorLastY - ypos);
    cursorLastX = xpos;
    cursorLastY = ypos;

    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw   += xoffset;
    pitch += yoffset;

    if(pitch > 89.0f)
        pitch = 89.0f;
    if(pitch < -89.0f)
        pitch = -89.0f;

    glm::vec3 direction;
    direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    direction.y = sin(glm::radians(pitch));
    direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

    camera.cameraFront = glm::normalize(direction);
    const glm::vec3 right = glm::normalize(glm::cross(camera.cameraFront, worldUp));
    camera.cameraUp = glm::normalize(glm::cross(right, camera.cameraFront));
}  

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    (void)window;
    (void)xoffset;

    fov -= static_cast<float>(yoffset);
    if (fov < 1.0f)
        fov = 1.0f;
    if (fov > 45.0f)
        fov = 45.0f; 
}

int main()
{
    if (!glfwInit())
        return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(windowWidth, windowHeight, "LearnOpenGL", nullptr, nullptr);
    if (window == nullptr)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); 

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    if (!gladLoadGL(glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    int framebufferWidth = 0;
    int framebufferHeight = 0;
    glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
    glViewport(0, 0, framebufferWidth, framebufferHeight);

    cursorLastX = framebufferWidth / 2.0;
    cursorLastY = framebufferHeight / 2.0;

    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    glEnable(GL_DEPTH_TEST);

    GLuint vao = 0;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    GLuint vbo = 0;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));
    glEnableVertexAttribArray(1);
    glVertexAttribIPointer(2, 1, GL_UNSIGNED_INT, sizeof(Vertex), (void*)offsetof(Vertex, mId));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(3);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    const GLuint texture = loadTextureArray();
    if (!texture)
    {
        glDeleteBuffers(1, &vbo);
        glDeleteVertexArrays(1, &vao);
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    Shader shader("shaders/vertex.vert", "shaders/fragment.frag");
    shader.use();
    shader.setInt("texture1", 0);

    float lastFrame = 0.0f;
    while (!glfwWindowShouldClose(window))
    {
        const float currentFrame = static_cast<float>(glfwGetTime());
        const float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window, camera, deltaTime);

        glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
        if (framebufferWidth == 0 || framebufferHeight == 0)
        {
            glfwWaitEvents();
            continue;
        }

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        const glm::mat4 view = glm::lookAt(camera.cameraPos, camera.cameraPos + camera.cameraFront, worldUp);
        const glm::mat4 projection = glm::perspective(
            glm::radians(fov), static_cast<float>(framebufferWidth) / framebufferHeight,
            0.1f, 100.0f);

        shader.use();
        shader.setMatrix4f("view", view);
        shader.setMatrix4f("projection", projection);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D_ARRAY, texture);
        glBindVertexArray(vao);
        for (const glm::vec3& position : cubePositions)
        {
            glm::mat4 model = glm::translate(glm::mat4(1.0f), position);
            if (position != glm::vec3(0.0f)) // a zero-length axis would turn the matrix into NaN
                model = glm::rotate(model, glm::radians(15.f), position);
            shader.setMatrix4f("model", model);
            glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(std::size(vertices)));
        }
        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteTextures(1, &texture);
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
