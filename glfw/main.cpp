// clang-format off
#include <glad/glad.h>
#include <GLFW/glfw3.h>
// clang-format on

#include <pxr/base/gf/matrix4d.h>
#include <pxr/base/gf/vec2i.h>
#include <pxr/usd/sdf/path.h>
#include <pxr/usd/usd/prim.h>
#include <pxr/usd/usd/stage.h>
#include <pxr/usdImaging/usdImagingGL/engine.h>
#include <pxr/usdImaging/usdImagingGL/renderParams.h>

#include <iostream>

int width = 800;
int height = 600;

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_COMPAT_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 8);

    GLFWwindow *window =
        glfwCreateWindow(width, height, "glfw_example", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // glEnable(GL_DEBUG_OUTPUT);
    // glDebugMessageCallback(
    //     [](GLenum source, GLenum type, GLuint id, GLenum severity,
    //        GLsizei length, const GLchar *message,
    //        const void *userParam) { printf("GL DEBUG: %s\n", message); },
    //     nullptr);

    auto stage = pxr::UsdStage::Open("display.usda");

    auto enginePtr = new pxr::UsdImagingGLEngine();
    enginePtr->SetRenderViewport(pxr::GfVec4d(0, 0, width, height));
    enginePtr->SetRenderBufferSize(pxr::GfVec2i(width, height));

    auto params = pxr::UsdImagingGLRenderParams();
    params.drawMode = pxr::UsdImagingGLDrawMode::DRAW_SHADED_SMOOTH;

    enginePtr->SetCameraPath(pxr::SdfPath("/root/Camera/Camera"));
    glEnable(GL_FRAMEBUFFER_SRGB);
    glEnable(GL_MULTISAMPLE);

    while (!glfwWindowShouldClose(window)) {
        glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
        enginePtr->Render(stage->GetPseudoRoot(), params);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    delete enginePtr;
    glfwTerminate();

    return 0;
}