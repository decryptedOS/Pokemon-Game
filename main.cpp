/*
* File: main.cpp
* Author: <Caleb Brace>
* Description: <Main driver for a Pokemon simulator game.>>
*/
#include "battle.hpp"
#include <iostream>

/*
* Function: choose_pokemon
* Description: Prompts a trainer to select a Pokémon and returns the corresponding object.
* Parameters: trainer_number - the identifier for the current trainer, exclude - ID of an already chosen Pokémon
* Returns: A Pokemon object based on user selection.
*/
Pokemon choose_pokemon(int trainer_number, int exclude = -1) {
    while (true) {
        std::cout << "Trainer " << trainer_number << ": Choose your pokemon:\n";
        if (exclude != 1) std::cout << "1. Charmander\n";
        if (exclude != 2) std::cout << "2. Squirtle\n";
        if (exclude != 3) std::cout << "3. Bulbasaur\n";
        std::cout << "Your choice: ";

        int choice;
        std::cin >> choice;
        if (choice == 1 && exclude != 1) {
            Move m[1] = {{"Ember", "fire", 5, 15}};
            return Pokemon("Charmander", "fire", 6, 4, 18, m, 1);
        }
        if (choice == 2 && exclude != 2) {
            Move m[2] = {{"Tackle", "normal", 3, 10000}, {"Water gun", "water", 5, 3}};
            return Pokemon("Squirtle", "water", 4, 6, 22, m, 2);
        }
        if (choice == 3 && exclude != 3) {
            Move m[2] = {{"Tackle", "normal", 3, 10000}, {"Vine whip", "grass", 5, 3}};
            return Pokemon("Bulbasaur", "grass", 5, 5, 20, m, 2);
        }
        std::cout << "Invalid choice!\n";
    }
}

/*
* Function: main
* Description: Entry point. Initializes game, prompts for Pokémon selections, and starts the battle.
*/
int main() {
    std::srand(static_cast<unsigned int>(time(0)));

    Pokemon p1 = choose_pokemon(1);
    Pokemon p2 = choose_pokemon(2, p1.get_name() == "Charmander" ? 1 : (p1.get_name() == "Squirtle" ? 2 : 3));

    Battle b(p1, p2);
    b.start();

    return 0;
}

