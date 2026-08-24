project(Gomoku VERSION 1.0.0)

set(Gomoku_SOURCES
    ./GomokuApp.cpp
)

include(${CMAKE_SOURCE_DIR}/NeoSekaiEngine-0.3.0/engine/cmake/platform_config.cmake)

add_executable(Gomoku ${Gomoku_SOURCES})
target_link_libraries(Gomoku PUBLIC SekaiEngine)
target_include_directories(Gomoku PUBLIC ${CMAKE_SOURCE_DIR}/NeoSekaiEngine-0.3.0/engine/include)
target_compile_definitions(Gomoku PRIVATE HAS_ENTRY_POINT)

configure_platform_and_web(Gomoku "${CMAKE_SOURCE_DIR}/assets")
