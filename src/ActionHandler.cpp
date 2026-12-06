#include "ActionHandler.h"
#include "GameConfig.h"

ActionHandler::ActionHandler(World& world, MoveController& moveController, ConsoleInput& input, Render& render):
    world_(world), moveController_(moveController), input_(input), render_(render) {}

std::string ActionHandler::handleMove(Robot& player, direction dir) {
    if (!player.canMove()) {
        return "Вы замедлены и не можете двигаться";
    }

    Position origin = world_.getField().getPosRobot(player);
    Position destination = origin.moved(dir);

    int countBefore = world_.countAliveEnemies();
    Action result = moveController_.tryStep(player, destination);
    world_.removeDeadRobots();
    int countAfter = world_.countAliveEnemies();

    if (result == Action::Move) {
        return "Вы переместились";
    } else if (result == Action::Attack) {

        if (countAfter < countBefore) {
            return "Враг повержен";
        } else {
            return "Вы атаковали врага";
        }

    } else if (result == Action::Heal) {
        return "Вы вылечили союзника";
    } else if (result == Action::notEnergy) {
        return "Не хватает энергии";
    } else if (result == Action::noAction) {
        return "Дальше пройти нельзя";
    }

    return "";
}

std::string ActionHandler::handleAbility(Robot& player, const std::string& abilityName) {

    int index = player.findAbilityIndex(abilityName);
    if (index == -1) {
        return "У вас нет такой способности";
    }

    Position myPos = world_.getField().getPosRobot(player);

    if(player.useAbility(index, world_, myPos)) {
        world_.removeDeadRobots();
        return "Вы применили: " + abilityName;
    }

    return "Не хватает энергии или способность заблокирована";
}

std::string ActionHandler::handleRangedAttack(Robot& player) {
    int index = player.findAbilityIndex("Дальний удар");
    if (index == -1)
        return "У вас нет способности дальний удар";
    
    Position myPos = world_.getField().getPosRobot(player);

    std::vector<Robot*> targets;
    for (Robot* robot: world_.getRobots()) {
        if (robot->isAlive() && player.isEnemy(*robot)) {
            Position tarPos = world_.getField().getPosRobot(*robot);
            if (myPos.getDistanceTo(tarPos) <= RANGED_RADIUS)
                targets.push_back(robot);
        }
    }

    if (targets.empty())
        return "В радиусе 3-х клеток нет врагов";
    
    render_.printTargetMenu(targets);
    
    int choice = input_.readNumber();
    if (choice > 0 && choice <= targets.size()) {
        if(player.useAbility(index, world_, world_.getField().getPosRobot(*targets[choice - 1]))) {
            world_.removeDeadRobots();
            return "Вы применили Дальний удар!";
        }

        return "Способность заблокирована";
    }

    return "Выбор отменен";
}

std::string ActionHandler::handleTeleport(Robot& player) {
    int index = player.findAbilityIndex("Телепортация");
    if (index == -1)
        return "У вас нет телепорта";

    int tarX, tarY;
    if (!input_.readCoordinates(tarX, tarY))
        return "Выбор отменен";

    if (player.useAbility(index, world_, Position(tarX, tarY)))
        return "Вы телепортировались";

    return "Не удалось телепортироваться";
}