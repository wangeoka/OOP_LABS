
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <sstream>

#include "funcs/headers/Robot.h"
#include "funcs/headers/Cell.h"
#include "funcs/headers/Map.h"
#include "funcs/headers/Game.h"
#include "funcs/headers/Render.h"

int passed = 0;
int failed = 0;

// Основная функция проверки
void check(bool condition, const std::string& name) {
    if (condition) {
        std::cout << "[PASS] " << name << '\n';
        passed++;
    }
    else {
        std::cout << "[FAIL] " << name << '\n';
        failed++;
    }
}

// Проверка исключений и сообщений
template <typename Exception, typename Function>
void checkException(
    Function function,
    const std::string& expectedMessage,
    const std::string& name
) {
    try {
        function();
        check(false, name);
    }
    catch (const Exception& e) {
        check(expectedMessage == e.what(), name);
    }
    catch (...) {
        check(false, name);
    }
}

// ROBOT TESTS

void testRobot() {
    std::cout << "\n========== ROBOT TESTS ==========\n";

    // Проверка восстановления энергии
    Robot energyRobot(100, 20, 50, 100, Team::player);

    energyRobot.spendEnergy(30);
    energyRobot.restoreEnergy(10);

    check(
        energyRobot.getEnergy() == 30,
        "Energy restoration"
    );

    // Проверка ограничения максимального здоровья
    Robot healingRobot(100, 20, 50, 100, Team::player);

    healingRobot.takeDamage(50);
    healingRobot.heal(100);

    check(
        healingRobot.getHealth() == 100,
        "Health cannot exceed maximum"
    );

    // Проверка ограничения максимальной энергии
    energyRobot.restoreEnergy(100);

    check(
        energyRobot.getEnergy() == 50,
        "Energy cannot exceed maximum"
    );

    // Проверка недостатка энергии
    Robot tiredRobot(100, 20, 50, 100, Team::player);

    check(
        !tiredRobot.spendEnergy(60),
        "Cannot spend more energy than available"
    );

    check(
        tiredRobot.getEnergy() == 50,
        "Energy remains unchanged after failed spending"
    );

    // Проверка повышения уровня
    Robot experiencedRobot(100, 20, 50, 100, Team::player);

    experiencedRobot.gainExperience(100);

    check(experiencedRobot.getRank() == 2, "Robot levels up");
    check(experiencedRobot.getMaxHealth() == 120, "Level increases max health");
    check(experiencedRobot.getAttack() == 25, "Level increases attack");
    check(experiencedRobot.getMaxEnergy() == 60, "Level increases max energy");
    Robot player(100, 20, 50, 100, Team::player);
    Robot enemy(80, 10, 40, 100, Team::enemy);

    check(player.getHealth() == 100, "Robot initial health");
    check(player.getEnergy() == 50, "Robot initial energy");
    check(player.isAlive(), "Robot is alive");

    player.takeDamage(30);
    check(player.getHealth() == 70, "Taking damage");

    player.takeDamage(100);
    check(player.getHealth() == 0, "Health cannot become negative");
    check(!player.isAlive(), "Robot dies at zero health");

    Robot attacker(100, 20, 50, 100, Team::player);
    Robot target(80, 10, 40, 100, Team::enemy);

    attacker.interact(target);
    check(target.getHealth() == 60, "Enemy receives attack damage");

    Robot ally(100, 15, 50, 100, Team::player);
    ally.takeDamage(30);

    attacker.interact(ally);
    check(ally.getHealth() == 80, "Ally receives healing");

    checkException<std::invalid_argument>(
        [&]() { attacker.interact(attacker); },
        "Robot cannot interact with itself.",
        "Robot cannot interact with itself"
    );

    Robot deadRobot(100, 20, 50, 100, Team::player);
    deadRobot.takeDamage(100);

    checkException<std::invalid_argument>(
        [&]() { deadRobot.interact(target); },
        "Robot must be alive",
        "Dead robot cannot interact"
    );
}

// CELL TESTS

void testCell() {
    std::cout << "\n========== CELL TESTS ==========\n";

    Cell cell(true);

    check(cell.isWalkable(), "Cell is walkable");
    check(!cell.isOccupied(), "Cell is initially empty");
    check(cell.getRobot() == nullptr, "Empty cell returns nullptr");

    Robot player(100, 20, 50, 100, Team::player);

    cell.setRobot(&player);

    check(cell.isOccupied(), "Cell becomes occupied");
    check(cell.getRobot() == &player, "Cell stores correct robot");

    checkException<std::invalid_argument>(
        [&]() { cell.setRobot(&player); },
        "Cell is occupied",
        "Cannot place robot into occupied cell"
    );

    cell.removeRobot();

    check(!cell.isOccupied(), "Removing robot frees cell");
    check(cell.getRobot() == nullptr, "Removed robot pointer is nullptr");

    Cell wall(false);

    check(!wall.isWalkable(), "Wall is not walkable");

    checkException<std::invalid_argument>(
        [&]() { wall.setRobot(&player); },
        "Cell is not walkable",
        "Cannot place robot into wall"
    );
}

// MAP TESTS

void testMap() {
    std::cout << "\n========== MAP TESTS ==========\n";

    Map map(10, 10);

    check(map.getRows() == 10, "Map rows");
    check(map.getColumns() == 10, "Map columns");

    checkException<std::invalid_argument>(
        []() { Map invalid(4, 10); },
        "Invalid map size",
        "Map rejects size below minimum"
    );

    checkException<std::invalid_argument>(
        []() { Map invalid(51, 10); },
        "Invalid map size",
        "Map rejects size above maximum"
    );

    checkException<std::out_of_range>(
        [&]() { map.getCell(-1, 0); },
        "Invalid cell coordinates",
        "Map rejects negative coordinates"
    );

    checkException<std::out_of_range>(
        [&]() { map.getCell(10, 0); },
        "Invalid cell coordinates",
        "Map rejects coordinates outside boundaries"
    );

    map.setUnwalkable(0, 2);

    check(!map.getCell(0, 2).isWalkable(),
        "Cell becomes unwalkable");

    Robot player(100, 20, 50, 100, Team::player);

    map.placeRobot(player, 0, 0);

    check(map.getCell(0, 0).getRobot() == &player,
          "Robot placed on map");

    // Проверка обычного перемещения
    map.moveRobot(0, 0, 0, 1);

    check(map.getCell(0, 0).getRobot() == nullptr,
          "Source cell becomes empty");

    check(map.getCell(0, 1).getRobot() == &player,
          "Robot reaches destination");

    check(player.getEnergy() == 49,
          "Movement consumes one energy");

    // Проверка перемещения на недопустимое расстояние
    checkException<std::invalid_argument>(
        [&]() { map.moveRobot(0, 1, 2, 2); },
        "Invalid movement distance",
        "Map rejects non-adjacent movement"
    );

    // Проверка пустой исходной клетки
    checkException<std::invalid_argument>(
        [&]() { map.moveRobot(5, 5, 5, 6); },
        "Source cell is empty",
        "Cannot move robot from empty cell"
    );

    checkException<std::invalid_argument>(
        [&]() { map.moveRobot(0, 1, 0, 2); },
        "Target cell is not walkable",
        "Cannot move into wall"
    );
}

// GAME TESTS

void testGame() {
    std::cout << "\n========== GAME TESTS ==========\n";

    Game game(10, 10);

    check(game.getTurn() == 1, "Game starts at turn one");
    check(game.isDefeat(), "Game without player is defeat");
    check(!game.isVictory(), "Game without player is not victory");

    game.setPlayer(
        std::make_unique<Robot>(
            100, 20, 50, 100, Team::player
        ),
        0, 0
    );

    check(!game.isDefeat(), "Player successfully created");

    checkException<std::invalid_argument>(
        [&]() {
            game.setPlayer(
                std::make_unique<Robot>(
                    100, 20, 50, 100, Team::player
                ),
                1, 1
            );
        },
        "Player already exists",
        "Cannot create second player"
    );

    game.addEnemy(
        std::make_unique<Robot>(
            80, 10, 40, 100, Team::enemy
        ),
        5, 5
    );

    check(!game.isVictory(), "Game is not won while enemy is alive");

    // Проверяем перемещение игрока
    game.playerTurn(0, 1);

    check(
        game.getMap().getCell(0, 1).getRobot() != nullptr,
        "Player moves to destination"
    );

    check(
        game.getMap().getCell(0, 0).getRobot() == nullptr,
        "Player leaves previous cell"
    );

    // Проверяем ход врага
    game.enemyTurn();

    // Проверяем восстановление энергии и номер хода
    int previousTurn = game.getTurn();

    game.endTurn();

    check(game.getTurn() == previousTurn + 1,
          "Turn counter increases");

    // Проверяем поражение
    Game defeatedGame(10, 10);

    defeatedGame.setPlayer(
        std::make_unique<Robot>(
            100, 20, 50, 100, Team::player
        ),
        0, 0
    );

    Robot* player = defeatedGame.getMap().getCell(0, 0).getRobot();

    player->takeDamage(100);

    check(defeatedGame.isDefeat(), "Game detects player defeat");
    check(defeatedGame.isGameOver(), "Game detects game over");

    // Проверяем победу
    Game victoryGame(10, 10);

    victoryGame.setPlayer(
        std::make_unique<Robot>(
            100, 20, 50, 100, Team::player
        ),
        0, 0
    );

    check(victoryGame.isVictory(),
          "Game detects victory when no enemies exist");
}

// MAIN TEST RUNNER

int main() {
    testRobot();
    testCell();
    testMap();
    testGame();

    std::cout << "\n========== TEST RESULTS ==========\n";

    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';

    std::cout << "Total: " << passed + failed << '\n';

    if (failed == 0) {
        std::cout << "\nALL TESTS PASSED!\n";
    }
    else {
        std::cout << "\nSOME TESTS FAILED!\n";
    }

    return failed == 0 ? 0 : 1;
}
