add_library(myAlgo STATIC)

target_sources(myAlgo
    PRIVATE
        gaussian_filter.cpp
        image.cpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
        FILES
            gaussian_filter.h
            image.h
            myAlgo.h
)

target_include_directories(myAlgo
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(myAlgo PUBLIC cxx_std_14)
