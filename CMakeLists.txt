cmake_minimum_required(VERSION 3.16)
project(sis LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED libpqxx)

add_library(sis_core STATIC
    src/Logger.cpp
    src/Validator.cpp
    src/Database.cpp
)
target_include_directories(sis_core PUBLIC include ${PQXX_INCLUDE_DIRS})
target_link_directories(sis_core PUBLIC ${PQXX_LIBRARY_DIRS})
target_link_libraries(sis_core PUBLIC ${PQXX_LIBRARIES} pq)

add_executable(sis src/main.cpp)
target_link_libraries(sis PRIVATE sis_core)

enable_testing()
add_executable(sis_tests tests/test_main.cpp)
target_link_libraries(sis_tests PRIVATE sis_core)
add_test(NAME sis_tests COMMAND sis_tests)
