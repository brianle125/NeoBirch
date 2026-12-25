find_package(GTest REQUIRED CONFIG)

set(LIB_SOURCES
    ../src/Vector2D.cpp
    ../src/ECS/ECS.cpp
    ../src/GameState.cpp
    ../src/PauseMenu.cpp
)


set(TEST_SOURCES
    main.cpp
    testComponents.cpp
    testVector2D.cpp
    testGameState.cpp
    testPauseMenu.cpp
)

add_library(NeoBirchLib STATIC ${LIB_SOURCES})

target_include_directories(NeoBirchLib PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/../include"
)

target_link_libraries(NeoBirchLib PUBLIC ${SDL3_DEPENDENCIES})

add_executable(NeoBirchTests ${TEST_SOURCES})
target_compile_definitions(NeoBirchTests PRIVATE SDL_MAIN_HANDLED)

target_include_directories(NeoBirchTests PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../include"
)

target_link_libraries(NeoBirchTests PRIVATE
    NeoBirchLib
    GTest::gtest
)

include(GoogleTest)

gtest_discover_tests(NeoBirchTests)
