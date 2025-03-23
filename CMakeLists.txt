# ************************** DIRECTORIES ********************************

set(FORMS_DIR forms)
set(TRANSLATION_DIR i18n)
set(SRC_DIR src)
set(INC_DIR include)

set(GAME_DIR game)
set(GAME_TEST_DIR game_test)
set(ARENA_DIR arena)
set(TOURNAMENT_DIR tournament)

set(GUI_DIR gui)
set(MODEL_DIR model)

# ***********************************************************************

cmake_minimum_required(VERSION 3.16)
project(Bloqus LANGUAGES CXX)

message(STATUS "Searching for UI files in ${CMAKE_SOURCE_DIR}/${FORMS_DIR}/")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOUIC_SEARCH_PATHS ${CMAKE_SOURCE_DIR}/${FORMS_DIR})
set(CMAKE_AUTORCC ON)

find_package(Qt6 COMPONENTS Core Gui Widgets LinguistTools REQUIRED)

# ************************* BUILD OPTIONS *******************************

# Doomed to disappear but left for testing purposes
option(BUILD_BLOQUS_GAME "Build and link the Bloqus game main executable" OFF)

option(BUILD_BLOQUS_GAME_TESTS "Build the tests for the Bloqus game" OFF)
option(BUILD_BLOQUS_ARENA "Build the Bloqus manager (Bloqus Arena)" OFF)
option(BUILD_TOURNAMENT_MANAGER "Build the Bloqus tournament manager" OFF)

# ***************************** FORMS ***********************************

set(UI_FILES
    ${CMAKE_SOURCE_DIR}/${FORMS_DIR}/bloqus_widget.ui
)

qt6_wrap_ui(UI_HEADERS ${UI_FILES})

# ************************** TRANSLATION ********************************

set(TRANSLATIONS
    ${CMAKE_SOURCE_DIR}/${TRANSLATION_DIR}/bloqus_en.ts
    ${CMAKE_SOURCE_DIR}/${TRANSLATION_DIR}/bloqus_fr.ts
)

qt_add_translation(QM_FILES ${TRANSLATIONS})

# *************************** RESOURCES *********************************

set(RESOURCES ressources.qrc)

# ************************* SOURCE FILES ********************************

set(BLOQUS_HEADERS
    ${INC_DIR}/${GAME_DIR}/bloqus.h
    ${INC_DIR}/${GAME_DIR}/bloqus_game.h
    ${INC_DIR}/${GAME_DIR}/bloqus_game_piece.h
    ${INC_DIR}/${GAME_DIR}/bloqus_game_player.h
    ${INC_DIR}/${GAME_DIR}/bloqus_game_grid.h
    ${INC_DIR}/${GAME_DIR}/bloqus_game_game.h
    ${INC_DIR}/${GAME_DIR}/bloqus_gui_grid.h
    ${INC_DIR}/${GAME_DIR}/bloqus_gui_grid_square.h
    ${INC_DIR}/${GAME_DIR}/bloqus_gui.h
    ${INC_DIR}/${GAME_DIR}/bloqus_gui_piece.h
    ${INC_DIR}/${GAME_DIR}/bloqus_gui_game_scene.h
    ${INC_DIR}/${GAME_DIR}/bloqus_gui_game_view.h
    ${INC_DIR}/${GAME_DIR}/bloqus_gui_player.h
    ${INC_DIR}/${GAME_DIR}/bloqus_game_computer_player.h
    ${INC_DIR}/${GAME_DIR}/bloqus_game_computer_player_strength_2.h
    ${INC_DIR}/${GAME_DIR}/bloqus_game_external_player.h
    ${INC_DIR}/${GAME_DIR}/bloqus_widget.h
    ${INC_DIR}/${GAME_DIR}/mainwidget.h
)

set(BLOQUS_SOURCES
    ${SRC_DIR}/${GAME_DIR}/bloqus.cpp
    ${SRC_DIR}/${GAME_DIR}/bloqus_game.cpp
    ${SRC_DIR}/${GAME_DIR}/bloqus_game_piece.cpp
    ${SRC_DIR}/${GAME_DIR}/bloqus_game_player.cpp
    ${SRC_DIR}/${GAME_DIR}/bloqus_game_grid.cpp
    ${SRC_DIR}/${GAME_DIR}/bloqus_game_game.cpp
    ${SRC_DIR}/${GAME_DIR}/bloqus_gui_grid_square.cpp
    ${SRC_DIR}/${GAME_DIR}/bloqus_gui_grid.cpp
    ${SRC_DIR}/${GAME_DIR}/bloqus_gui_piece.cpp
    ${SRC_DIR}/${GAME_DIR}/bloqus_gui.cpp
    ${SRC_DIR}/${GAME_DIR}/bloqus_gui_game_scene.cpp
    ${SRC_DIR}/${GAME_DIR}/bloqus_gui_game_view.cpp
    ${SRC_DIR}/${GAME_DIR}/bloqus_gui_player.cpp
    ${SRC_DIR}/${GAME_DIR}/bloqus_game_computer_player.cpp
    ${SRC_DIR}/${GAME_DIR}/bloqus_game_computer_player_strength_2.cpp
    ${SRC_DIR}/${GAME_DIR}/bloqus_game_external_player.cpp
    ${SRC_DIR}/${GAME_DIR}/bloqus_widget.cpp
    ${SRC_DIR}/${GAME_DIR}/mainwidget.cpp
)

set(ARENA_HEADERS
    ${INC_DIR}/${ARENA_DIR}/arena_manager.h
    ${BLOQUS_HEADERS}
)

set(ARENA_SOURCES
    ${SRC_DIR}/${ARENA_DIR}/arena_manager.cpp
    ${BLOQUS_SOURCES}
)

set(TOURNAMENT_HEADERS
    ${INC_DIR}/${TOURNAMENT_DIR}/gui/LoadWidget.h
    ${INC_DIR}/${TOURNAMENT_DIR}/gui/MatchWidget.h
    ${INC_DIR}/${TOURNAMENT_DIR}/gui/NumberDisplayWidget.h
    ${INC_DIR}/${TOURNAMENT_DIR}/gui/PoolWidget.h
    ${INC_DIR}/${TOURNAMENT_DIR}/gui/ScoreboardWidget.h
    ${INC_DIR}/${TOURNAMENT_DIR}/gui/TabWidget.h
    ${INC_DIR}/${TOURNAMENT_DIR}/gui/TournamentMainWidget.h
    ${INC_DIR}/${TOURNAMENT_DIR}/gui/TournamentWidget.h
    ${INC_DIR}/${TOURNAMENT_DIR}/model/Level.h
    ${INC_DIR}/${TOURNAMENT_DIR}/model/LevelBuilder.h
    ${INC_DIR}/${TOURNAMENT_DIR}/model/LevelManager.h
    ${INC_DIR}/${TOURNAMENT_DIR}/model/Match.h
    ${INC_DIR}/${TOURNAMENT_DIR}/model/Player.h
    ${INC_DIR}/${TOURNAMENT_DIR}/model/Pool.h
    ${INC_DIR}/${TOURNAMENT_DIR}/model/Round.h
    ${INC_DIR}/${TOURNAMENT_DIR}/model/Tournament.h
    ${ARENA_HEADERS}
)

set(TOURNAMENT_SOURCES
    ${SRC_DIR}/${TOURNAMENT_DIR}/gui/LoadWidget.cpp
    ${SRC_DIR}/${TOURNAMENT_DIR}/gui/MatchWidget.cpp
    ${SRC_DIR}/${TOURNAMENT_DIR}/gui/NumberDisplayWidget.cpp
    ${SRC_DIR}/${TOURNAMENT_DIR}/gui/PoolWidget.cpp
    ${SRC_DIR}/${TOURNAMENT_DIR}/gui/ScoreboardWidget.cpp
    ${SRC_DIR}/${TOURNAMENT_DIR}/gui/TabWidget.cpp
    ${SRC_DIR}/${TOURNAMENT_DIR}/gui/TournamentMainWidget.cpp
    ${SRC_DIR}/${TOURNAMENT_DIR}/gui/TournamentWidget.cpp
    ${SRC_DIR}/${TOURNAMENT_DIR}/model/Level.cpp
    ${SRC_DIR}/${TOURNAMENT_DIR}/model/LevelBuilder.cpp
    ${SRC_DIR}/${TOURNAMENT_DIR}/model/LevelManager.cpp
    ${SRC_DIR}/${TOURNAMENT_DIR}/model/Match.cpp
    ${SRC_DIR}/${TOURNAMENT_DIR}/model/Player.cpp
    ${SRC_DIR}/${TOURNAMENT_DIR}/model/Pool.cpp
    ${SRC_DIR}/${TOURNAMENT_DIR}/model/Round.cpp
    ${SRC_DIR}/${TOURNAMENT_DIR}/model/Tournament.cpp
    ${ARENA_SOURCES}
)

# file(GLOB GUI_HEADERS "${INC_DIR}/${TOURNAMENT_DIR}/${GUI_DIR}/*.h")
# file(GLOB MODEL_HEADERS "${INC_DIR}/${TOURNAMENT_DIR}/${MODEL_DIR}/*.h")
# set(TOURNAMENT_HEADERS ${GUI_HEADERS} ${MODEL_HEADERS})

# file(GLOB GUI_SOURCES "${SRC_DIR}/${TOURNAMENT_DIR}/${GUI_DIR}/*.cpp")
# file(GLOB MODEL_SOURCES "${SRC_DIR}/${TOURNAMENT_DIR}/${MODEL_DIR}/*.cpp")
# set(MAIN_SOURCE "${SRC_DIR}/${TOURNAMENT_DIR}/main.cpp")
# set(TOURNAMENT_SOURCES ${GUI_SOURCES} ${MODEL_SOURCES} ${MAIN_SOURCE})

# ***************************** BUILD ***********************************

set(GAME_EXEC bloqus)
set(GAME_TEST_EXEC test_bloqus)
set(ARENA_EXEC bloqusArena)
set(TOURNAMENT_EXEC bloqusTournament)

if(BUILD_BLOQUS_GAME)
    set(MAIN_FILE
        ${SRC_DIR}/${GAME_DIR}/main.cpp
    )
    add_executable(${GAME_EXEC}
        ${BLOQUS_SOURCES} 
        ${BLOQUS_HEADERS} 
        ${MAIN_FILE}
        ${UI_HEADERS} ${RESOURCES} ${QM_FILES}
    )
    target_link_libraries(${GAME_EXEC} PRIVATE Qt6::Widgets Qt6::Gui Qt6::Core)
    target_include_directories(${GAME_EXEC} PRIVATE 
        ${CMAKE_SOURCE_DIR}/${FORMS_DIR} 
        ${CMAKE_SOURCE_DIR}/${INC_DIR}/${GAME_DIR}
    )

elseif(BUILD_BLOQUS_GAME_TESTS)
    # add_executable(${GAME_TEST_EXEC} 
    #     ${BLOQUS_GAME_TEST_SOURCES} 
    #     ${BLOQUS_GAME_TEST_HEADERS} 
    #     ${BLOQUS_SOURCES} 
    #     ${BLOQUS_HEADERS} 
    #     ${UI_HEADERS} ${RESOURCES} ${QM_FILES}
    # )
    # target_link_libraries(${GAME_TEST_EXEC} PRIVATE Qt6::Widgets Qt6::Gui Qt6::Core)
    # target_include_directories(${GAME_TEST_EXEC} PRIVATE 
    #     ${CMAKE_SOURCE_DIR}/${FORMS_DIR} 
    #     ${CMAKE_SOURCE_DIR}/${INC_DIR}/${GAME_DIR}
    #     ${CMAKE_SOURCE_DIR}/${INC_DIR}/${GAME_TEST_DIR}
    # )
    message(NOTICE "INFO: No test for the Bloqus game to build. Nothing be done.")

elseif(BUILD_BLOQUS_ARENA)
    set(MAIN_FILE
        ${SRC_DIR}/${ARENA_DIR}/main.cpp
    )
    add_executable(${ARENA_EXEC}
        ${ARENA_SOURCES}
        ${ARENA_HEADERS}
        ${MAIN_FILE}
        ${UI_HEADERS} ${RESOURCES} ${QM_FILES}
    )
    target_link_libraries(${ARENA_EXEC} PRIVATE Qt6::Widgets Qt6::Gui Qt6::Core)
    target_include_directories(${ARENA_EXEC} PRIVATE 
        ${CMAKE_SOURCE_DIR}/${FORMS_DIR} 
        ${CMAKE_SOURCE_DIR}/${INC_DIR}/${ARENA_DIR}
        ${CMAKE_SOURCE_DIR}/${INC_DIR}/${GAME_DIR}  
    )

elseif(BUILD_TOURNAMENT_MANAGER)
    set(MAIN_FILE
        ${SRC_DIR}/${TOURNAMENT_DIR}/main.cpp
    )
    add_executable(${TOURNAMENT_EXEC} 
        ${TOURNAMENT_SOURCES}
        ${TOURNAMENT_HEADERS}
        ${MAIN_FILE}
        ${UI_HEADERS} ${RESOURCES} ${QM_FILES}
    )
    target_link_libraries(${TOURNAMENT_EXEC} PRIVATE Qt6::Widgets Qt6::Gui Qt6::Core)
    target_include_directories(${TOURNAMENT_EXEC} PRIVATE 
        ${CMAKE_SOURCE_DIR}/${FORMS_DIR}
        ${CMAKE_SOURCE_DIR}/${INC_DIR}/${TOURNAMENT_DIR}/${GUI_DIR}
        ${CMAKE_SOURCE_DIR}/${INC_DIR}/${TOURNAMENT_DIR}/${MODEL_DIR}
        ${CMAKE_SOURCE_DIR}/${INC_DIR}/${ARENA_DIR}
        ${CMAKE_SOURCE_DIR}/${INC_DIR}/${GAME_DIR}
    )

else()
    message(FATAL_ERROR "No build option has been specified")

endif()

message(STATUS "Ended successfully")

