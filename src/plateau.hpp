#pragma once
#include "position.hpp"
#include "Snake.hpp"

struct Snake;


struct Plateau
{
    int width;
    int height;
};

bool mur(Position const& posi, Plateau const& plateau) ; //Position et Plateau sont les types (comme int ou float) et posi et plateau sont les noms que je leur ai donnés. "&" pour pas utiliser une copie


void draw(Plateau const& plateau, Snake& serpent, Position const& food, Position enn) ;
Position spawn_food(Plateau const& plateau, Snake const& serpent) ;