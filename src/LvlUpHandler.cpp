#include "LvlUpHandler.h"

LvlUpHandler::LvlUpHandler(ConsoleInput& input, Render& render): input_(input), render_(render) {}

void LvlUpHandler::handleLvlUp(Robot& player) {

    render_.printLvlUpHeader(player.getLevel());

    auto abilities = player.getAbilities();

    if (abilities.size() >= 4) {
        upgradeAbilityMenu(player);
    } else {
        render_.printLvlUpChoice();
        int choice = input_.readNumber();
        
        if (choice == 1) {
            addNewAbilityMenu(player);
        } else {
            upgradeAbilityMenu(player);
        }
    }
}

void LvlUpHandler::upgradeAbilityMenu(Robot& player) {
    auto abilities = player.getAbilities();
    render_.printUpgradeMenu(abilities);
    
    int choice = input_.readNumber();
    if (choice > 0 && choice <= abilities.size()) {
        abilities[choice - 1]->upgradeAbility();
        render_.printMessage("Способность " + abilities[choice - 1]->getNameAbility() + " улучшена");
    } else {
        render_.printMessage("Неверный выбор. Улучшение отменено.");
    }
}

void LvlUpHandler::addNewAbilityMenu(Robot& player) {
    std::vector<std::string> available;
    if (!player.hasAbility("Лечение"))
        available.push_back("Лечение");

    if (!player.hasAbility("Удар вокруг")) 
        available.push_back("Удар вокруг");

    if (!player.hasAbility("Дальний удар")) 
        available.push_back("Дальний удар");

    if (!player.hasAbility("Телепортация")) 
        available.push_back("Телепортация");

    render_.printNewAbilityMenu(available);

    int choice = input_.readNumber();
    if (choice > 0 && choice <= (int)available.size()) {
        std::string name = available[choice - 1];
        if (name == "Лечение") 
            player.addAbility(new HealAbility());

        if (name == "Удар вокруг") 
            player.addAbility(new MeleeAttackAbility());

        if (name == "Дальний удар") 
            player.addAbility(new RangedAttackAbility());

        if (name == "Телепортация") 
            player.addAbility(new TeleportAbility());
        
        render_.printMessage("Вы получили способность: " + name + "");
    }
}