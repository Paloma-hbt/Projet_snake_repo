#include "plateau.hpp"
#include "Snake.hpp"
#include "ennemi.hpp"
#include <chrono>
#include <iostream>
#include <thread>
#include <terminal_ctrl.hpp>
#include <string>

int main() {
    
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    std::cout << "Bienvenue dans le jeu du Snake !\n";
    std::cout << "Choisissez la taille du plateau :\n";
    std::cout << "1. Petit (15x15)\n";
    std::cout << "2. Moyen (20x20)\n";
    std::cout << "3. Grand (30x20)\n";

    std::string choix;
    do
    {
        std::cout << "Votre choix (1, 2 ou 3) : ";
        std::getline(std::cin, choix); //pour pas que ça plante en focntion de ce qu'est entré (chiffre, lettre, etc)

        if (choix != "1" && choix != "2" && choix != "3")
        {
            std::cout << "Choix invalide, veuillez recommencer\n";
        }

    } while (choix != "1" && choix != "2" && choix != "3");


    std::string choix_touches;
    std::cout << "\nChoisissez vos commandes :\n";
    std::cout << "1. Fleches\n";
    std::cout << "2. ZQSD\n";

    do
    {
        std::cout << "Votre choix : ";
        std::getline(std::cin, choix_touches);

        if (choix_touches != "1" && choix_touches != "2")
        {
            std::cout << "Choix invalide, veuillez recommencer\n";
        }

    } while (choix_touches != "1" && choix_touches != "2");

    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode {};

    bool running {true};
    Plateau p {} ;  
    if (choix == "1")
    {
        p = Plateau{15, 15};
    }
    else if (choix == "2")
    {
        p = Plateau{20, 20};
    }
    else if (choix == "3")
    {
        p = Plateau{30, 20};
    }         
    Snake serpent ; //serpent vide
    Ennemi ennemi ;
    initialisation_snake(serpent, Position{5,2}, 3) ;
    initialisation_ennemi(ennemi, Position{8,10}) ;
    Position food {spawn_food(p, serpent)} ;
    

    while (running) {
        // Efface l'écran et replace le curseur en haut à gauche
        terminal_ctrl::clear_screen();
        draw(p,serpent,food, ennemi.posi) ; //voir le plateau
        // terminal_ctrl::set_cursor_position(1, p.height + 3);
        // std::cout << "Food : " << food.x << ", " << food.y << "   ";
        terminal_ctrl::set_cursor_position(1, p.height + 2);

        std::cout << "Snake template\n";
        std::cout << "Appuyez sur Echap pour quitter\n";

    
        // Vide toutes les touches en attente sans bloquer la boucle de jeu
        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                running = false;
            }
            else if ((choix_touches=="1" && *key == terminal_ctrl::KeyCode::KEY_UP || choix_touches=="2" && *key == terminal_ctrl::KeyCode::KEY_z) && serpent.direction != Direction::Down) 
            {
                serpent.direction = Direction::Up ;
                
            }
            else if ((choix_touches=="1" && *key == terminal_ctrl::KeyCode::KEY_DOWN || choix_touches=="2" && *key == terminal_ctrl::KeyCode::KEY_s) && serpent.direction != Direction::Up)
            {
                serpent.direction = Direction::Down ;
                
            }
            else if ((choix_touches=="1" && *key == terminal_ctrl::KeyCode::KEY_RIGHT || choix_touches=="2" && *key == terminal_ctrl::KeyCode::KEY_d) && serpent.direction != Direction::Left)
            {
                serpent.direction = Direction::Right ;
                
            }
            else if ((choix_touches=="1" && *key == terminal_ctrl::KeyCode::KEY_LEFT || choix_touches=="2" && *key == terminal_ctrl::KeyCode::KEY_q) && serpent.direction != Direction::Right)
            {
                serpent.direction = Direction::Left ;
                
            }
        }

        deplacerTete(serpent);
        deplacerEnnemi(ennemi,p);
        
        if (sur_food(serpent, food))
        {
            mange(serpent, food, p);
        }
        if (mur(serpent.body[0], p) || collision(serpent,serpent.body[0]))
        {
            running = false;
        }
        if (est_corps(serpent, ennemi.posi))
        {
            running = false;
        }
        // mange(serpent, food, p) ; //attention elle appelle deplacerTete donc pas besoin de la remettre

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();
    std::cout << "Score : " << serpent.score << " \n";
    std::cout << "Appuie sur Entree pour quitter.";
    std::cin.get();
}


