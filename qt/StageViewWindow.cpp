#include "StageViewWindow.h"

#include <pxr/base/tf/token.h>
#include <pxr/imaging/hd/tokens.h>
#include <pxr/imaging/hdx/tokens.h>
#include <pxr/usd/sdf/path.h>
#include <pxr/usd/usd/prim.h>
#include <pxr/usd/usd/stage.h>
#include <pxr/usdImaging/usdImagingGL/engine.h>
#include <pxr/usdImaging/usdImagingGL/renderParams.h>

#include <iostream>

void StageViewWindow::initializeGL() {
    initializeOpenGLFunctions();

    // If something goes wrong, enable OpenGL debug logging
    // m_debugLogger = new QOpenGLDebugLogger(this);
    // if (m_debugLogger->initialize()) {
    //     connect(m_debugLogger, &QOpenGLDebugLogger::messageLogged,
    //             [](const QOpenGLDebugMessage &msg) {
    //                 std::cout << "GL DEBUG: " << msg.message().toStdString()
    //                           << std::endl;
    //             });

    //     m_debugLogger->startLogging(QOpenGLDebugLogger::SynchronousLogging);
    //     m_debugLogger->enableMessages();
    // }

    m_stage = pxr::UsdStage::Open("display.usda");

    m_engine = new pxr::UsdImagingGLEngine();
    m_engine->SetCameraPath(pxr::SdfPath("/root/Camera/Camera"));

    m_renderParams = pxr::UsdImagingGLRenderParams();
    m_renderParams.drawMode = pxr::UsdImagingGLDrawMode::DRAW_SHADED_SMOOTH;
    m_renderParams.clearColor = pxr::GfVec4f(0.1f, 0.1f, 0.1f, 1.0f);
    m_renderParams.colorCorrectionMode = pxr::HdxColorCorrectionTokens->sRGB;
}

void StageViewWindow::resizeGL(int w, int h) {
    std::cout << "Viewport size: " << w << "x" << h << std::endl;
    m_engine->SetRenderViewport(pxr::GfVec4d(0, 0, w, h));
    m_engine->SetRenderBufferSize(pxr::GfVec2i(w, h));
    m_engine->SetRendererAov(pxr::HdAovTokens->color);
}

void StageViewWindow::paintGL() {
    std::cout << "Painting GL" << std::endl;
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    m_engine->Render(m_stage->GetPseudoRoot(), m_renderParams);
}