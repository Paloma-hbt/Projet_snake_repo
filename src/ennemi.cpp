#include "ennemi.hpp"
#include <iostream>
#include <cstdlib>

void initialisation_ennemi(Ennemi& ennemi, Position depart)
{
    ennemi.posi = depart;
    ennemi.dir = Direction::Down;
}


void deplacerEnnemi(Ennemi& ennemi, Plateau const& plateau)
{
    Position new_enn {ennemi.posi};

    int choix_dir {std::rand() % 4};

    if (choix_dir == 0)
    {
        new_enn.y -= 1; 
        ennemi.dir = Direction::Up;
    }
    else if (choix_dir == 1)
    {
        new_enn.y += 1; 
        ennemi.dir = Direction::Down;
    }
    else if (choix_dir == 2)
    {
        new_enn.x -= 1;
        ennemi.dir = Direction::Left;
    }
    else
    {
        new_enn.x += 1; 
        ennemi.dir = Direction::Right;
    }

    if (!mur(new_enn, plateau))
    {
        ennemi.posi = new_enn;
    }

}