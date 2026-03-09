#include <bits/stdc++.h>
#include "glad/glad.h"
#include "glfw/glfw3.h"

#define STB_IMAGE_IMPLEMENTATION

#include "stb_image.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

using namespace std;
using namespace glm;

float vertices[] = {
        //Vertex Coordinate   //Vertex Color            //Texture Coordinate
        0.5, 0.5, 0.5, 1.0, 1.0, 1.0, 1.0, 1.0,                   //front
        -0.5, 0.5, 0.5, 1.0, 1.0, 1.0, 0.0, 1.0,                  //front
        -0.5, -0.5, 0.5, 1.0, 1.0, 1.0, 0.0, 0.0,                  //front
        0.5, -0.5, 0.5, 1.0, 1.0, 1.0, 1.0, 0.0,                  //front

        0.5, 0.5, -0.5, 1.0, 1.0, 1.0, 1.0, 1.0,                   //top
        -0.5, 0.5, -0.5, 1.0, 1.0, 1.0, 0.0, 1.0,                   //top
        -0.5, 0.5, 0.5, 1.0, 1.0, 1.0, 0.0, 0.0,                   //top
        0.5, 0.5, 0.5, 1.0, 1.0, 1.0, 1.0, 0.0,                   //top

        -0.5, 0.5, 0.5, 0.75, 0.75, 0.75, 1.0, 1.0,                  //left
        -0.5, 0.5, -0.5, 0.75, 0.75, 0.75, 0.0, 1.0,                  //left
        -0.5, -0.5, -0.5, 0.75, 0.75, 0.75, 0.0, 0.0,                  //left
        -0.5, -0.5, 0.5, 0.75, 0.75, 0.75, 1.0, 0.0,                  //left

        0.5, 0.5, -0.5, 0.75, 0.75, 0.75, 1.0, 1.0,                  //right
        0.5, 0.5, 0.5, 0.75, 0.75, 0.75, 0.0, 1.0,                  //right
        0.5, -0.5, 0.5, 0.75, 0.75, 0.75, 0.0, 0.0,                  //right
        0.5, -0.5, -0.5, 0.75, 0.75, 0.75, 1.0, 0.0,                 //right

        0.5, -0.5, 0.5, 0.5, 0.5, 0.5, 1.0, 1.0,                   //bottom
        -0.5, -0.5, 0.5, 0.5, 0.5, 0.5, 0.0, 1.0,                  //bottom
        -0.5, -0.5, -0.5, 0.5, 0.5, 0.5, 0.0, 0.0,                  //bottom
        0.5, -0.5, -0.5, 0.5, 0.5, 0.5, 1.0, 0.0,                   //bottom

        -0.5, 0.5, -0.5, 0.5, 0.5, 0.5, 1.0, 1.0,                  //back
        0.5, 0.5, -0.5, 0.5, 0.5, 0.5, 0.0, 1.0,                   //back
        0.5, -0.5, -0.5, 0.5, 0.5, 0.5, 0.0, 0.0,                  //back
        -0.5, -0.5, -0.5, 0.5, 0.5, 0.5, 1.0, 0.0                   //back
};

unsigned int indices[] = {
        //1st triangle        //2nd triangle
        0, 1, 2, 0, 2, 3,           //front
        4, 5, 6, 4, 6, 7,           //top
        8, 9, 10, 8, 10, 11,       //left
        12, 13, 14, 12, 14, 15,     //right
        16, 17, 18, 16, 18, 19,     //bottom
        20, 21, 22, 20, 22, 23      //back
};

vec3 CubePositions[] = {
        vec3(0.0, 0.0, 0.0),
        vec3(1.0, 0.0, 0.0),
        vec3(2.0, 0.0, 0.0),
        vec3(3.0, 0.0, 0.0),
        vec3(4.0, 0.0, 0.0),
        vec3(4.0, 1.0, 0.0),
        vec3(4.0, 2.0, 0.0),
        vec3(4.0, 3.0, 0.0),
        vec3(4.0, 4.0, 0.0),
        vec3(4.0, 4.0, -1.0),
        vec3(4.0, 4.0, -2.0),
        vec3(4.0, 4.0, -3.0)
};

const char *VtShaderCode = "#version 460 core\n"
                           "layout(location = 0) in vec3 aPos;\n"
                           "layout(location = 1) in vec3 aVtColor;\n"
                           "layout(location = 2) in vec2 aTexCoord;\n"
                           "uniform mat4 ModelMat;\n"
                           "uniform mat4 ViewMat;\n"
                           "uniform mat4 ProjMat;\n"
                           "out vec4 VtColor;\n"
                           "out vec2 TexCoord;\n"
                           "void main(){\n"
                           "    gl_Position =  ProjMat * ViewMat * ModelMat * vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
                           "    VtColor = vec4(aVtColor.r, aVtColor.g, aVtColor.b, 1.0);\n"
                           "    TexCoord = aTexCoord;\n"
                           "}";

const char *FmShaderCode = "#version 460\n"
                           "in vec4 VtColor;\n"
                           "in vec2 TexCoord;\n"
                           "uniform sampler2D Brick;\n"
                           "out vec4 FmColor;\n"
                           "void main(){\n"
                           "    FmColor = texture(Brick, TexCoord) * VtColor;\n"
                           "}";

class Camera {
private:
    float Pitch = radians(0.0);
    float Yaw = radians(180.0);
    float PitchSensitivity = 0.001;
    float YawSensitivity = 0.001;
    vec3 Right = normalize(cross(Forward, WorldUp));
    vec3 Up = normalize(cross(Forward, Right));

    void UpdateCameraVectors() {
        Forward.x = cos(Pitch) * sin(Yaw);
        Forward.y = sin(Pitch);
        Forward.z = cos(Pitch) * cos(Yaw);
        Right = normalize(cross(Forward, WorldUp));
        Up = normalize(cross(Forward, Right));
    }

public:
    vec3 Position = vec3(0.0, 0.0, 10.0);
    vec3 WorldUp = vec3(0.0, 1.0, 0.0);
    vec3 Forward = vec3(cos(Pitch) * sin(Yaw), sin(Pitch), cos(Pitch) * cos(Yaw));
    float PosXMovement;
    float PosYMovement;
    float PosZMovement;

    void ProcessMouseMovement(float MouseDeltaPosX, float MouseDeltaPosY) {
        Pitch -= MouseDeltaPosY * PitchSensitivity;
        Yaw -= MouseDeltaPosX * YawSensitivity;
        if (Pitch > radians(89.9))
            Pitch = radians(89.9);
        if (Pitch < radians(-89.9))
            Pitch = radians(-89.9);
        UpdateCameraVectors();
    }

    void UpdateCameraPosition() {
        Position += Forward * PosZMovement + Right * PosXMovement + Up * PosYMovement;
    }

    Camera() {
        UpdateCameraVectors();
    }
};

Camera Cmr;

bool FirstLoadMousePos = true;
vec2 MousePreviousPos;

void UpdateMousePosition(GLFWwindow *Window, double MousePosX, double MousePosY) {
    if (FirstLoadMousePos) {
        MousePreviousPos.x = MousePosX;
        MousePreviousPos.y = MousePosY;
        FirstLoadMousePos = false;
    }
    float MouseDeltaPosX;
    float MouseDeltaPosY;
    MouseDeltaPosX = MousePosX - MousePreviousPos.x;
    MouseDeltaPosY = MousePosY - MousePreviousPos.y;
    MousePreviousPos.x = MousePosX;
    MousePreviousPos.y = MousePosY;
    Cmr.ProcessMouseMovement(MouseDeltaPosX, MouseDeltaPosY);
}

void ProcessInput(GLFWwindow *Window) {
    if (glfwGetKey(Window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(Window, true);

    if (glfwGetKey(Window, GLFW_KEY_W) == GLFW_PRESS || glfwGetKey(Window, GLFW_KEY_UP) == GLFW_PRESS)
        Cmr.PosZMovement = 0.1;
    else if (glfwGetKey(Window, GLFW_KEY_S) == GLFW_PRESS || glfwGetKey(Window, GLFW_KEY_DOWN) == GLFW_PRESS)
        Cmr.PosZMovement = -0.1;
    else
        Cmr.PosZMovement = 0.0;

    if (glfwGetKey(Window, GLFW_KEY_A) == GLFW_PRESS || glfwGetKey(Window, GLFW_KEY_LEFT) == GLFW_PRESS)
        Cmr.PosXMovement = -0.1;
    else if (glfwGetKey(Window, GLFW_KEY_D) == GLFW_PRESS || glfwGetKey(Window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        Cmr.PosXMovement = 0.1;
    else
        Cmr.PosXMovement = 0.0;

    if (glfwGetKey(Window, GLFW_KEY_SPACE) == GLFW_PRESS)
        Cmr.PosYMovement = -0.1;
    else if (glfwGetKey(Window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS ||
             glfwGetKey(Window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS)
        Cmr.PosYMovement = 0.1;
    else
        Cmr.PosYMovement = 0.0;
}

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWmonitor *Monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode *Information = glfwGetVideoMode(Monitor);
    GLFWwindow *Window = glfwCreateWindow(Information->height * 0.8, Information->height * 0.8, "Penrose triangle.exe",
                                          NULL, NULL);
    glfwSetWindowPos(Window, Information->width * 0.5 - Information->height * 0.4, Information->height * 0.1);

    if (!Window) {
        cout << "Failed to create GLFW Window" << endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(Window);
    if (!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress)) {
        cout << "Failed to initialize GLAD" << endl;
        return -1;
    }
    glfwSetCursorPosCallback(Window, UpdateMousePosition);
    glfwSetInputMode(Window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glViewport(0, 0, Information->height * 0.8, Information->height * 0.8);
    glEnable(GL_DEPTH_TEST);

    unsigned int VBO;
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    unsigned int VAO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *) nullptr);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *) (sizeof(float) * 3));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *) (sizeof(float) * 6));
    glEnableVertexAttribArray(2);

    unsigned int VtShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(VtShader, 1, &VtShaderCode, nullptr);
    glCompileShader(VtShader);
    unsigned int FmShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(FmShader, 1, &FmShaderCode, nullptr);
    glCompileShader(FmShader);

    unsigned int ShaderProgram = glCreateProgram();
    glAttachShader(ShaderProgram, VtShader);
    glAttachShader(ShaderProgram, FmShader);
    glLinkProgram(ShaderProgram);
    glUseProgram(ShaderProgram);
    glDeleteShader(VtShader);
    glDeleteShader(FmShader);

    unsigned int TBO;
    glGenBuffers(1, &TBO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, TBO);
    glUniform1i(glGetUniformLocation(ShaderProgram, "Brick"), 1);
    int TexWidth, TexHeight, NumberOfColorChannel;
    unsigned char *ImgData = stbi_load("Brick.jpg", &TexWidth, &TexHeight, &NumberOfColorChannel, 3);
    if (ImgData) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TexWidth, TexHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, ImgData);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        cout << "ERROR::TEXTURE::Brick.jpg::NOT_SUCCESSFULLY_READED" << endl;
    }
    stbi_image_free(ImgData);

    mat4 ModelMat;
    mat4 ViewMat;
    mat4 ProjMat;
    ProjMat = perspective(radians(60.0), 1.0, 0.1, 100.0);

    while (!glfwWindowShouldClose(Window)) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glClearColor(20 / 255.0, 20 / 255.0, 20 / 255.0, 1.0);

        ProcessInput(Window);
        glfwPollEvents();

        Cmr.UpdateCameraPosition();
        ViewMat = lookAt(Cmr.Position, Cmr.Position + Cmr.Forward, Cmr.WorldUp);
        for (int i = 0; i < 12; i++) {
            ModelMat = translate(mat4(1.0), CubePositions[i]);
            glUniformMatrix4fv(glGetUniformLocation(ShaderProgram, "ModelMat"), 1, GL_FALSE, value_ptr(ModelMat));
            glUniformMatrix4fv(glGetUniformLocation(ShaderProgram, "ViewMat"), 1, GL_FALSE, value_ptr(ViewMat));
            glUniformMatrix4fv(glGetUniformLocation(ShaderProgram, "ProjMat"), 1, GL_FALSE, value_ptr(ProjMat));
            glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, indices);
        }
        glfwSwapBuffers(Window);
    }
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
    glfwTerminate();
    return 0;
}