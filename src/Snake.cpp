#include "Snake.hpp"

Snake creer_serpent(Position const& depart, int taille) {
    Snake snake;
    snake.direction = Direction::Right;
    snake.score = 0;

    for (int i = 0; i < taille; i++) {
        Position morceau {depart.x - i, depart.y};
        snake.body.push_back(morceau);
    }

    return snake;
}

Position prochaine_position_tete(Snake const& snake) {
    Position tete = snake.body[0];

    if (snake.direction == Direction::Up) {
        tete.y = tete.y - 1;
    } else if (snake.direction == Direction::Down) {
        tete.y = tete.y + 1;
    } else if (snake.direction == Direction::Left) {
        tete.x = tete.x - 1;
    } else if (snake.direction == Direction::Right) {
        tete.x = tete.x + 1;
    }

    return tete;
}

void deplacer_serpent(Snake& snake, bool grandir) {
    Position new_tete = prochaine_position_tete(snake);

    snake.body.insert(snake.body.begin(), new_tete);

    if (!grandir) {
        snake.body.pop_back();
    }
}

bool se_mord(Snake const& snake) {
    Position tete = snake.body[0];

    for (int i = 1; i < (int)snake.body.size(); i++) {
        if (snake.body[i] == tete) {
            return true;
        }
    }
    return false;
}

void changer_direction(Snake& snake, Direction nouvelle_direction) {
    Position next = snake.body[0];
    if (nouvelle_direction == Direction::Up) {
        next.y = next.y - 1;
    } else if (nouvelle_direction == Direction::Down) {
        next.y = next.y + 1;
    } else if (nouvelle_direction == Direction::Left) {
        next.x = next.x - 1;
    } else if (nouvelle_direction == Direction::Right) {
        next.x = next.x + 1;
    }

    if (next == snake.body[1]) {
        return;
    }

    snake.direction = nouvelle_direction;
}

bool est_sur_serpent(Snake const& snake, Position const& position) {
    for (int i = 0; i < (int)snake.body.size(); i++) {
        if (snake.body[i] == position) {
            return true;
        }
    }
    return false;
}
