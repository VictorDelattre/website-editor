# CMake version
cmake_minimum_required(VERSION 3.5)

# Project name
project(WebsiteEditor LANGUAGES CXX)

# C++ 17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

## Qt tools
#set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

## Translations
set(TRANSLATIONS_DIR ${CMAKE_SOURCE_DIR}/translations)
#set(TS_FILES ${TRANSLATIONS_DIR}/fr_FR.ts)
#qt5_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})
set(QM_FILES ${TRANSLATIONS_DIR}/fr_FR.qm)
add_custom_target(translations ALL DEPENDS ${QM_FILES})

# Sources
file(GLOB_RECURSE SOURCES sources/*.cpp     sources/*/*.cpp     sources/*/*/*.cpp)
file(GLOB_RECURSE HEADERS includes/*.hpp    includes/*/*.hpp    includes/*/*/*.hpp)
file(GLOB_RECURSE QRCS    *.qrc)

# Executable
add_executable(${PROJECT_NAME}
    ${SOURCES}
    ${HEADERS}

## si ressources :
    ${QRCS}

## si traductions :
    ${QM_FILES}
)

# Includes
target_include_directories(${PROJECT_NAME} PUBLIC includes)

# Libraries
find_package(Qt5 COMPONENTS Widgets LinguistTools Xml WebEngineWidgets REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE Qt5::Widgets Qt5::Xml Qt5::WebEngineWidgets)
install(TARGETS ${PROJECT_NAME}
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
