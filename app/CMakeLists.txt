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

target_sources(${EXECUTABLE_NAME}
    PRIVATE
        main.cpp
)
