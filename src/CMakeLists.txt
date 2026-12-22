include_directories(../include)

set(executables tests main bench)

foreach(exec ${executables})
    add_executable(${exec})

    target_sources(${exec} PRIVATE
        ${exec}.cpp
    )

    target_compile_features(${exec} PRIVATE cxx_std_26)
    target_link_libraries(${exec} PRIVATE GTest::gtest_main PkgConfig::MPFR PkgConfig::GMP)
    target_compile_options(${exec} PRIVATE -g -march=native -ffp-contract=off -freflection)
    target_compile_options(${exec} PRIVATE -mprefer-vector-width=512)

endforeach()

include(GoogleTest)
gtest_discover_tests(tests)