include(GoogleTest)

add_executable(AlgorithmPracticeUnitTest
    gaussian_filter_test.cpp
)

target_link_libraries(AlgorithmPracticeUnitTest
    PRIVATE
        GTest::gtest_main
        myAlgo
)

gtest_discover_tests(AlgorithmPracticeUnitTest)
