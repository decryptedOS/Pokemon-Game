// File: pokemon.hpp
#ifndef POKEMON_HPP
#define POKEMON_HPP

#include "move.hpp"

/*
* Class: Pokemon
* Description: Represents a pokemon with attributes and moves.
*/

class Pokemon {
private:
    std::string name;
    std::string type;
    int attack;
    int defense;
    int max_hp;
    int current_hp;
    bool has_healed;

    Move* moves;
    int num_moves;

public:
    Pokemon();
    Pokemon(const std::string& name, const std::string& type, int atk, int def, int hp, Move* move_list, int num_moves);
    Pokemon(const Pokemon& other); // copy constructor
    Pokemon& operator=(const Pokemon& other); // assignment operator
    ~Pokemon();

    std::string get_name() const;
    int get_current_hp() const;
    int get_max_hp() const;
    void print_moves() const;
    bool use_move(int index, Pokemon& target);
    void heal();
    bool can_heal() const;

private:
    float get_type_multiplier(const std::string& move_type, const std::string& target_type) const;
};

#endif

