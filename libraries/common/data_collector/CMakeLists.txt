add_library(data_collector
    src/data_collector.cpp
    src/data_processor.cpp
)

target_include_directories(data_collector
    PUBLIC
        $(CMAKE_CURRENT_SOURCE_DIR)/include
)

target_link_libraries(data_collector
    PUBLIC
        Qt6::Core
        crawler
)