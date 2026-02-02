#pragma once

#include <pxr/usd/usd/common.h>
#include <pxr/usdImaging/usdImagingGL/engine.h>
#include <pxr/usdImaging/usdImagingGL/renderParams.h>
#include <qopengldebug.h>
#include <qopenglfunctions.h>
#include <qopenglwindow.h>

class StageViewWindow : public QOpenGLWindow, protected QOpenGLFunctions {
    Q_OBJECT

   public:
    StageViewWindow(QOpenGLWindow::UpdateBehavior updateBehavior =
                        QOpenGLWindow::NoPartialUpdate,
                    QWindow *parent = nullptr)
        : QOpenGLWindow(updateBehavior, parent),
          m_engine(nullptr),
          m_debugLogger(nullptr) {}
    ~StageViewWindow() override = default;

   protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

    void closeEvent(QCloseEvent *event) override {
        // Explicitly release resources before the OpenGL context is destroyed
        delete m_engine;
        delete m_debugLogger;
        QOpenGLWindow::closeEvent(event);
    }

   private:
    pxr::UsdImagingGLEngine *m_engine;
    pxr::UsdImagingGLRenderParams m_renderParams;
    pxr::UsdStageRefPtr m_stage;

    QOpenGLDebugLogger *m_debugLogger;
};