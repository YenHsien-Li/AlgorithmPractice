add_library(myAlgo STATIC)

target_sources(myAlgo
    PRIVATE
        test.cpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
        FILES
            myAlgo.h
            test.h
)

target_include_directories(myAlgo
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(myAlgo PUBLIC cxx_std_14)
