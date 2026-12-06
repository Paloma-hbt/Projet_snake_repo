#pragma once
#include "position.hpp"



bool mur(Position const& posi, Plateau const& plateau) ; //Position et Plateau sont les types (comme int ou float) et posi et plateau sont les noms que je leur ai donnés. "&" pour pas utiliser une copie


struct Plateau
{
    int width;
    int height;
};


void draw(Plateau const& plateau) ;
