# CMakeLists.txt of the TI301 project - the forest and the light
#
# For CLion or from the command line:
#   cmake -S . -B build
#   cmake --build build

cmake_minimum_required(VERSION 3.10)
project(foret C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(foret
        src/main.c
        src/arbre.c include/arbre.h
        src/queue.c include/queue.h
        src/croissance.c include/croissance.h
        src/croissance_step.c include/croissance_step.h
        src/croissance_lumiere.c include/croissance_lumiere.h
        src/sauver_arbre.c include/sauver_arbre.h
        utils/src/arbres_utils.c utils/include/arbres_utils.h
        utils/src/dessin.c utils/include/dessin.h
        utils/src/alea.c utils/include/alea.h)

# step 1: getting started with the environment (read, display, draw, animate a tree)
add_executable(etape_1
        src/main_etape1.c
        src/arbre.c include/arbre.h
        utils/src/arbres_utils.c utils/include/arbres_utils.h
        utils/src/dessin.c utils/include/dessin.h
        utils/src/alea.c utils/include/alea.h)

# step 2: growing a tree in full light (growth functions, queue of branches)
add_executable(etape_2
        src/main_etape2.c
        src/arbre.c include/arbre.h
        src/queue.c include/queue.h
        src/croissance.c include/croissance.h
        src/croissance_step.c include/croissance_step.h
        src/croissance_lumiere.c include/croissance_lumiere.h
        utils/src/arbres_utils.c utils/include/arbres_utils.h
        utils/src/dessin.c utils/include/dessin.h
        utils/src/alea.c utils/include/alea.h)

# part 2, step 2: number of branches depending on the light
add_executable(p2_etape_2
        src/main_p2_etape2.c
        src/croissance_lumiere.c include/croissance_lumiere.h
        utils/src/alea.c utils/include/alea.h)

# step 4: save the trees! (saving a tree to a file, using a breadth-first traversal)
add_executable(etape_4
        src/main_etape4.c
        src/arbre.c include/arbre.h
        src/queue.c include/queue.h
        src/croissance.c include/croissance.h
        src/sauver_arbre.c include/sauver_arbre.h
        utils/src/arbres_utils.c utils/include/arbres_utils.h
        utils/src/alea.c utils/include/alea.h)

# settings common to all targets
foreach (cible foret etape_1 etape_2 etape_4 p2_etape_2)
    # the project's .h files and those of the provided utilities
    target_include_directories(${cible} PRIVATE include utils/include)

    target_compile_options(${cible} PRIVATE -Wall -Wextra)

    # math library (math.h), not needed with MSVC
    if (NOT MSVC)
        target_link_libraries(${cible} PRIVATE m)
    endif ()
endforeach ()

# next parts of the project: each file, provided later, declares its targets and their settings
include(cmake/partie2.cmake OPTIONAL)
include(cmake/partie3.cmake OPTIONAL)
