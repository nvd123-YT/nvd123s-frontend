cmake_minimum_required(VERSION 3.24)

project(NVDFrontend VERSION 0.1.0 DESCRIPTION "A unified desktop game library and emulator frontend" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

include(CTest)
find_package(Qt6 6.6 REQUIRED COMPONENTS Widgets Sql)

set(NVD_FRONTEND_SOURCES
    app/main.cpp
    src/SystemCatalog.cpp
    src/GameLibrary.cpp
    src/EmulatorManager.cpp
    src/MainWindow.cpp
    include/frontend/SystemCatalog.h
    include/frontend/GameLibrary.h
    include/frontend/EmulatorManager.h
    include/frontend/MainWindow.h
    resources/resources.qrc
)

if(WIN32)
    add_executable(nvd-frontend WIN32 ${NVD_FRONTEND_SOURCES})
elseif(APPLE)
    add_executable(nvd-frontend MACOSX_BUNDLE ${NVD_FRONTEND_SOURCES})
else()
    add_executable(nvd-frontend ${NVD_FRONTEND_SOURCES})
endif()

target_include_directories(nvd-frontend PRIVATE include)
target_link_libraries(nvd-frontend PRIVATE Qt6::Widgets Qt6::Sql)
target_compile_definitions(nvd-frontend PRIVATE
    NVD_FRONTEND_VERSION="0.1.0"
    QT_NO_CAST_FROM_ASCII
    QT_NO_CAST_TO_ASCII
)

if(MSVC)
    target_compile_options(nvd-frontend PRIVATE /W4 /permissive-)
else()
    target_compile_options(nvd-frontend PRIVATE -Wall -Wextra -Wpedantic)
endif()

set_target_properties(nvd-frontend PROPERTIES
    OUTPUT_NAME "nvd-frontend"
    MACOSX_BUNDLE_BUNDLE_NAME "NVD Frontend"
    MACOSX_BUNDLE_GUI_IDENTIFIER "com.nvd.frontend"
    MACOSX_BUNDLE_BUNDLE_VERSION "0.1.0"
    MACOSX_BUNDLE_SHORT_VERSION_STRING "0.1.0"
)

install(TARGETS nvd-frontend
    BUNDLE DESTINATION .
    RUNTIME DESTINATION bin
)

if(BUILD_TESTING)
    find_package(Qt6 6.6 REQUIRED COMPONENTS Test)
    add_executable(test-system-catalog
        tests/test_system_catalog.cpp
        src/SystemCatalog.cpp
        include/frontend/SystemCatalog.h
    )
    target_include_directories(test-system-catalog PRIVATE include)
    target_link_libraries(test-system-catalog PRIVATE Qt6::Test)
    add_test(NAME system-catalog COMMAND test-system-catalog)
endif()
