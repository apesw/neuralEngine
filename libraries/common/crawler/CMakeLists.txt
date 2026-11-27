
find_package(Qt6 REQUIRED COMPONENTS Core)

add_library(crawler
    src/crawler_engine.cpp
    src/data_validator.cpp
)

target_include_directories(crawler
    PUBLIC
        $(CMAKE_CURRENT_SOURCE_DIR)/include
)

target_link_libraries(crawler
    PUBLIC
        Qt6::Core
        core_orchestrator
        interface
        data_collector
)