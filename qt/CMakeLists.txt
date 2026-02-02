find_package(Qt6 REQUIRED COMPONENTS Core Gui OpenGL OpenGLWidgets Widgets)
find_package(pxr REQUIRED)
find_package(OpenGL REQUIRED)

# Setup Qt
qt_standard_project_setup()

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
add_definitions(-DQT_NO_KEYWORDS)

qt_add_executable(qt_example
    main.cpp
    StageViewWindow.h StageViewWindow.cpp
)

set_target_properties(qt_example PROPERTIES
    WIN32_EXECUTABLE FALSE
)

target_link_libraries(qt_example PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::OpenGL
    Qt6::OpenGLWidgets
    Qt6::Widgets
)

# Setup USD
target_include_directories(qt_example PRIVATE
    ${PXR_INCLUDE_DIRS}
)

target_link_libraries(qt_example PRIVATE
    OpenGL::GL
    usdImagingGL
    # ${PXR_LIBRARIES}
)

# Copy the USD file alongside the executable
add_custom_command(
    TARGET  qt_example POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
        "${CMAKE_SOURCE_DIR}/display.usda"
        $<TARGET_FILE_DIR:qt_example>
)

