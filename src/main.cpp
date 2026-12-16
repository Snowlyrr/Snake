#include <cstdlib>
#include <ctime>
#include <iostream>

#include <terminal_ctrl.hpp>

#include "board.hpp"
#include "game.hpp"
#include "menu.hpp"

int main() {
    std::srand(std::time(nullptr));

    terminal_ctrl::RawModeGuard mode_raw {};
    terminal_ctrl::save_default_attributes();
    terminal_ctrl::set_cursor_visibility(false);

    bool rejouer = true;
    while (rejouer) {
        Board board;
        int delai_ms = 150;
        if (!afficher_menu(board, delai_ms)) {
            break;
        }

        int score = lancer_partie(board, delai_ms);
        rejouer = afficher_fin_partie(score);
    }

    terminal_ctrl::restore_default_attributes();
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);
    return 0;
}
