#include <iostream>
#include "Snake.hpp"
#include "plateau.hpp"

// void deplacerSnake(Snake& serpent, Direction& dir)
// {
//     serpent.body = {Position{1,1}, Position{1,2}, Position{1,3}, Position{1,4}} ; //initialisation serpent, avec (1,1) la tête
//     for (std::vector<Position> tete {Position{1,4}} ;  ) 
// }

void deplacerTete(Snake& serpent)
{
    serpent.body = {Position{1,1}, Position{1,2}, Position{1,3}, Position{1,4}} ; //initialisation serpent, avec (1,1) la têteserpent.body = {Position{1,1}} ; // initialisation tete
    if (serpent.direction == Direction::Up)
    {
        serpent.body[0].y -=1 ;
        serpent.body.pop_back() ;
    }
    else if (serpent.direction == Direction::Down)
    {
        serpent.body[0].y +=1 ;
        serpent.body.pop_back() ;
    }
    else if (serpent.direction == Direction::Left)
    {
        serpent.body[0].x -=1 ;
        serpent.body.pop_back() ;
    }
    else if (serpent.direction == Direction::Right)
    {
        serpent.body[0].x +=1 ;
        serpent.body.pop_back() ;
    }
}

int x ;