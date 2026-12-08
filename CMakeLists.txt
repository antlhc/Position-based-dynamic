cmake_minimum_required(VERSION 3.19)
project(Projet_Cpp LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(Projet_Cpp
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    particle.h
    particle.cpp
    constraint.h
    constraint.cpp
    solver.h
    solver.cpp
    canvaswidget.h
    canvaswidget.cpp
)

target_link_libraries(Projet_Cpp
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS Projet_Cpp
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Projet_Cpp
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
