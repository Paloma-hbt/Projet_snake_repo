#include "jeu.hpp"
#include <iostream>
#include "plateau.hpp"
#include "Snake.hpp"

void draw(Plateau const& plateau, Snake& serpent)
{
    for (int y {0} ; y < plateau.height ; y++) //attention à l'ordre x/y car à la fin de la boucle intérieur on revient à la ligne
    {
        for (int x {0} ; x < plateau.width ; x++)
        {
            Position posit { x , y } ;
            Position tete {serpent.body[0]} ;
            if (mur(posit , plateau))
            {
                std::cout << "#" ;
            }
            else if (posit.x==tete.x && posit.y==tete.y)
            {
                std::cout << "O" ;
            }
            else if (est_corps(serpent , posit))
            {
                std::cout << "o" ;
            }
            else
            {
                std::cout << " " ;
            }
        }
        std::cout << std::endl ;
    }
}

Position spawn_food(Plateau const& plateau, Snake const& serpent)
{
    Position nourrit {std::rand() % (plateau.width+1) , std::rand() % (plateau.height+1)} ;
    while (est_corps(serpent , nourrit)) //ça remet une nourriture tant que la position aléatoire tombe sur le serpent
    {
        nourrit = {std::rand() % (plateau.width+1) , std::rand() % (plateau.height+1)} ;
    }
    std::cout << "*" ;
    return nourrit ;
}

void mange(Snake& serpent, Position& food, Plateau const& plateau) //qd le serpent mange
{
    Position ancienne_queue {serpent.body.back()} ;
    deplacerTete(serpent) ;
    if (sur_food(serpent, food))
    {
        serpent.score +=1 ;
        serpent.body.push_back(ancienne_queue) ;
        spawn_food(plateau, serpent) ;
    }
}