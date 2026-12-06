#include "EnemyController.h"

EnemyController::EnemyController(World& world, MoveController& moveController)
    : world_(world), moveController_(moveController) {}

void EnemyController::makeStep() {
    std::vector<Robot*> robots = world_.getRobots();
    for (Robot* robot: robots) {
        if (robot == nullptr || !robot->isAlive())
            continue;
        
        if (robot->getTeam() != Team::Enemy)
            continue;
        
        if (!world_.getPlayer().isAlive())
            break;

        robot->processStatus(StepPhase::start);
        moveEnemy(*robot);
        world_.removeDeadRobots();
    }
}

void EnemyController::moveEnemy(Robot& enemy) {
    if (!enemy.isAlive())
        return;
    
    if (!enemy.canMove())
        return;
    
    auto abilities = enemy.getAbilities();

    if (enemy.getHealth() < enemy.getMaxHealth() / 2) {
        for (int i = 0; i < abilities.size(); ++i) {
            if (abilities[i]->getNameAbility() == "Лечение") {
                if (enemy.useAbility(i, world_, world_.getField().getPosRobot(enemy)))
                    return;
            }
        }
    }
    
    Position enemyPos = world_.getField().getPosRobot(enemy);
    Position playerPos = world_.getField().getPosRobot(world_.getPlayer());
    direction dirs[4] = {direction::Up, direction::Down, direction::Left, direction::Right};

    if (enemyPos.getDistanceTo(playerPos) > 3 && enemyPos.getDistanceTo(playerPos) <= TELEPORT_RADIUS) {
        int teleportIndex = enemy.findAbilityIndex("Телепортация");

        if (teleportIndex != -1) {
            for (int i = 0; i < 4; ++i) {
                Position targetPos = playerPos.moved(dirs[i]);

                if (world_.getField().isInside(targetPos) && 
                    world_.getField().getCell(targetPos).isFree()) {
                        if (enemy.useAbility(teleportIndex, world_, targetPos))
                            return;
                }
            }
        }
    }

    if (enemyPos.getDistanceTo(playerPos) == 1) {
        moveController_.tryStep(enemy, playerPos);
        return;
    }

    direction bestDir = direction::Up;
    int minDist = 1000;

    for (int i = 0; i < 4; ++i) {
        Position next = enemyPos.moved(dirs[i]);
        const Cell& cell = world_.getField().getCell(next);

        if (cell.isPassable()) {
            int dist = next.getDistanceTo(playerPos);
            if (dist < minDist) {
                minDist = dist;
                bestDir = dirs[i];
            }
        }
    }

    if (minDist != 1000)
        moveController_.tryStep(enemy, enemyPos.moved(bestDir));
}