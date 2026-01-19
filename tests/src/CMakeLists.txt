find_package(benchmark)
if ( benchmark_FOUND )
endif()

find_package(GTest REQUIRED)
if ( GTest_FOUND )
    add_subdirectory( stars )
endif()