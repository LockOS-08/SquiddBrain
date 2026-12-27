#ifndef LIBCHESS_SEARCH_H
#define LIBCHESS_SEARCH_H

#include "Evaluate.h"
#include <limits>

using namespace libchess;
using namespace std;

int minimax(Position& game, int depth);

Move searchM(Position& game) {
    bool white = game.side_to_move() == constants::WHITE;

    int best_score = white ? numeric_limits<int>::min()
                        : numeric_limits<int>::max();

    Move best_move;
    MoveList moves = game.legal_move_list();

for (Move move : moves) {


    game.make_move(move);


    int score = minimax(game, 3);
    cout << move.to_str() << " = " << score << '\n';

    game.unmake_move();

    

    if ((white && score > best_score) ||
        (!white && score < best_score)) {
        best_move = move;
        best_score = score;

}
}
return best_move;
}

int minimax(Position& game, int depth) {
    bool white = game.side_to_move() == constants::WHITE;

        int best_score = white ? numeric_limits<int>::min()
                        : numeric_limits<int>::max();

    if (depth == 0) {
        return evaluate(game);
    }
        MoveList moves = game.legal_move_list();
        for (Move move : moves) {

        game.make_move(move);

        int score = minimax(game, depth - 1);
        game.unmake_move();

            if ((white && score > best_score) ||
        (!white && score < best_score)) {
        best_score = score;

}
}
    return best_score;
}

#endif