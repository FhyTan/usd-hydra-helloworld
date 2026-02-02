#include <qapplication.h>
#include <qcolorspace.h>
#include <qcoreapplication.h>
#include <qnamespace.h>
#include <qsurfaceformat.h>

#include "StageViewWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QSurfaceFormat fmt;
    fmt.setVersion(4, 5);
    fmt.setProfile(QSurfaceFormat::CompatibilityProfile);
    fmt.setDepthBufferSize(24);
    fmt.setSamples(8);
    fmt.setOption(QSurfaceFormat::DebugContext);
    fmt.setRenderableType(QSurfaceFormat::OpenGL);
    QSurfaceFormat::setDefaultFormat(fmt);

    StageViewWindow widget;
    widget.resize(800, 600);
    widget.show();

    return app.exec();
}