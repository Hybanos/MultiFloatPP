include_directories(../include)

add_executable(main)

target_sources(main PRIVATE
    main.cpp
)

target_compile_features(main PRIVATE cxx_std_23)
target_compile_options(main PRIVATE -g -march=native -ffp-contract=off)