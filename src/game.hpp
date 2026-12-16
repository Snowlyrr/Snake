#pragma once

#include "board.hpp"
#include "position.hpp"
#include "Snake.hpp"

const char tete = 'O';
const char corps = 'o';
const char FOOD = '.';

Position spawn_food(Board const& board, Snake const& snake);

void draw(Board const& board, Snake const& snake, Position const& food);

int lancer_partie(Board const& board, int delai_ms);
