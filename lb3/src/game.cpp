#include"game.h"

Game::Game(LevelGenerator* levelGenerator) 
    : levelGenerator_(levelGenerator), player_(levelGenerator->CreatePlayer()) {}

Robot& Game::getPlayer() {
    return *player_;
}

GameStatus Game::getStatus() const {
    if (!player_->IsAlive()) {
        return GameStatus::kDefeat;
    }

    if (!currentLevel_) {
        return GameStatus::kReady;
    }

    if (!currentLevel_->IsLevelComplete()) {
        return GameStatus::kRunning;
    }

    const auto total = getTotalLevels();

    if (total && levelNumber_ >= total.value()) {
        return GameStatus::kVictory;
    }

    return GameStatus::kLevelComplete;
}

bool Game::isFinished() const {
    const auto status = getStatus();
    return status == GameStatus::kVictory || status == GameStatus::kDefeat;
}

int Game::getLevelNumber() const {
    return levelNumber_;
}

std::optional<int> Game::getTotalLevels() const {
    return levelGenerator_->GetTotalLevels();
}

Level* Game::nextLevel() {
    const auto status = getStatus();
    if (status != GameStatus::kReady && status != GameStatus::kLevelComplete) {
        return nullptr;
    }
    auto next = levelGenerator_->GenerateNextLevel(getPlayer());  
    if (!next) {
        return nullptr;
    }

    if (status == GameStatus::kLevelComplete) {
        player_->ClearStatuses();
        player_->SetEnergy(player_->GetMaxEnergy());
    }
    currentLevel_ = std::move(next);

    levelNumber_++;
    return currentLevel_.get();
}
