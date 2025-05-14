/*
* File: pokemon.cpp
* Author: <Caleb Brace>
* Description: <Implements the functions for the Pokemon class.>
*/
#include "pokemon.hpp"
#include <iostream>
#include <cmath>
#include <cstdlib>

/*
* Function: Pokemon constructor
* Description: Initializes a pokemon object.
*/
Pokemon::Pokemon() : name(""), type("normal"), attack(0), defense(0), max_hp(0), current_hp(0), has_healed(false), moves(nullptr), num_moves(0) {}

/*
* Function: Pokemon construcotr with parameters
* Description: Initializes a Pokemon with given attributes.
*/
Pokemon::Pokemon(const std::string& name, const std::string& type, int atk, int def, int hp, Move* move_list, int num_moves)
    : name(name), type(type), attack(atk), defense(def), max_hp(hp), current_hp(hp), has_healed(false), num_moves(num_moves) {
    moves = new Move[num_moves];
    for (int i = 0; i < num_moves; ++i)
        moves[i] = move_list[i];
}

/*
* Function: Pokemon Copy
* Description: Creates a copy of another Pokemon object.
*/
Pokemon::Pokemon(const Pokemon& other)
    : name(other.name), type(other.type), attack(other.attack), defense(other.defense), max_hp(other.max_hp), current_hp(other.current_hp), has_healed(other.has_healed), num_moves(other.num_moves) {
    moves = new Move[num_moves];
    for (int i = 0; i < num_moves; ++i)
        moves[i] = other.moves[i];
}

/*
* Function: operator=
* Description: Assigns a pokemon object to be assigned to another.
*/
Pokemon& Pokemon::operator=(const Pokemon& other) {
    if (this == &other) return *this;
    delete[] moves;

    name = other.name;
    type = other.type;
    attack = other.attack;
    defense = other.defense;
    max_hp = other.max_hp;
    current_hp = other.current_hp;
    has_healed = other.has_healed;
    num_moves = other.num_moves;

    moves = new Move[num_moves];
    for (int i = 0; i < num_moves; ++i)
        moves[i] = other.moves[i];

    return *this;
}

/*
* Function: ~Pokemon
* Description: Destructor for Pokemon
*/
Pokemon::~Pokemon() {
    delete[] moves;
}

/*
* Function: get_name
* Returns: The name of the Pokemon.
*/
std::string Pokemon::get_name() const { return name; }

/*
* Function: get_current_hp
* Returns: The current HP of the Pokemon.
*/
int Pokemon::get_current_hp() const { return current_hp; }
/*
* Function: get_max_hp
* Returns: The maximum HP of the Pokemon.
*/
int Pokemon::get_max_hp() const { return max_hp; }
/*
* Function: can_heal
* Returns: True if the Pokemon still has its healing potion available.
*/
bool Pokemon::can_heal() const { return !has_healed; }

/*
* Function: print_moves
* Description: Prints all available moves and their remaining uses.
*/
void Pokemon::print_moves() const {
    for (int i = 0; i < num_moves; ++i) {
        std::cout << i + 1 << ". " << moves[i].name << " (" << moves[i].uses << " uses remaining)\n";
    }
}

/*
* Function: use_move
* Description: Uses a selected move against a target Pokemon.
* Side effects: Modifies move usage count and target HP.
*/
bool Pokemon::use_move(int index, Pokemon& target) {
    if (index < 0 || index >= num_moves || moves[index].uses <= 0) {
        std::cout << "Error: Invalid move!\n";
        return false;
    }

    Move& move = moves[index];
    move.uses--;

    float type_multiplier = get_type_multiplier(move.type, target.type);
    int crit = (rand() % 10 == 0) ? 3 : 1;
    float raw = ((float)attack / target.defense) * type_multiplier * move.base_damage * crit;
    int damage = std::ceil(raw);

    std::cout << "Performing damage calculation...\n";
    std::cout << "Value of type_interaction: " << type_multiplier << "\n";
    std::cout << "Value of random_critical: " << crit << "\n";
    std::cout << "Value of damage: " << damage << "\n";

    target.current_hp -= damage;
    if (target.current_hp < 0) target.current_hp = 0;

    return true;
}

/*
* Function: heal
* Description: Heals the Pokemon by up to 17.5 HP.
* Side effects: Modifies HP and healing status.
*/
void Pokemon::heal() {
    if (!has_healed) {
        current_hp += 17.5;
        if (current_hp > max_hp)
            current_hp = max_hp;
        has_healed = true;
        std::cout << name << " has healed by 17.5 HP!\n";
    }
}

/*
* Function: get_type_multiplier
* Description: Calculates type interaction multiplier for damage.
*/
float Pokemon::get_type_multiplier(const std::string& move_type, const std::string& target_type) const {
    if (move_type == "fire") {
        if (target_type == "grass") return 2.0;
        if (target_type == "water") return 0.5;
    }
    else if (move_type == "water") {
        if (target_type == "fire") return 2.0;
        if (target_type == "grass") return 0.5;
    }
    else if (move_type == "grass") {
        if (target_type == "water") return 2.0;
        if (target_type == "fire") return 0.5;
    }
    return 1.0;
}

