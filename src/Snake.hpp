#pragma once
#include <vector>
#include "position.hpp"

struct Plateau ;

enum class Direction {
    Up,
    Down,
    Left,
    Right
};


struct Snake
{
    std::vector<Position> body ;
    Direction direction ;
    int score {0};
};


void initialisation_snake(Snake& serpent, Position depart, int taille) ;
bool est_corps(Snake const& serpent, Position const& point) ;
bool collision(Snake const& serpent, Position const& point) ;
void deplacerTete(Snake& serpent) ;
void mange(Snake& serpent, Position& food, Plateau const& plateau) ;
bool sur_food(Snake const& serpent, Position const& food) ;