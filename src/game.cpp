#include "game.hpp"

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <thread>
#include <vector>

#include <terminal_ctrl.hpp>

Position spawn_food(Board const& board, Snake const& snake) {
    std::vector<Position> libre;
    for (int y = 0; y < board.height; y++) {
        for (int x = 0; x < board.width; x++) {
            Position position {x, y};
            if (!est_un_mur(board, position) && !est_sur_serpent(snake, position)) {
                libre.push_back(position);
            }
        }
    }

    if (libre.empty()) {
        return Position {-1, -1};
    }
    int indice = std::rand() % libre.size();
    return libre[indice];
}

void afficher_en_couleur(char caractere, terminal_ctrl::ColorCode couleur) {
    terminal_ctrl::set_text_color(couleur);
    std::cout << caractere;
}

void draw(Board const& board, Snake const& snake, Position const& food) {
    for (int y = 0; y < board.height; y++) {
        terminal_ctrl::set_cursor_position(1, y + 1);

        for (int x = 0; x < board.width; x++) {
            Position position {x, y};
            if (position == snake.body[0]) {
                afficher_en_couleur(tete, terminal_ctrl::ColorCode::YELLOW);
            } else if (est_sur_serpent(snake, position)) {
                afficher_en_couleur(corps, terminal_ctrl::ColorCode::MAGENTA);
            } else if (position == food) {
                afficher_en_couleur(FOOD, terminal_ctrl::ColorCode::BLUE);
            } else {
                afficher_en_couleur(board.cases[y][x], terminal_ctrl::ColorCode::GREEN);
            }
        }
    }

    terminal_ctrl::restore_default_attributes();
    terminal_ctrl::set_cursor_position(1, board.height + 2);
    std::cout << "Score : " << snake.score << "    ";
    terminal_ctrl::set_cursor_position(1, board.height + 3);
    std::cout << "Fleches ou ZQSD pour bouger, P pour pause, Echap pour quitter";
    std::cout << std::flush;
}

bool mettre_en_pause(Board const& board) {
    terminal_ctrl::set_cursor_position(1, board.height + 4);
    std::cout << "PAUSE - appuyez sur P pour reprendre" << std::flush;

    while (true) {
        terminal_ctrl::KeyCode key = terminal_ctrl::get_key_blocking();
        if (key == terminal_ctrl::KeyCode::KEY_p || key == terminal_ctrl::KeyCode::KEY_P) {
            break;
        }
        if (key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
            return false;
        }
    }

    terminal_ctrl::set_cursor_position(1, board.height + 4);
    std::cout << "                                    " << std::flush;
    return true;
}

bool lire_clavier(Snake& snake, Board const& board) {
    while (std::optional<terminal_ctrl::KeyCode> const key {terminal_ctrl::get_key_non_blocking()}) {
        terminal_ctrl::KeyCode k = *key;

        if (k == terminal_ctrl::KeyCode::KEY_ESCAPE) {
            return false;
        }

        if (k == terminal_ctrl::KeyCode::KEY_p || k == terminal_ctrl::KeyCode::KEY_P) {
            if (!mettre_en_pause(board)) {
                return false;
            }
        }

        if (k == terminal_ctrl::KeyCode::KEY_UP || k == terminal_ctrl::KeyCode::KEY_z || k == terminal_ctrl::KeyCode::KEY_w) {
            changer_direction(snake, Direction::Up);
        } else if (k == terminal_ctrl::KeyCode::KEY_DOWN || k == terminal_ctrl::KeyCode::KEY_s) {
            changer_direction(snake, Direction::Down);
        } else if (k == terminal_ctrl::KeyCode::KEY_LEFT || k == terminal_ctrl::KeyCode::KEY_q || k == terminal_ctrl::KeyCode::KEY_a) {
            changer_direction(snake, Direction::Left);
        } else if (k == terminal_ctrl::KeyCode::KEY_RIGHT || k == terminal_ctrl::KeyCode::KEY_d) {
            changer_direction(snake, Direction::Right);
        }
    }
    return true;
}

int lancer_partie(Board const& board, int delai_ms) {
    Position depart {board.width / 2, board.height / 2};
    Snake snake = creer_serpent(depart, 3);
    Position food = spawn_food(board, snake);

    terminal_ctrl::clear_screen();

    bool encours = true;
    while (encours) {
        if (!lire_clavier(snake, board)) {
            break;
        }

        Position next = prochaine_position_tete(snake);

        if (est_un_mur(board, next)) {
            break;
        }

        bool mange = (next == food);
        deplacer_serpent(snake, mange);

        if (se_mord(snake)) {
            break;
        }

        if (mange) {
            snake.score = snake.score + 1;
            food = spawn_food(board, snake);
        }

        draw(board, snake, food);
        std::this_thread::sleep_for(std::chrono::milliseconds(delai_ms));
    }

    return snake.score;
}
