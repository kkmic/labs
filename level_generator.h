#ifndef _LEVEL_GENERATOR_H_
#define _LEVEL_GENERATOR_H_

#include "level.h"
#include <stdint.h>

class LevelGenerator {
public:
    virtual ~LevelGenerator() = default;

    std::pair<int, int>    GetFieldSize() { return {15, 15}; }
    std::unique_ptr<Robot> CreatePlayer() { return std::make_unique<Robot>("Player", 100, 100, 10, 40, 50, 0, 100, 3, 2); }

    virtual std::unique_ptr<Level> GenerateNextLevel(Robot& player, GameField& field) = 0;
};

template<int32_t N>
class RandomLevelGenerator : public LevelGenerator {
public:
         RandomLevelGenerator() = default;
virtual ~RandomLevelGenerator() = default;

    // No copy, no move. Just work with instance reference or pointer
    RandomLevelGenerator(const RandomLevelGenerator&) = delete;
    RandomLevelGenerator& operator=(const RandomLevelGenerator&) = delete;
    RandomLevelGenerator(RandomLevelGenerator&&) = delete;
    RandomLevelGenerator& operator=(RandomLevelGenerator&&) = delete;

    std::unique_ptr<Level> GenerateNextLevel(Robot& player, GameField& field) override {
        if constexpr (INT32_MAX == N) {
            player.SetPosition(0, 0); 

            auto level = std::make_unique<Level>(player, field);

            return level;
        } else if (generated_ < N) {
            player.SetPosition(0, 0); 

            return nullptr;
        } else {
            return nullptr;
        }

    }

private:
    // void Configure(AbilityKind start_ability) {
    //     int fx = field_.GetWidth() / 2 - 1; // place of factory
    //     int fy = field_.GetHeight() / 2 - 1;

    //     for(int dy = 0; dy < 2; dy++) {
    //         for(int dx = 0; dx < 2; dx++) {
    //             field_.SetPassable(fx + dx, fy + dy, false);
    //         }
    //     }

    //     robotFactory_ = std::make_unique<RobotFactory>(fx, fy, 5);

    //     field_.SetPassable(1, 1, false); // walls
    //     field_.SetPassable(2, 2, false);
    //     field_.SetPassable(3, 1, false);
    //     field_.SetPassable(4, 4, false);
    //     field_.SetPassable(4, 5, false);
    //     field_.SetPassable(10, 3, false);

    //     field_.SetPassCost(5, 5, 3); // swamp (cost == 3)
    //     field_.SetPassCost(6, 5, 3);
    //     field_.SetPassCost(3, 10, 3);
    //     field_.SetPassCost(2, 10, 3);
    //     field_.SetPassCost(2, 11, 3);

    //     field_.SetPassCost(8, 8, 2); // dirt (cost == 2)
    //     field_.SetPassCost(9, 8, 2);
    //     field_.SetPassCost(8, 9, 2);

    //     GenerateEnemies(3);
    //     GenerateFriends(1);

    //     player_.AddAbility(start_ability);
    //     GenerateCellStatuses();
    // }

    // void GenerateEnemies(int count) {
    //     int placed = 0;
    //     for (int y = 0; y < field_.GetHeight() && placed < count; y++) {
    //         for (int x = 0; x < field_.GetWidth() && placed < count; x++) {
    //             if (!field_.IsPassable(x, y)) continue;
    //             if (player_.GetX() == x && player_.GetY() == y) continue;
    //             if (IsOccupiedExcept(x, y, nullptr)) continue;

    //             auto enemy = std::make_unique<Robot>(
    //                 "Enemy" + std::to_string(placed), 40, 40, 5, 30, 30, 0, 100, 3, 1);
    //             enemy->SetPosition(x, y);
    //             // Heal or Teleport for enemy
    //             enemy->AddAbility((std::rand() % 2) ? AbilityKind::kHeal : AbilityKind::kTeleport);
    //             enemies_.push_back(std::move(enemy));
    //             placed++;
    //         }
    //     }
    // }

    // void GenerateFriends(int count) {
    //     int placed = 0;
    //     for (int y = 0; y < field_.GetHeight() && placed < count; y++) {
    //         for (int x = 0; x < field_.GetWidth() && placed < count; x++) {
    //             if (!field_.IsPassable(x, y)) continue;
    //             if (player_.GetX() == x && player_.GetY() == y) continue;
    //             if (IsOccupiedExcept(x, y, nullptr)) continue;

    //             auto friend_ = std::make_unique<Robot>(
    //                 "Friend" + std::to_string(placed), 40, 40, 0, 20, 20, 0, 100, 1, 1);
    //             friend_->SetPosition(x, y);
    //             friends_.push_back(std::move(friend_));
    //             placed++;
    //         }
    //     }
    // }

    int generated_{0};
};

class FileLevelGenerator : public LevelGenerator {
public:
         FileLevelGenerator(const std::string& fileName): fileName_(fileName) {}
virtual ~FileLevelGenerator() = default;

    // No copy, no move. Just work with instance reference or pointer
    FileLevelGenerator(const FileLevelGenerator&) = delete;
    FileLevelGenerator& operator=(const FileLevelGenerator&) = delete;
    FileLevelGenerator(FileLevelGenerator&&) = delete;
    FileLevelGenerator& operator=(FileLevelGenerator&&) = delete;

    std::unique_ptr<Level> GenerateNextLevel(Robot& player, GameField& field) override;
private:
    const std::string fileName_;
};

using IndefiniteLevelGenerator = RandomLevelGenerator<INT32_MAX>;

#endif // _LEVEL_GENERATOR_H_