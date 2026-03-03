cmake_minimum_required(VERSION 3.10)
project(CppIDS)

set(CMAKE_CXX_STANDARD 20)

# Find or fetch pugixml
find_package(pugixml QUIET)
if(NOT pugixml_FOUND)
    # Fetch pugixml from git
    include(FetchContent)
    FetchContent_Declare(
        pugixml
        GIT_REPOSITORY https://github.com/zeux/pugixml.git
        GIT_TAG v1.13
    )
    FetchContent_MakeAvailable(pugixml)
endif()

add_executable(CppIDS 
    main.cpp
    src/ids_reader.cpp
    src/ids_writer.cpp
    src/ids_logger.cpp
)

target_include_directories(CppIDS PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(CppIDS PRIVATE pugixml)
