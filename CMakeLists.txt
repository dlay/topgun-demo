cmake_minimum_required(VERSION 3.5)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++20")

project(topgun C CXX)

add_subdirectory(libs/glad)
add_subdirectory(libs/sdl)
add_subdirectory(libs/glm)

include_directories(topgun libs/stb)

add_executable(topgun
 "main.cpp"
 "src/application.cpp" "src/application.h"
 "src/glcontext.cpp" "src/glcontext.h"
 "src/config.cpp" "src/config.h"

 "src/util/image.cpp" "src/util/image.h"
 "src/util/time.cpp" "src/util/time.h"
 "src/util/utils.cpp" "src/util/utils.h"

 "src/scene/scene.cpp" "src/scene/scene.h"
 "src/scene/camera.cpp" "src/scene/camera.h"
 "src/scene/terrain.cpp" "src/scene/terrain.h"
 "src/scene/path.cpp" "src/scene/path.h"
 "src/scene/plane.cpp" "src/scene/plane.h"
 "src/scene/billboard.cpp" "src/scene/billboard.h"
 "src/scene/rocket.cpp" "src/scene/rocket.h"
 "src/scene/emitter.cpp" "src/scene/emitter.h"
 "src/scene/target.cpp" "src/scene/target.h")

target_link_libraries(topgun PRIVATE glad)
target_link_libraries(topgun PRIVATE SDL2::SDL2)
target_link_libraries(topgun PRIVATE glm)

if (WIN32 OR CYGWIN)
    target_link_libraries(topgun PUBLIC opengl32 ${CMAKE_DL_LIBS})
endif()
if (UNIX)
    target_link_libraries(topgun PUBLIC GL ${CMAKE_DL_LIBS})
endif()

add_custom_target(copy_shader ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${PROJECT_SOURCE_DIR}/shader
    ${PROJECT_BINARY_DIR}/${CMAKE_CFG_INTDIR}/shader
    COMMENT "Copying shader into binary directory")

add_dependencies(topgun copy_shader)

add_custom_target(copy_images ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${PROJECT_SOURCE_DIR}/images
    ${PROJECT_BINARY_DIR}/${CMAKE_CFG_INTDIR}/images
    COMMENT "Copying images into binary directory")

add_dependencies(topgun copy_images)

add_custom_target(copy_models ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${PROJECT_SOURCE_DIR}/models
    ${PROJECT_BINARY_DIR}/${CMAKE_CFG_INTDIR}/models
    COMMENT "Copying models into binary directory")

add_dependencies(topgun copy_models)

if (WIN32)
    add_custom_command(
        TARGET topgun POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:SDL2::SDL2>" "$<TARGET_FILE_DIR:topgun>"
        VERBATIM
    )
endif()