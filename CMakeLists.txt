cmake_minimum_required(VERSION 3.27)

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${CMAKE_CURRENT_SOURCE_DIR}/cmake)
set(MY_PROJECT_NAME clion1)

project(${MY_PROJECT_NAME})

add_compile_options("$<$<C_COMPILER_ID:MSVC>:/utf-8>")
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")



######## Set output directories.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build//bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build/lib)

######## Set C++ 17 standard


set(CMAKE_CXX_STANDARD 17)
include_directories(SYSTEM "C:/Users/Lenovo/Desktop/IRPALNS/include")
add_executable(clion1
        src/main.cpp
        include/node.h
        include/route.h
        include/solution.h
        src/node.cpp
        src/solution.cpp
        src/supplier.cpp
        include/supplier.h
        include/operatorrelated.h
        src/operatorrelated.cpp
        src/Gurobilp.cpp
        include/Gurobilp.h
        include/constructionfunction.h
        src/constructionfunction.cpp
        src/constructionfunction.cpp
        include/ALNS.h
        src/ALNS.cpp
        src/SI.cpp
        include/SI.h
)



######## Add Dependency Library
set(CMAKE_EXE_LINKER_FLAGS "-static")

#################################################### Gurobi ####################################################
set(GUROBI_LIB_DIR "$ENV{GUROBI_HOME}\\lib")
set(GUROBI_INCLUDE_DIR "$ENV{GUROBI_HOME}\\include")

message(STATUS "GUROBI_LIB_DIR: ${GUROBI_LIB_DIR}")
message(STATUS "GUROBI_INCLUDE_DIR: ${GUROBI_INCLUDE_DIR}")

link_directories(${GUROBI_LIB_DIR})
include_directories(${GUROBI_INCLUDE_DIR})
target_link_libraries(${PROJECT_NAME} "${GUROBI_LIB_DIR}\\gurobi110.lib" "${GUROBI_LIB_DIR}\\gurobi_c++mdd2017.lib")



