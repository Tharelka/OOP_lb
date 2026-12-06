#pragma once

#include <istream>
#include <string>
#include "MoveController.h"
#include "EnemyController.h"
#include "ActionHandler.h"
#include "ConsoleInput.h"
#include "Position.h"
#include "Render.h"
#include "World.h"
#include "LvlUpHandler.h"
#include "LevelBuilder.h"
#include "SaveManager.h"
#include "InputConfig.h"
#include "RenderConfig.h"

enum class gameOut {
    inProgress,
    victory,
    defeat,
    quit
};

template <typename Strategy>
class Game {
public:

    Game::Game(std::istream& input, std::ostream& output)
    :   world_(20, 12),
        renderConfig_(),
        render_(output, renderConfig_),
        input_(input, output),
        movement_(world_.getField()),
        actionHandler_(world_, movement_, input_, render_),
        enemyController_(world_, movement_),
        lvlUpHandler_(input_, render_),
        gameout_(gameOut::inProgress) {

            renderConfig_.loadFromFile("render_cfg.txt");
            strategy_.generate(world_, nullptr);
            message_ = inputConfig_.loadFromFile("controls.txt");
        }

    gameOut Game::run() {

        if (showMainMenu()) {
            if (!loadGame()) {
                render_.clear();
                message_ = "Не удалось загрузить игру, начинаем новую";
                strategy_.generate(world_, nullptr);
            }
        }

        render_.clear();
        render_.draw(world_, message_, currentMode_);
        message_ = "";
        setupInitialAbility(world_.getPlayer());

        while (!isGameOver()) {

            render_.clear();
            render_.draw(world_, message_, currentMode_);

            isTurnSkipped_ = false;

            if (!runPlayerStep())
            break;
        
            if (isTurnSkipped_)
            continue;
        
            world_.getPlayer().processStatus(StepPhase::start);
            world_.removeDeadRobots();
        
            if (isGameOver()) 
                break; 

            enemyController_.makeStep();
            if (isGameOver())
                break;

            finishStep();

            if (isLevelCompleted()) {

                if(strategy_.hasNextLevel()) {
                    strategy_.nextLevel();

                    PlayerStats stats = saveStats(world_.getPlayer());
                    world_ = World(20, 12);
                    strategy_.generate(world_, &stats);

                    message_ = "Переход на уровень " + std::to_string(strategy_.getCurrentLevel());
                } else {
                    gameout_ = gameOut::victory;
                    message_ = "Вы прошли игру";
                    break;
                }
            }

        }

        render_.clear();
        render_.draw(world_, message_, currentMode_);
        return gameout_;
    };

private:

    bool Game::runPlayerStep() {
        Robot& player = world_.getPlayer();
        int oldLevel = player.getLevel();
        char command = input_.readLetter();
        
        if (command == inputConfig_.getKey(GameAction::save)) {
            PlayerStats stats = saveStats(player);
            if (SaveManager::save("savegame.txt", world_, stats, strategy_.getCurrentLevel())) {
                message_ = "Игра сохранена";
            } else {
                message_ = "Ошибка сохранения";
            }

            isTurnSkipped_ = true;
            return true;
        }

        if (command == inputConfig_.getKey(GameAction::load)) {
            loadGame();
            isTurnSkipped_ = true;
            return true;
        }


        if (command == inputConfig_.getKey(GameAction::quit)) {
            gameout_ = gameOut::quit;
            message_ = "Выход из игры";
            return false;
        }

        if (command == inputConfig_.getKey(GameAction::view)) {
            currentMode_ = render_.switchMode(currentMode_);
            message_ = "Режим отображения изменен";
            isTurnSkipped_ = true;
            return true;
        }

        if (command == inputConfig_.getKey(GameAction::abilityHeal)) {
            message_ = actionHandler_.handleAbility(player, "Лечение");
            return true;
        }

        if (command == inputConfig_.getKey(GameAction::abilityMelee)) {
            message_ = actionHandler_.handleAbility(player, "Удар вокруг");
            return true;
        }

        if (command == inputConfig_.getKey(GameAction::abilityRanged)) {

            if (!player.hasAbility("Дальний удар") || !player.canUseAbility()) {
                message_ = "Способность заблокирована";
                return true;
            }

            message_ = actionHandler_.handleRangedAttack(player);

            if (player.getLevel() > oldLevel)
                lvlUpHandler_.handleLvlUp(player);

            return true;
        }

        if (command == inputConfig_.getKey(GameAction::abilityTeleport)) {
        
            if (!player.hasAbility("Телепортация") || !player.canUseAbility()) {
                message_ = "Способность заблокирована";
                return true;
            }

            message_ = actionHandler_.handleTeleport(player);
            return true;
        }

        direction direction;
        if (parseDirection(command, direction)) {
            message_ = actionHandler_.handleMove(player, direction);
        }

        if (player.getLevel() > oldLevel)
            lvlUpHandler_.handleLvlUp(player);

        return true;
    }

    void Game::finishStep() {
        for (Robot* robot: world_.getRobots()) {
            if (robot != nullptr && robot->isAlive()) {
                robot->resEnergy();
                robot->processStatus(StepPhase::end);
            }
        }
    }

    bool Game::isGameOver() {
        const Robot& player = world_.getPlayer();

        if (!player.isAlive()) {
            gameout_ = gameOut::defeat;
            message_ = "Вы проиграли";
            return true;
        }

        return false;
    }

    bool Game::isLevelCompleted() {
        return world_.countAliveEnemies() == 0;
    }

    PlayerStats saveStats(const Robot& player) {
        PlayerStats stats;
        stats.health = player.getHealth();
        stats.maxHealth = player.getMaxHealth();
        stats.maxEnergy = player.getMaxEnergy();
        stats.attack = player.getAttack();
        stats.lvl = player.getLevel();
        stats.exp = player.getExperience();
        stats.expToLvlUp = player.getExperienceToLvlUp();
        for (Ability* ab: player.getAbilities())
            stats.abilities.push_back(ab->getNameAbility());
        
        return stats;
    }

    void Game::setupInitialAbility(Robot& player) {
        render_.printAbilityMenu();
    
        int choice = input_.readNumber();
    
        if (choice < 1 || choice > 4) {
            choice = 1; 
        }

        if (choice == 1) 
            player.addAbility(new HealAbility());
        if (choice == 2) 
            player.addAbility(new MeleeAttackAbility());
        if (choice == 3) 
            player.addAbility(new RangedAttackAbility());
        if (choice == 4) 
            player.addAbility(new TeleportAbility());
    }

    bool Game::loadGame() {
        PlayerStats stats;
        Position playerPos;
        std::vector<EnemyStats> enemies;
        int level;
            
        world_.clear();

        if (SaveManager::load("savegame.txt", world_, stats, playerPos, enemies, level)) {
            LevelBuilder builder;

            Robot* player = builder.createRobot(Team::Player, stats.health, stats.maxHealth, stats.attack,
                                                stats.lvl, stats.exp, stats.expToLvlUp, stats.abilities);

            if(!world_.addRobot(player, playerPos)) {
                delete player;
                message_ = "Ошибка загрузки: не удалось разместить игрока";
                return true;
            }

            for (const EnemyStats& es: enemies) {
                Robot* enemy = builder.createRobot(Team::Enemy, es.health, es.maxHealth, es.attack, es.level, 0, 0, {});

                if (!world_.addRobot(enemy, Position(es.posX, es.posY)))
                    delete enemy;
            }

            strategy_.setCurrentLevel(level);
            message_ = "Игра загружена";
            return true;
        } else {
            world_.clear();
            strategy_.generate(world_, nullptr);
            message_ = "Ошибка загрузки";
            return false;
        }
    }

    bool Game::showMainMenu() {
        render_.clear();
        render_.printMainMenu();
        int choice = input_.readNumber();
        return choice == 2;
    }

    bool Game::parseDirection(char command, direction& direction) {
        if (command == inputConfig_.getKey(GameAction::moveUp)) {
            direction = direction::Up;
            return true;
        }

        if (command == inputConfig_.getKey(GameAction::moveDown)) {
            direction = direction::Down;
            return true;
        }

        if (command == inputConfig_.getKey(GameAction::moveLeft)) {
            direction = direction::Left;
            return true;
        }

        if (command == inputConfig_.getKey(GameAction::moveRight)) {
            direction = direction::Right;
            return true;
        }

        return false;
    }

    bool isTurnSkipped_ = false;

    World world_;
    Strategy strategy_;
    RenderConfig renderConfig_;
    Render render_;
    ConsoleInput input_;
    MoveController movement_;
    ActionHandler actionHandler_;
    EnemyController enemyController_;
    LvlUpHandler lvlUpHandler_;
    gameOut gameout_;
    std::string message_;
    RenderMode currentMode_ = RenderMode::Standart;
    InputConfig inputConfig_;
};