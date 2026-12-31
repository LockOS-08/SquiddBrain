#include "../libchess/Bitboard.h"
#include "Position.h"
#include "Evaluate.h"
#include <iostream>
#include "Search.h"
#include "NNUE/Network.h"

using namespace libchess;
using namespace std;

int move();
Position game("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");

int main () {
    std::cout << "Network size: " << sizeof(Network) << " bytes\n";

    if (!loadNetwork("../simple-40/quantised.bin")) {
    std::cerr << "could not load quantised.bin\n";
    return 1;
    }


    MoveList moves = game.legal_move_list();

    for (Move move : moves) {
        std::cout << move.to_str() << '\n';
    }

    std::cout << "Total moves: " << moves.size() << '\n';

    if (!moves.empty()) {
    Move best = searchM(game);
    game.make_move(best);

    std::cout << "Playing: " << best.to_str() << '\n';

    game.display();
}

    move();

    return 0;


}

int move() {

    std::string input;
    std::cout << "your move: ";
    std::cin >> input;

    auto player_move = Move::from(input);

    if (!player_move) {
        std::cout << "Invalid move notation!\n";
    return 1;
}

if (!game.is_legal_move(*player_move)) {
    std::cout << "Illegal move!\n";
    return 1;
}


std::cout << "Playing: " << player_move->to_str() << '\n';

game.make_move(*player_move);
MoveList moves = game.legal_move_list();

    if (!moves.empty()) {
    Move best = searchM(game);
    std::cout << "Playing: " << best.to_str() << '\n';
    game.make_move(best);
    }

game.display();

    move();

}
