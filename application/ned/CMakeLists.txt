cmake_minimum_required(VERSION 3.19)
project(ned LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(ned
    WIN32 MACOSX_BUNDLE
    main.cpp
    setup.h
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    settings.h settings.cpp settings.ui

)

target_link_libraries(ned
    PRIVATE
        Qt::Core
        Qt::Widgets
        core
        utils
)

if(BUILD_TESTING)
    add_subdirectory(test)
endif()

install(TARGETS ned
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET ned
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
