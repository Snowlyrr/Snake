#include "menu.hpp"

#include <iostream>

#include <terminal_ctrl.hpp>

#include "levels.hpp"

void effacer_ecran() {
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);
}

bool afficher_menu(Board& board, int& delai_ms) {
    std::string message = "";

    while (true) {
        effacer_ecran();
        std::cout << "Bienvenue dans le jeu du Snake\n";
        std::cout << "\n";
        std::cout << "Choisissez la taille du plateau :\n";
        std::cout << "1. Petit (15x15)\n";
        std::cout << "2. Moyen (20x20)\n";
        std::cout << "3. Grand (30x20)\n";
        std::cout << "\n";
        std::cout << "Ou choisissez un niveau avec des murs internes :\n";
        std::cout << "4. Niveau 1 (facile)\n";
        std::cout << "5. Niveau 2 (moyen)\n";
        std::cout << "6. Niveau 3 (difficile)\n";
        std::cout << "\n";
        std::cout << "Echap. Quitter\n";
        std::cout << "\n";
        std::cout << message << std::flush;

        terminal_ctrl::KeyCode key = terminal_ctrl::get_key_blocking();

        if (key == terminal_ctrl::KeyCode::KEY_1) {
            board = creer_plateau(15, 15);
            delai_ms = 150;
            return true;
        } else if (key == terminal_ctrl::KeyCode::KEY_2) {
            board = creer_plateau(20, 20);
            delai_ms = 150;
            return true;
        } else if (key == terminal_ctrl::KeyCode::KEY_3) {
            board = creer_plateau(30, 20);
            delai_ms = 150;
            return true;
        } else if (key == terminal_ctrl::KeyCode::KEY_4) {
            board = creer_plateau_niveau(recuperer_niveau(1));
            delai_ms = vitesse_niveau(1);
            return true;
        } else if (key == terminal_ctrl::KeyCode::KEY_5) {
            board = creer_plateau_niveau(recuperer_niveau(2));
            delai_ms = vitesse_niveau(2);
            return true;
        } else if (key == terminal_ctrl::KeyCode::KEY_6) {
            board = creer_plateau_niveau(recuperer_niveau(3));
            delai_ms = vitesse_niveau(3);
            return true;
        } else if (key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
            return false;
        } else {
            message = "Choix invalide, tapez un chiffre entre 1 et 6.";
        }
    }
}

bool afficher_fin_partie(int score) {
    effacer_ecran();
    std::cout << "Partie terminee !\n";
    std::cout << "Score final : " << score << "\n";
    std::cout << "\n";
    std::cout << "Entree : revenir au menu\n";
    std::cout << "Echap  : quitter\n" << std::flush;

    while (true) {
        terminal_ctrl::KeyCode key = terminal_ctrl::get_key_blocking();
        if (key == terminal_ctrl::KeyCode::KEY_ENTER) {
            return true;
        }
        if (key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
            return false;
        }
    }
}
