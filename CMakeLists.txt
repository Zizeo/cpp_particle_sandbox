cmake_minimum_required(VERSION 3.16)
project(ParticleSandbox)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Force Clang if g++ is missing
if(NOT CMAKE_CXX_COMPILER)
    find_program(CLANG_PATH clang++)
    if(CLANG_PATH)
        set(CMAKE_CXX_COMPILER ${CLANG_PATH})
    endif()
endif()

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(ParticleSandbox 
    src/main.cpp 
    src/Sandbox.cpp
    src/MainWindow.cpp
    src/SandboxWidget.cpp
    src/behaviors/ParticleBehavior.cpp
    src/behaviors/FluidBehavior.cpp
    src/behaviors/FallingSolidBehavior.cpp
    src/behaviors/EmptyBehavior.cpp
    src/behaviors/SandBehavior.cpp
    src/behaviors/WaterBehavior.cpp
    src/behaviors/AcidBehavior.cpp
    src/behaviors/FireBehavior.cpp
    src/behaviors/SteamBehavior.cpp
    src/behaviors/OilBehavior.cpp
    src/behaviors/LavaBehavior.cpp
    src/behaviors/PlantBehavior.cpp
    src/behaviors/MetalBehavior.cpp
    src/behaviors/StoneBehavior.cpp
    src/behaviors/WoodBehavior.cpp
    src/behaviors/IceBehavior.cpp
    src/behaviors/GasBehavior.cpp
    src/behaviors/GunPowderBehavior.cpp
)

target_link_libraries(ParticleSandbox PRIVATE Qt6::Widgets)
