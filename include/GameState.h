

class GameState {
public:
    enum State {
        Playing,
        Paused,
        GameOver
    };

    GameState();
    ~GameState() = default;

    State current() const;
    bool isPaused() const;
    bool canUpdate() const;

    bool pause();
    bool end();
    bool play();
    bool restart();
private:
    State state;

};