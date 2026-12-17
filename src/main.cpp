#include "plateau.hpp"
#include "Snake.hpp"
//#include "position.hpp"
#include <chrono>
#include <iostream>
#include <thread>

#include <terminal_ctrl.hpp>

int main() {
    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    std::cout << "Bienvenue dans le jeu du Snake\n" << "Choisissez la taille du plateau :\n" << 
    "1. Petit (15x15)\n" <<
    "2. Moyen (20x20)\n" <<
    "3. Grand (30x20)\n";

    bool running {true};
    Plateau p {25,20} ;           
    Snake serpent ; //serpent vide
    initialisation_snake(serpent, Position{5,2}, 3) ;
    Position food {spawn_food(p, serpent)} ;
    

    while (running) {
        // Efface l'écran et replace le curseur en haut à gauche
        terminal_ctrl::clear_screen();
        draw(p,serpent) ; //voir le plateau
        terminal_ctrl::set_cursor_position(1, 1);

        std::cout << "Snake template\n";
        std::cout << "Appuyez sur Echap pour quitter\n";

    
        // Vide toutes les touches en attente sans bloquer la boucle de jeu
        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                running = false;
            }
            else if (*key == terminal_ctrl::KeyCode::KEY_UP)
            {
                serpent.direction = Direction::Up ;
                
            }
            else if (*key == terminal_ctrl::KeyCode::KEY_DOWN)
            {
                serpent.direction = Direction::Down ;
                
            }
            else if (*key == terminal_ctrl::KeyCode::KEY_RIGHT)
            {
                serpent.direction = Direction::Right ;
                
            }
            else if (*key == terminal_ctrl::KeyCode::KEY_LEFT)
            {
                serpent.direction = Direction::Left ;
                
            }
        }

        deplacerTete(serpent);
        if (sur_food(serpent, food))
        {
            mange(serpent, food, p);
        }
        if (mur(serpent.body[0], p))
        {
            running = false;
        }
        // if (est_corps(serpent, serpent.body[0]))
        // {
        //     running = false;
        // }
        // mange(serpent, food, p) ; //attention elle appelle deplacerTete donc pas besoin de la remettre

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();
    std::cout << "Score : " << serpent.score ;
}

// int main()
// {
//     Plateau p {15,10} ;           
//     Snake snake ; //serpent vide
//     initialisation_snake(snake, {5,2}, 4) ; //on le remplit
//     deplacerTete(snake) ;   
//     draw(p,snake) ; //voir le plateau    
//     spawn_food(p, snake) ;
    
//     return 0 ;
// }

