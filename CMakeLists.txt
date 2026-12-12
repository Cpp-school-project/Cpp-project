cmake_minimum_required(VERSION 3.16)

project(AntWar VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 6.8 REQUIRED COMPONENTS Quick QuickControls2)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appAntWar
    src/main.cpp
    src/game/GameController.h
    src/game/GameController.cpp
    src/game/TurnManager.h
    src/game/TurnManager.cpp
    src/units/Unit.h
    src/units/Unit.cpp
    src/units/Kasty.h
    src/map/TerrainType.h
    src/map/Tile.h
    src/map/Tile.cpp
    src/map/GameMap.h
    src/map/GameMap.cpp
    src/map/MapGenerator.h
    src/map/FixedMapGenerator.h
    src/map/FixedMapGenerator.cpp
    src/models/MapModel.h
    src/models/MapModel.cpp
    src/models/UnitModel.h
    src/models/UnitModel.cpp
        src/units/Worker.cpp
        src/units/Worker.h
        src/units/Soldier.cpp
        src/units/Soldier.h
        src/units/Shooter.cpp
        src/units/Shooter.h
        src/units/WingedAnt.cpp
        src/units/WingedAnt.h
        src/units/Beetle.cpp
        src/units/Beetle.h
        src/units/UnitFactory.cpp
        src/units/UnitFactory.h
        src/units/MovementValidator.cpp
        src/units/MovementValidator.h
        src/colony/ChamberType.h
        src/colony/Chamber.cpp
        src/colony/Chamber.h
        src/colony/Colony.cpp
        src/colony/Colony.h
        src/combat/CombatStats.h
        src/combat/BaseCombatStats.cpp
        src/combat/BaseCombatStats.h
        src/combat/CombatDecorator.h
        src/combat/CombatResolver.cpp
        src/combat/CombatResolver.h
        src/map/WeatherType.h
        src/combat/TerrainDecorator.h
        src/combat/TerrainDecorator.cpp
        src/combat/WeatherDecorator.h
        src/combat/WeatherDecorator.cpp
)

qt_add_qml_module(appAntWar
    URI AntWar
    QML_FILES
        qml/Main.qml
        qml/screens/MainMenu.qml
        qml/screens/GameScreen.qml
        qml/components/TileView.qml
        qml/components/UnitView.qml
)

target_include_directories(appAntWar PRIVATE
    src
    src/game
    src/models
)

target_link_libraries(appAntWar PRIVATE
    Qt6::Quick
    Qt6::QuickControls2
)
