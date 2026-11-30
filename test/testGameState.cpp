#include <gtest/gtest.h>

#include "GameState.h"

TEST(GameStateTest, StartsInPlayingState) {
    GameState state;

    EXPECT_EQ(state.current(), GameState::Playing);
    EXPECT_TRUE(state.canUpdate());
}

TEST(GameStateTest, PauseAndResumePlayingState) {
    GameState state;

    EXPECT_TRUE(state.pause());
    EXPECT_EQ(state.current(), GameState::Paused);
    EXPECT_TRUE(state.isPaused());
    EXPECT_FALSE(state.canUpdate());

    EXPECT_TRUE(state.play());
    EXPECT_EQ(state.current(), GameState::Playing);
    EXPECT_FALSE(state.isPaused());
    EXPECT_TRUE(state.canUpdate());
}

TEST(GameStateTest, RepeatedTransitionsAreRejected) {
    GameState state;

    EXPECT_TRUE(state.pause());
    EXPECT_FALSE(state.pause());
    EXPECT_TRUE(state.end());
    EXPECT_FALSE(state.end());
}

TEST(GameStateTest, EndStopsSimulation) {
    GameState state;

    EXPECT_TRUE(state.end());
    EXPECT_EQ(state.current(), GameState::GameOver);
    EXPECT_FALSE(state.canUpdate());

    EXPECT_FALSE(state.end());
    EXPECT_FALSE(state.pause());
    EXPECT_FALSE(state.play());
}

TEST(GameStateTest, RestartReturnsFromGameOverToPlaying) {
    GameState state;

    EXPECT_TRUE(state.end());
    EXPECT_TRUE(state.restart());
    EXPECT_EQ(state.current(), GameState::Playing);
    EXPECT_TRUE(state.canUpdate());

    EXPECT_FALSE(state.restart());
}
