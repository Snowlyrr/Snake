#pragma once

#include <vector>

#include "position.hpp"

enum class Direction {
    Up,
    Down,
    Left,
    Right
};

struct Snake {
    std::vector<Position> body;
    Direction direction;
    int score;
};

Snake creer_serpent(Position const& depart, int taille);

Position prochaine_position_tete(Snake const& snake);

void deplacer_serpent(Snake& snake, bool grandir);

bool se_mord(Snake const& snake);

void changer_direction(Snake& snake, Direction nouvelle_direction);

bool est_sur_serpent(Snake const& snake, Position const& position);
