#pragma once

//Параметры робота
const int START_ENERGY_REGEN = 5;
const int START_EXP_TO_LVL_UP = 20;
const int ENEMY_EXP_TO_LVL_UP = 0;
const int ATTACK_ENERGY_COST = 10;
const int KILL_EXP = 10;

//Параметры повышения уровня
const int LVL_UP_ATTACK_BONUS = 5;
const int LVL_UP_MAX_HEALTH_BONUS = 10;
const int LVL_UP_CURRENT_HEALTH_BONUS = 5;
const int LVL_UP_MAX_ENERGY_BONUS = 10;
const int LVL_UP_CURRENT_ENERGY_BONUS = 5;
const int LVL_UP_EXP_MULTIPLIER = 2;

//Параметры способностей
const int HEAL_AMOUNT = 20;
const int HEAL_COST = 10;
const int HEAL_UPGRADE_AMOUNT = 10;

const int MELEE_DAMAGE = 10;
const int MELEE_RADIUS = 1;
const int MELEE_COST = 15;

const int RANGED_DAMAGE = 15;
const int RANGED_RADIUS = 3;
const int RANGED_COST = 20;
const int RANGED_UPGRADE_DAMAGE = 10;

const int TELEPORT_RADIUS = 5;
const int TELEPORT_COST = 15;
const int TELEPORT_UPGRADE = 5;

//Параметры статусов
const int SLOW_DURATION = 2;
const int BURN_DURATION = 4;
const int BURN_DAMAGE = 5;
const int SHIELD_AMOUNT = 20;

//Параметры LevelBuilder
const int PLAYER_START_ATTACK = 15;
const int PLAYER_START_HP = 100;
const int PLAYER_START_ENERGY = 30;
const int PLAYER_START_LVL = 1;
const int PLAYER_START_EXP = 0;
const int ENEMY_START_ATTACK = 10;
const int ENEMY_START_HP = 40;
const int ENEMY_START_ENERGY = 15;
const int ENEMY_START_EXP = 0;
const int ENEMY_START_LVL = 0;

//Ограничение количества уровней
const int COUNT_MAX_RANDOM_LEVEL = 3;