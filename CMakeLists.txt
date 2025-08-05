cmake_minimum_required(VERSION 3.16)

project(VideoPlayer VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Procurar por Qt6 ou Qt5 e incluir Widgets, Multimedia, MultimediaWidgets
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Multimedia MultimediaWidgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Multimedia MultimediaWidgets)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(VideoPlayer
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        Icons/back.svg Icons/fullscreen-exit.svg Icons/fullscreen.svg Icons/import.svg Icons/next.svg Icons/pause.svg Icons/play.svg Icons/playlist.svg Icons/random-active.svg Icons/random.svg Icons/repeat-active.svg Icons/repeat.svg Icons/seek-backward.svg Icons/seek-forward.svg Icons/settings.svg Icons/speed.svg Icons/stop.svg Icons/volume-high.svg Icons/volume-low.svg Icons/volume-muted.svg Icons/volume-none.svg
    )
else()
    if(ANDROID)
        add_library(VideoPlayer SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(VideoPlayer
            ${PROJECT_SOURCES}
        )
    endif()
endif()

# Linkar Widgets, Multimedia e MultimediaWidgets ao target
target_link_libraries(VideoPlayer
    PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Multimedia
    Qt${QT_VERSION_MAJOR}::MultimediaWidgets
)

# Copiar pasta Icons para o diretório do executável após o build
add_custom_command(TARGET VideoPlayer POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/Icons
    $<TARGET_FILE_DIR:VideoPlayer>/Icons
)

# Configurações extras para macOS/iOS (não afeta Linux, mas deixei por boa prática)
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.VideoPlayer)
endif()

set_target_properties(VideoPlayer PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS VideoPlayer
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(VideoPlayer)
endif()
