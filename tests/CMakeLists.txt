find_package(GTest REQUIRED)
add_executable(test test.cpp)
target_link_libraries(
    test PRIVATE
    matrix
    GTest::gtest
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(test)

target_compile_features(test PRIVATE cxx_std_23)
