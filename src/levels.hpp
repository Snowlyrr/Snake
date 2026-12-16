#pragma once

#include <string>
#include <vector>

#include "board.hpp"

const int NOMBRE_NIVEAUX = 3;

std::vector<std::string> recuperer_niveau(int level);

Board creer_plateau_niveau(std::vector<std::string> const& level);

int vitesse_niveau(int level);
