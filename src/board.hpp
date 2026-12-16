#pragma once

#include <string>
#include <vector>

#include "position.hpp"

const char MUR = '#';
const char VIDE = ' ';

struct Board {
    int width;
    int height;
    std::vector<std::string> cases;
};

Board creer_plateau(int largeur, int hauteur);

bool est_un_mur(Board const& board, Position const& position);
