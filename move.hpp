// File: move.hpp
#ifndef MOVE_HPP
#define MOVE_HPP
#include <string>

/*
* Struct: Move
* Description: Defines the structure for a move that a Pokemon can use.
*/
struct Move {
    std::string name;
    std::string type;
    int base_damage;
    int uses;
};

#endif

