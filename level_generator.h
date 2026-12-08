#ifndef _LEVEL_GENERATOR_H_
#define _LEVEL_GENERATOR_H_

#include "level.h"
#include "status.h"
#include <stdint.h>
#include <functional>

using RobotGenerator = std::function<std::unique_ptr<Robot>>(int x, int y, int placed);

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
        if (INT32_MAX == N || generated_ < N) {
            player.SetPosition(0, 0); 
            player.AddAbility(start_ability);

            int fx = field.GetWidth() / 2 - 1; // place of factory
            int fy = field.GetHeight() / 2 - 1;

            for(int dy = 0; dy < 2; dy++) {
                for(int dx = 0; dx < 2; dx++) {
                    field.SetPassable(fx + dx, fy + dy, false);
                }
            }

            field.SetPassable(1, 1, false); // walls
            field.SetPassable(2, 2, false);
            field.SetPassable(3, 1, false);
            field.SetPassable(4, 4, false);
            field.SetPassable(4, 5, false);
            field.SetPassable(10, 3, false);

            field.SetPassCost(5, 5, 3); // swamp (cost == 3)
            field.SetPassCost(6, 5, 3);
            field.SetPassCost(3, 10, 3);
            field.SetPassCost(2, 10, 3);
            field.SetPassCost(2, 11, 3);

            field.SetPassCost(8, 8, 2); // dirt (cost == 2)
            field.SetPassCost(9, 8, 2);
            field.SetPassCost(8, 9, 2);

            GenerateCellStatuses(field);

            std::vector<std::unique_ptr<Robot>> enemies;
            std::vector<std::unique_ptr<Robot>> friends;

            Generate(player, field, 3, enemies, [](int x, int y, int placed) {
                auto enemy = std::make_unique<Robot>("Enemy" + std::to_string(placed), 40, 40, 5, 30, 30, 0, 100, 3, 1);
                enemy->SetPosition(x, y);
                enemy->AddAbility((std::rand() % 2) ? AbilityKind::kHeal : AbilityKind::kTeleport); // Heal or Teleport for enemy
                return enemy;
            });

            Generate(player, field, 1, friends, [](int x, int y, int placed) {
                auto friendInstance = std::make_unique<Robot>("Friend" + std::to_string(placed), 40, 40, 0, 20, 20, 0, 100, 1, 1);
                friendInstance->SetPosition(x, y);
                return friendInstance;
            });

            return std::make_unique<Level>(player, field, std::make_unique<RobotFactory>(fx, fy, 5), enemies, friends);
        } else {
            return nullptr;
        }
    }


private:
    void Generate(Robot& player, GameField& field, int count, const std::vector<std::unique_ptr<Robot>>& target, RobotGenerator rg) {
        int placed = 0;
        for (int y = 0; y < field.GetHeight() && placed < count; y++) {
            for (int x = 0; x < field.GetWidth() && placed < count; x++) {
                if (!field.IsPassable(x, y)) continue;
                if (player.GetX() == x && player.GetY() == y) continue;
                if (IsOccupiedExcept(x, y, nullptr)) continue;

                target.push_back(std::move(rg(x, y, placed)));
                placed++;
            }
        }
    }

    // statuses
    void GenerateCellStatuses(GameField& field) {
        for (int y = 0; y < field.GetHeight(); ++y) {
            for (int x = 0; x < field.GetWidth(); ++x) {
                if (!field.IsPassable(x, y)) continue;
                int roll = std::rand() % 100;
                if (roll < kChanceTwoStatuses) {
                    // 10% — два статуса
                    field.AddStatusToCell(x, y, RandomStatus());
                    field.AddStatusToCell(x, y, RandomStatus());
                } else if (roll < kChanceTwoStatuses + kChanceOneStatus) {
                    // 15% — один статус
                    field.AddStatusToCell(x, y, RandomStatus());
                }
                // остальные 75% — без статусов
            }
        }
    }

    std::unique_ptr<IStatus> RandomStatus() {
        switch (std::rand() % 5) {
            case 0: return CreateSlowStatus();
            case 1: return CreateOverloadStatus();
            case 2: return CreateBurningStatus(kBurningCellTurns, kBurningCellDamage);
            case 3: return CreateShieldStatus(kShieldCellAmount);
            default: return CreateItemPickupStatus();   // 20% — предмет (всего 5 шт. => 5*20=100)
        }
}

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

    std::unique_ptr<Level> GenerateNextLevel(Robot& player, GameField& field) override {
        return nullptr;
    }
private:
    const std::string fileName_;
};

using IndefiniteLevelGenerator = RandomLevelGenerator<INT32_MAX>;

#endif // _LEVEL_GENERATOR_H_