#ifndef BATTLE_HPP
#define BATTLE_HPP
#include "pokemon.hpp"

/*
* Class: Battle
* Description: Manages the turn-based battle between two trainers' Pokémon.
*/
class Battle {
private:
    Pokemon trainer1;
    Pokemon trainer2;
    int current_turn;

public:
    /*
    * Function: Battle
    * Description: Constructs a battle instance with two Pokémon.
    */
    Battle(const Pokemon& p1, const Pokemon& p2);
    /*
    * Function: start
    * Description: Runs the battle loop until one Pokémon faints.
    */
    void start();
};

#endif

