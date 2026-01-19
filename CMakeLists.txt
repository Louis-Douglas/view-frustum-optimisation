cmake_minimum_required(VERSION 3.13)

if(DEFINED ENV{VCPKG_ROOT} AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
      CACHE STRING "")
endif()

project(COMP203_Assignment)
set(CMAKE_CXX_STANDARD 17)
#set(CMAKE_BUILD_TYPE Release)

add_subdirectory(tests/src)


# Stars
add_executable(stars)
target_include_directories(stars PRIVATE include)
target_sources(stars
		PRIVATE
		src/stars/main.cpp
		src/stars/octree.cpp
)

# Import
add_executable(import)
target_include_directories(import PRIVATE include)
target_sources(import
		PRIVATE
		src/stars/importStars.cpp
)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/data/gaia-dr2-rave-35.csv ${CMAKE_CURRENT_BINARY_DIR}/gaia-dr2-rave-35.csv COPYONLY)
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/data/processed_objects.csv ${CMAKE_CURRENT_BINARY_DIR}/processed_objects.csv COPYONLY)


# Setup glm library
find_package(glm CONFIG REQUIRED)
target_link_libraries(stars PRIVATE glm::glm)
target_link_libraries(import PRIVATE glm::glm)




