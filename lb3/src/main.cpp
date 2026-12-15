#include <iostream>
#include "console_renderer.h"
#include "level.h"
#include "game.h"
#include "command.h"
#include "console_input.h"

#include <cstdlib>
#include <ctime>

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr))); // изменяем все последующ. вызовы std::rand()

    RandomLevelGenerator<5> generator;
    Game game(&generator);

    // FileLevelGenerator fg("");
    // game = std::make_unique<Game<FileLevelGenerator>>(fg);

    ConsoleInput input;

    game.Run<ConsoleInput, ConsoleRenderer>(input);
    
    if (game.getStatus() == GameStatus::kVictory) {
        std::cout << "Все уровни пройдены. Победа!\n";
    }

    return 0;
}