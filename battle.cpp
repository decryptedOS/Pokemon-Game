/*
* File: battle.cpp
* Author: <Caleb Brace>
* Description: <Implements the functions for the Battle class.>
*/
#include "battle.hpp"
#include <iostream>

/*
* Function: Battle
* Description: Initializes the Battle with two Pokémon.
*/
Battle::Battle(const Pokemon& p1, const Pokemon& p2)
    : trainer1(p1), trainer2(p2), current_turn(1) {}

/*
* Function: start
* Description: Runs the battle logic and manages player turns and outcomes.
*/
void Battle::start() {
    while (trainer1.get_current_hp() > 0 && trainer2.get_current_hp() > 0) {
        Pokemon& attacker = current_turn == 1 ? trainer1 : trainer2;
        Pokemon& defender = current_turn == 1 ? trainer2 : trainer1;

        std::cout << "\nIt’s trainer " << current_turn << "’s turn.\n";
        std::cout << trainer1.get_name() << ": " << trainer1.get_current_hp() << "/" << trainer1.get_max_hp() << "\n";
        std::cout << trainer2.get_name() << ": " << trainer2.get_current_hp() << "/" << trainer2.get_max_hp() << "\n";

        int action;
        do {
            std::cout << "Would you like to 1) use a move, or 2) heal?: ";
            std::cin >> action;

            if (action == 1) {
                attacker.print_moves();
                int move_choice;
                std::cout << "Your choice: ";
                std::cin >> move_choice;
                if (attacker.use_move(move_choice - 1, defender))
                    break;
            } else if (action == 2) {
                if (attacker.can_heal()) {
                    attacker.heal();
                    break;
                } else {
                    std::cout << "Error: You don’t have any healing potions left!\n";
                }
            } else {
                std::cout << "Error: Invalid choice!\n";
            }
        } while (true);

        current_turn = 3 - current_turn; // Toggle between 1 and 2
    }

    if (trainer1.get_current_hp() <= 0)
        std::cout << trainer1.get_name() << " has fainted. Trainer 2 wins!\n";
    else
        std::cout << trainer2.get_name() << " has fainted. Trainer 1 wins!\n";

    std::cout << "That was a fantastic battle! Thanks for playing!\n";
}

