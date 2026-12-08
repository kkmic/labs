#ifndef _GAME_H_
#define _GAME_H_

#include "level_generator.h"
#include "game_field.h"

class IGame {
public:
    virtual ~IGame() = default;

    virtual Robot&                 getPlayer() = 0;
    virtual GameField&             getField() = 0;
    virtual Level*                 nextLevel() = 0;
    virtual bool                   isFinished() = 0;
};

template <typename T>
class Game : public IGame {
    static_assert(std::is_base_of_v<LevelGenerator, T>, "T must derive from LevelGenerator");

public:
    Game(T& levelGenerator): levelGenerator_(levelGenerator),
                             field_(levelGenerator.GetFieldSize()),
                             player_(levelGenerator.CreatePlayer()) {
        player_->SetPosition(0, 0);
    }

    virtual ~Game() = default;

    Robot&     getPlayer() override { return *player_; }
    Level*     nextLevel() override {
        currentLevel_ = levelGenerator_.GenerateNextLevel(getPlayer(), getField());
        return currentLevel_.get();
    }

    GameField& getField() override { return field_; }

    bool isFinished() override {
        return !player_->IsAlive() || !currentLevel_ || currentLevel_->IsLevelComplete();
    }

private:
    T& levelGenerator_;
    
    GameField field_;
    std::unique_ptr<Level> currentLevel_;
    std::unique_ptr<Robot> player_;
};


#endif // _GAME_H_
