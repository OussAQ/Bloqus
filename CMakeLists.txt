cmake_minimum_required(VERSION 3.16)
project(Bloqus LANGUAGES CXX)

message(STATUS "Searching for UI files in ${CMAKE_SOURCE_DIR}/forms/")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOUIC_SEARCH_PATHS ${CMAKE_SOURCE_DIR}/forms)
set(CMAKE_AUTORCC ON)

find_package(Qt6 COMPONENTS Core Gui Widgets LinguistTools REQUIRED)

# ***************************** FORMS ***********************************

set(UI_FILES ${CMAKE_SOURCE_DIR}/forms/game_window.ui)

qt6_wrap_ui(UI_HEADERS ${UI_FILES})

# ************************** TRANSLATION ********************************

set(TRANSLATIONS
    ${CMAKE_SOURCE_DIR}/i18n/bloqus_en.ts
    ${CMAKE_SOURCE_DIR}/i18n/bloqus_fr.ts
)

qt_add_translation(QM_FILES ${TRANSLATIONS})

# ************************* SOURCE FILES ********************************

set(SOURCES
    src/main.cpp
    src/bloqus.cpp
    src/bloqus_game.cpp
    src/bloqus_game_piece.cpp
    src/bloqus_game_player.cpp
    src/bloqus_game_grid.cpp
    src/bloqus_game_game.cpp
    src/bloqus_gui_grid_square.cpp
    src/bloqus_gui_grid.cpp
    src/bloqus_gui_piece.cpp
    src/bloqus_gui.cpp
    src/bloqus_gui_game_scene.cpp
    src/bloqus_gui_game_view.cpp
    src/bloqus_gui_player.cpp
    src/bloqus_game_computer_player.cpp
    src/game_window.cpp
    src/bloqus_game_computer_player_strength_2.cpp
)

set(HEADERS
    src/bloqus.h
    src/bloqus_game.h
    src/bloqus_game_piece.h
    src/bloqus_game_player.h
    src/bloqus_game_grid.h
    src/bloqus_game_game.h
    src/bloqus_gui_grid.h
    src/bloqus_gui_grid_square.h
    src/bloqus_gui.h
    src/bloqus_gui_piece.h
    src/bloqus_gui_game_scene.h
    src/bloqus_gui_game_view.h
    src/bloqus_gui_player.h
    src/bloqus_game_computer_player.h
    src/game_window.h
    src/bloqus_game_computer_player_strength_2.h
)

# *************************** RESOURCES *********************************

set(RESOURCES ressources.qrc)

# ***************************** BUILD ***********************************

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS} ${UI_HEADERS} ${RESOURCES} ${QM_FILES})

target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Widgets Qt6::Gui Qt6::Core)

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/forms ${CMAKE_SOURCE_DIR}/src)

