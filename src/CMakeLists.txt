cmake_minimum_required (VERSION 3.28)
project (hrc)

find_package(wxWidgets 3.2 COMPONENTS core base gl REQUIRED)
find_package(GLUT REQUIRED)
find_package(OpenGL REQUIRED COMPONENTS OpenGL)

set(app hrc)
# excluded socket.cpp
set(src combo.cpp  config.cpp  dialog.cpp  global.cpp  hrc.cpp  main_widget.cpp  rot_widget.cpp view.cpp  view_frame.cpp)

include_directories(
    ${wxWidgets_INCLUDE_DIRS}
    ${GLUT_INCLUDE_DIRS}
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(${app} app.cpp ${src})
target_compile_definitions(${app} PRIVATE ${wxWidgets_DEFINITIONS} "$<$<CONFIG:DEBUG>:${wxWidgets_DEFINITIONS_DEBUG}>")
target_link_libraries(${app} PRIVATE ${wxWidgets_LIBRARIES} ${GLUT_LIBRARIES} ${OPENGL_LIBRARIES})


# Just a demo animation
set(app demo)
add_executable(${app} demo.cpp ${src})
target_compile_definitions(${app} PRIVATE ${wxWidgets_DEFINITIONS} "$<$<CONFIG:DEBUG>:${wxWidgets_DEFINITIONS_DEBUG}>")
target_link_libraries(${app} PRIVATE ${wxWidgets_LIBRARIES} ${GLUT_LIBRARIES} ${OPENGL_LIBRARIES})
