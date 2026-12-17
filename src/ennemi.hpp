#pragma once
#include "position.hpp"
#include "plateau.hpp"
#include "Snake.hpp"


struct Ennemi
{
    Position posi ;
    Direction dir ;
};

void initialisation_ennemi(Ennemi& ennemi, Position depart);
void deplacerEnnemi(Ennemi& ennemi, Plateau const& plateau);