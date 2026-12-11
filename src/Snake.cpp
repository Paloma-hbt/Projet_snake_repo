#include <iostream>
#include "Snake.hpp"
#include "plateau.hpp"

// void deplacerSnake(Snake& serpent, Direction& dir)
// {
//     serpent.body = {Position{1,1}, Position{1,2}, Position{1,3}, Position{1,4}} ; //initialisation serpent, avec (1,1) la tête
//     for (std::vector<Position> tete {Position{1,4}} ;  ) 
// }

void initialisation_snake(Snake& serpent, Position depart, int taille)
{
    serpent.score = 0 ;
    serpent.direction = Direction::Down ; //pour savoir vers où il va au début
    for (int i {0} ; i<taille ; i++) //i sert juste de compteur
    {
        int x {depart.x} ;
        int y {depart.y} ;
        serpent.body.push_back(Position{x+i,y}) ; //comme ça y a que x qui change
    }
}

bool est_corps(Snake const& serpent, Position const& point) //pour savoir si une position est un elt du corps du snake
{
    for (std::size_t i {0} ; i < serpent.body.size() ; i++)
    {
        if (serpent.body[i] == point)
        {
            return true ;
        }
    }
    return false ;
}

void deplacerTete(Snake& serpent)
{
    Position new_tete {serpent.body[0]} ;
    if (serpent.direction == Direction::Up)
    {
        new_tete.y -=1 ;
    }
    else if (serpent.direction == Direction::Down)
    {
        new_tete.y +=1 ;
    }
    else if (serpent.direction == Direction::Left)
    {
        new_tete.x -=1 ;
    }
    else if (serpent.direction == Direction::Right)
    {
        new_tete.x +=1 ;
    }
    serpent.body.pop_back() ;
}

void mange(Snake& serpent)
{
    Position ancienne_queue {serpent.body.back()} ;
    deplacerTete(serpent) ;
}