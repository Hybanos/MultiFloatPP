include_directories(../include)

add_executable(tests)

target_sources(tests PRIVATE
    tests.cpp
)

target_compile_features(tests PRIVATE cxx_std_23)
target_link_libraries(tests PRIVATE GTest::gtest_main PkgConfig::MPFR PkgConfig::GMP)
target_compile_options(tests PRIVATE -g -march=native -ffp-contract=off -fopenmp)

include(GoogleTest)
gtest_discover_tests(tests)