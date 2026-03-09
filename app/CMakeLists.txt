set(EXECUTABLE_NAME fractal)

add_executable(${EXECUTABLE_NAME})
set_target_properties(${EXECUTABLE_NAME}
    PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

target_compile_options(${EXECUTABLE_NAME}
    PUBLIC
        -Wall
        -Wextra
        -Wpedantic
        -Werror
)

find_package(glbinding REQUIRED)
find_package(glfw3 3.4 REQUIRED)
find_package(glm REQUIRED)

target_sources(${EXECUTABLE_NAME}
    PRIVATE
        main.cpp
        shader.cpp
        shader_program.cpp
        camera.cpp
)

target_link_libraries(${EXECUTABLE_NAME}
    PUBLIC
        glbinding::glbinding
        glfw
        glm::glm
)

