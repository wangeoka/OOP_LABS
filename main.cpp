#include <iostream>
#include <memory>
#include "funcs/headers/Game.h"
#include "funcs/headers/Render.h"

int main() {
    Game game(10, 10);
    Render renderer;
    
    game.addObstacle(0, 1);
    game.addObstacle(2, 3);
    game.addObstacle(3, 3);
    game.addObstacle(4, 3);
    game.addObstacle(7, 6);

    game.setPlayer(
        std::make_unique<Robot>(100, 20, 50, 100, Team::player),
        0, 0
    );

    game.addEnemy(
        std::make_unique<Robot>(80, 10, 40, 100, Team::enemy),
        5, 5
    );

    while (!game.isGameOver()) {
        renderer.render(game);

        std::cout << "\nTurn: " << game.getTurn() << '\n';

        int row;
        int column;

        std::cout << "Enter target row: ";
        std::cin >> row;

        std::cout << "Enter target column: ";
        std::cin >> column;

        try {
            game.playTurn(row, column);
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << '\n';
        }
    }

    renderer.render(game);

    if (game.isVictory()) {
        std::cout << "\nYOU WIN!\n";
    }
    else {
        std::cout << "\nYOU LOSE!\n";
    }

    return 0;
}