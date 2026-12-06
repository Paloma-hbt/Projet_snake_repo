#include "plateau.hpp"
#include <iostream>

bool mur(Position const& posi, Plateau const& plateau) //Position et Plateau sont les types (comme int ou float) et posi et plateau sont les noms que je leur ai donnés. "&" pour pas utiliser une copie
{
    if (posi.x<=0 || posi.x>=plateau.width-1 || posi.y<=0 || posi.y>=plateau.height-1) //posi.x/posi.y c'est pour la position et plateau.width/height c'est car width et height sont définies dans la stuct Plateau donc on les prend de là-bas
    {
        return true ;
    }
    return false ;
}

void draw(Plateau const& plateau)
{
    for (int x {0} ; x < plateau.width ; x++)
    {
        for (int y {0} ; y < plateau.height ; y++)
        {
            Position posit { x , y } ;
            if (mur(posit , plateau))
            {
                std::cout << "#" ;
            }
            else
            {
                std::cout << " " ;
            }
        }
        std::cout << std::endl ;
    }
}