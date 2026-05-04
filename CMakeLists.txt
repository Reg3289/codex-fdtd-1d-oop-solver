cmake_minimum_required(VERSION 3.15)

project(FDTD_Solver VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenMP REQUIRED)

add_executable(fdtd_1D_OOP_Solver
    src/main.cpp
    include/Boundary.h
    include/BraggGrating.h
    include/Device.h
    include/FabryPerotCavity.h
    include/Grid1D.h
    include/Simulation.h
    include/Source.h
)

target_include_directories(fdtd_1D_OOP_Solver
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(OpenMP_CXX_FOUND)
    target_link_libraries(fdtd_1D_OOP_Solver PRIVATE OpenMP::OpenMP_CXX)
endif()
