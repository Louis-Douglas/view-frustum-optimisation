add_executable(stars-unit)
add_executable(stars-benchmark)
target_link_libraries(stars-unit GTest::GTest)
target_link_libraries(stars-benchmark benchmark::benchmark)
target_include_directories(stars-unit PRIVATE ../../../include)
target_include_directories(stars-benchmark PRIVATE ../../../include)

target_sources(stars-unit
        PRIVATE
        stars_unit.cpp
        ../../../src/stars/main.cpp
        ../../../src/stars/octree.cpp
)

target_sources(stars-benchmark
        PRIVATE
        stars_bench.cpp
#        ../../../../include/src/stars/main.hpp
        ../../../src/stars/main.cpp
        ../../../src/stars/octree.cpp
)
set(BENCHMARK_FORMAT "csv" CACHE STRING "Benchmark output format: console, json, or csv")

#target_sources(stars-benchmark
#        PRIVATE
#        stars_bench.cpp
#)