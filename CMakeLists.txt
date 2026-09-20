cmake_minimum_required(VERSION 3.28)
project(DataProcessingApplication LANGUAGES CXX)

enable_testing()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(data_processing_app src/main.cpp)

target_sources(data_processing_app
    PRIVATE
        FILE_SET CXX_MODULES
        BASE_DIRS
            ${CMAKE_SOURCE_DIR}/src
        FILES
            src/domain/domain.ixx
            src/services/services.ixx
            src/utils/utils.ixx
            src/io/io.ixx
            src/app/app.ixx
)

add_executable(data_pipeline_test tests/data_pipeline_test.cpp)

target_sources(data_pipeline_test
    PRIVATE
        FILE_SET CXX_MODULES
        BASE_DIRS
            ${CMAKE_SOURCE_DIR}/src
        FILES
            src/domain/domain.ixx
            src/services/services.ixx
            src/utils/utils.ixx
            src/io/io.ixx
)

add_test(NAME data_pipeline_test COMMAND data_pipeline_test)
