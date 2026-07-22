add_library(cleaner_robot
    executor.cpp
)

target_include_directories(cleaner_robot
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)
