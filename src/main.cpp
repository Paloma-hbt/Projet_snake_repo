#include <iostream>
#include "plateau.hpp"
#include "Snake.hpp"
#include "position.hpp"

int main()
{
    Plateau p {15,10} ;           
    Snake snake ; //serpent vide
    initialisation_snake(snake, {5,2}, 4) ; //on le remplit
    deplacerTete(snake) ;   
    draw(p,snake) ; //voir le plateau    
    spawn_food(p, snake) ;
    
    return 0 ;
}

