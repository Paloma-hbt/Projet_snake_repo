#pragma once
#include <vector>
#include "position.hpp"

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
void deplacerTete(Snake& serpent) ;