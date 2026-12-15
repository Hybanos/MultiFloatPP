cmake_minimum_required(VERSION 3.25)
project(MultiFloatsPP LANGUAGES CXX)

include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY
    https://github.com/google/googletest.git
    GIT_TAG v1.17.0
)
FetchContent_MakeAvailable(googletest)

# MPFR/GMP are autotools projects (no CMakeLists.txt), so FetchContent cannot
# build them directly. Use the system installation via pkg-config instead;
# the resulting PkgConfig::MPFR / PkgConfig::GMP targets carry include paths
# and link flags (mpfr depends on gmp).
find_package(PkgConfig REQUIRED)
pkg_check_modules(MPFR REQUIRED IMPORTED_TARGET mpfr)
pkg_check_modules(GMP REQUIRED IMPORTED_TARGET gmp)

add_subdirectory(src)