#include "plateau.hpp"
#include "Snake.hpp"
#include <iostream>

bool mur(Position const& posi, Plateau const& plateau) //Position et Plateau sont les types (comme int ou float) et posi et plateau sont les noms que je leur ai donnés. "&" pour pas utiliser une copie
{
    if (posi.x<=0 || posi.x>=plateau.width-1 || posi.y<=0 || posi.y>=plateau.height-1) //posi.x/posi.y c'est pour la position et plateau.width/height c'est car width et height sont définies dans la stuct Plateau donc on les prend de là-bas
    {
        return true ;
    }
    return false ;
}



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

// void spawn_food(Plateau const& plateau, Snake& serpent)
// {
//     Position food {std::rand() % (plateau.width+1) , std::rand() % (plateau.height+1)} ;
//     if (!est_corps(serpent , food))
//     {
//         std::cout << "*" ;
//     }
// }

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