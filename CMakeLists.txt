cmake_minimum_required(VERSION 3.19)
project(LabS7 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core)

qt_standard_project_setup()

qt_add_executable(LabS7
    main.cpp
    product.h
)

target_link_libraries(LabS7
    PRIVATE
        Qt::Core
)

include(GNUInstallDirs)

install(TARGETS LabS7
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
