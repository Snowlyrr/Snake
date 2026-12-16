#include "board.hpp"

Board creer_plateau(int largeur, int hauteur) {
    Board board;
    board.width = largeur;
    board.height = hauteur;

    for (int y = 0; y < hauteur; y++) {
        std::string line;
        for (int x = 0; x < largeur; x++) {
            if (x == 0 || y == 0 || x == largeur - 1 || y == hauteur - 1) {
                line += MUR;
            } else {
                line += VIDE;
            }
        }
        board.cases.push_back(line);
    }

    return board;
}

bool est_un_mur(Board const& board, Position const& position) {
    if (position.x < 0 || position.y < 0 || position.x >= board.width || position.y >= board.height) {
        return true;
    }
    return board.cases[position.y][position.x] == MUR;
}
