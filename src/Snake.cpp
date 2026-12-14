#include <iostream>
#include "Snake.hpp"
#include "plateau.hpp"
#include "position.hpp"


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
    serpent.body.insert(serpent.body.begin(),new_tete); //faut pas oublier d'insérer la nouvelle tête
    serpent.body.pop_back() ;
}


bool sur_food(Snake const& serpent, Position const& food) //pour savoir si une position est un elt du corps du snake
{   
    if (serpent.body[0] == food)
    {
        return true ;
    }
    return false ;
}

void mange(Snake& serpent, Position& food, Plateau const& plateau) //qd le serpent mange
{
    Position ancienne_queue {serpent.body.back()} ;
    serpent.score +=1 ;
    serpent.body.push_back(ancienne_queue) ;
    food = spawn_food(plateau, serpent);
}




// void mange(Snake& serpent, Position& food, Plateau const& plateau) //qd le serpent mange
// {
//     Position ancienne_queue {serpent.body.back()} ;
//     deplacerTete(serpent) ;
//     if (sur_food(serpent, food))
//     {
//         serpent.score +=1 ;
//         serpent.body.push_back(ancienne_queue) ;
//         food = spawn_food(plateau, serpent);
//     }
// }