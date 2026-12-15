#ifndef _GAME_H_
#define _GAME_H_

#include "level_generator.h"
#include "game_field.h"

#include <optional>
#include <memory>


enum class GameStatus {
    kReady, // game made but not started
    kRunning, // playing now
    kLevelComplete, // current completed
    kVictory, // all levels completed (impossible for infinity game)
    kDefeat // проигрыш
};

class Game {
public:
    Game(LevelGenerator* levelGenerator);
    virtual ~Game() = default;

    Robot&  getPlayer();
    GameStatus getStatus() const;
    int getLevelNumber() const;
    std::optional<int> getTotalLevels() const;
    
    Level* nextLevel();
    bool isFinished() const;

    template<typename Input, typename Renderer>
    void Run(Input& input) {
        for (auto level = nextLevel(); level && !isFinished(); level = nextLevel()) {

            Renderer renderer(*level);

            if (getLevelNumber() == 1) { // start(first level) ability choosing
                auto ability = input.ChooseAbility(*player_, false, renderer);
                player_->AddAbility(ability);
            }

            bool ability_failed = false;

            for (int lastRank = player_->GetRank();
                player_->IsAlive() && !level->IsLevelComplete();) {

                renderer.Render(
                    getLevelNumber(),
                    getTotalLevels(),
                    input.GetControls(),
                    ability_failed
                );

                ability_failed = false;

                // reading command
                char command = input.ReadKey();

                if (input.IsExit(command)) return;

                if (input.IsToggleMode(command)) {
                    renderer.ToggleMode();
                    continue;
                }

                auto cmd = input.ReadCommand(*level, command);

                if (cmd) {
                    cmd->Execute();
                    ability_failed = !cmd->IsSuccessful();
                }

                while (lastRank < player_->GetRank()) {
                    bool hasUpgradable =
                        player_->GetAbilities().size() < 4;

                    if (!hasUpgradable) {
                        for (const auto& ability : player_->GetAbilities()) {
                            if (ability->IsUpgradable()) {
                                hasUpgradable = true;
                                break;
                            }
                        }
                    }

                    if (hasUpgradable) {
                        AbilityKind kind =
                            input.ChooseAbility(*player_, true, renderer);

                        if (player_->HasAbility(kind))
                            player_->UpgradeAbility(kind);
                        else
                            player_->AddAbility(kind);
                    }

                    lastRank++;
                }
            }

            renderer.Render(getLevelNumber(), getTotalLevels(), input.GetControls());
        }
    }

private:
    LevelGenerator* levelGenerator_;
    std::unique_ptr<Robot> player_;
    std::unique_ptr<Level> currentLevel_;
    int levelNumber_ = 0;
};


#endif // _GAME_H_
