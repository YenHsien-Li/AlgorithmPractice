include(GoogleTest)

add_executable(AlgorithmPracticeUnitTest
    first_test.cpp
)

target_link_libraries(AlgorithmPracticeUnitTest
    PRIVATE
        GTest::gtest_main
        myAlgo
)

gtest_discover_tests(AlgorithmPracticeUnitTest)
