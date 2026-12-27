cmake_minimum_required(VERSION 3.16)
project(shop_cart LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---- Опции для покрытия ----
option(ENABLE_COVERAGE "Enable coverage instrumentation" OFF)
if(ENABLE_COVERAGE)
    add_compile_options(--coverage -O0 -g)
    add_link_options(--coverage)
endif()

# ---- GoogleTest через FetchContent ----
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# ---- Библиотека с бизнес-логикой ----
add_library(shop_cart_lib
    src/product.cpp
    src/promo.cpp
    src/shopping_cart.cpp
)
target_include_directories(shop_cart_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

# ---- Тесты ----
enable_testing()
add_executable(shop_cart_tests
    tests/product_test.cpp
    tests/promo_test.cpp
    tests/shopping_cart_test.cpp
)
target_link_libraries(shop_cart_tests PRIVATE shop_cart_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(shop_cart_tests)