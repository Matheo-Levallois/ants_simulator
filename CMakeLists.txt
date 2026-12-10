cmake_minimum_required(VERSION 3.10.0)
project(fourmis_cpp VERSION 0.1.0 LANGUAGES C CXX)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(fourmis_cpp
    main.cpp
    src/Cell.cpp
    src/Colony.cpp
    src/Empty.cpp
    src/Field.cpp
    src/Food.cpp
    src/Obstacle.cpp
    src/Action/ScoutMove.cpp
    src/Action/SoldierMove.cpp
    src/Action/WorkerMove.cpp
    src/Action/BabyMove.cpp
    src/Ants/Ant.cpp
    src/Ants/Queen.cpp
    src/Ants/Scout.cpp
    src/Ants/Soldier.cpp
    src/Ants/Worker.cpp
)
target_include_directories(fourmis_cpp PRIVATE include)
target_compile_features(fourmis_cpp PRIVATE cxx_std_17)
target_link_libraries(fourmis_cpp PRIVATE sfml-graphics sfml-window sfml-system)

include(CTest)
enable_testing()

