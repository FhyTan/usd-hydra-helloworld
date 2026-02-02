add_executable(glfw_example main.cpp)

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(pxr REQUIRED)

target_link_libraries(glfw_example PRIVATE OpenGL::GL glfw glad::glad usdImagingGL)
target_include_directories(glfw_example PRIVATE ${PXR_INCLUDE_DIRS})

# Copy the USD file alongside the executable
add_custom_command(
    TARGET  glfw_example POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
        "${CMAKE_SOURCE_DIR}/display.usda"
        $<TARGET_FILE_DIR:glfw_example>
)
