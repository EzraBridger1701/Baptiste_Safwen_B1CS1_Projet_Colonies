cmake_minimum_required(VERSION 3.15)
project(Colonies C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -Werror -g")
include_directories(headers tests/unity)

# Les nouvelles parties ajoutent leurs fichiers : pas de liste à tenir à jour.
file(GLOB SOURCES CONFIGURE_DEPENDS src/*.c)
set(LIB_SOURCES ${SOURCES}
        life.c)
list(FILTER LIB_SOURCES EXCLUDE REGEX "src/main\\.c$")

add_executable(main ${SOURCES})

# Les programmes lancés depuis CLion s'exécutent dans le dossier de build.
file(COPY patterns DESTINATION ${CMAKE_BINARY_DIR})
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/output)

file(GLOB PARTS CONFIGURE_DEPENDS RELATIVE ${CMAKE_SOURCE_DIR}/tests ${CMAKE_SOURCE_DIR}/tests/part*)
foreach(PART ${PARTS})
    file(GLOB TEST_SOURCES CONFIGURE_DEPENDS tests/${PART}/*.c)
    add_executable(test_${PART} ${LIB_SOURCES} tests/unity/unity.c ${TEST_SOURCES})
endforeach()
