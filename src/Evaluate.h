#ifndef LIBCHESS_EVALUATE_H
#define LIBCHESS_EVALUATE_H

#include "PieceType.h"
#include "Position.h"
#include "NNUE/Network.h"

inline int evaluate(const libchess::Position& position) {

    using namespace libchess;

    Accumulator white, black;
    for (int i = 0; i < 256; i++)
        white.values[i] = black.values[i] = net.accumulator_biases[i];

    for (Color color : {constants::WHITE, constants::BLACK}) {
        
        for (PieceType type : {constants::PAWN, constants::KNIGHT, constants::BISHOP,
                        constants::ROOK, constants::QUEEN, constants::KING}) {
            auto pieces = position.piece_type_bb(type, color);

            while (pieces) {
                Square square = pieces.forward_bitscan();
                accumulatorAdd(&net, &white, calculateIndex(constants::WHITE, square, type, color));
                accumulatorAdd(&net, &black, calculateIndex(constants::BLACK, square, type, color));
                pieces.forward_popbit();
            }
        }
    }

    if (position.side_to_move() == constants::WHITE)
        return forward(&net, &white, &black);
    return -forward(&net, &black, &white);
}

#endif
