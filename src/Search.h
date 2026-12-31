#ifndef LIBCHESS_SEARCH_H
#define LIBCHESS_SEARCH_H

#include "Evaluate.h"
#include <limits>

using namespace libchess;
using namespace std;

int alphaBeta(Position& game, int depth, int a, int b);


Move searchM(Position& game) {
    bool white = game.side_to_move() == constants::WHITE;
    int a = numeric_limits<int>::min();
    int b = numeric_limits<int>::max();

    int best_score = white ? numeric_limits<int>::min()
                        : numeric_limits<int>::max();

    Move best_move;
    MoveList moves = game.legal_move_list();

for (Move move : moves) {


    game.make_move(move);


    int score = alphaBeta(game, 3, a, b);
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

int alphaBeta(Position& game, int depth, int a, int b) {
    
    bool white = game.side_to_move() == constants::WHITE;

        int best_score = white ? numeric_limits<int>::min()
                        : numeric_limits<int>::max();

    if (depth == 0) {
        return evaluate(game);
    }
        MoveList moves = game.legal_move_list();
        for (Move move : moves) {

        game.make_move(move);

        int score = alphaBeta(game, depth - 1, a, b);
        game.unmake_move();

        if ((white && score > best_score) ||
        (!white && score < best_score)) {
        best_score = score;

}
if (game.side_to_move() == constants::WHITE) {
    a = std::max(a, best_score);
}
else {
    b = std::min(b, best_score);
}
        if (a >= b) {
            break;
        }
}
    return best_score;
}



#endif
