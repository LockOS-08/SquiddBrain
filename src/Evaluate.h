#ifndef LIBCHESS_EVALUATE_H
#define LIBCHESS_EVALUATE_H
#include "PieceType.h"
#include "Tables.h"
#include <iostream>
#include "Position.h"

using namespace libchess;
using namespace constants;
using namespace tables;

int evaluate(const Position& position) {

        int knight_score = 0;
    int bishop_score = 0;
    int pawn_score = 0;
    int queen_score = 0;
    int rook_score = 0;

    int pawns = (position.piece_type_bb(constants::PAWN, constants::WHITE).popcount() - position.piece_type_bb(constants::PAWN, constants::BLACK).popcount()) * 100;
    int knights = (position.piece_type_bb(constants::KNIGHT, constants::WHITE).popcount() - position.piece_type_bb(constants::KNIGHT, constants::BLACK).popcount()) * 330;
    int bishops = (position.piece_type_bb(constants::BISHOP, constants::WHITE).popcount() - position.piece_type_bb(constants::BISHOP, constants::BLACK).popcount()) * 320;
    int rooks = (position.piece_type_bb(constants::ROOK, constants::WHITE).popcount() - position.piece_type_bb(constants::ROOK, constants::BLACK).popcount()) * 500;
    int queens = (position.piece_type_bb(constants::QUEEN, constants::WHITE).popcount() - position.piece_type_bb(constants::QUEEN, constants::BLACK).popcount()) * 900;

    int score = 0;
    int material_score = pawns + knights + bishops + rooks + queens;

for (Color color : {constants::WHITE, constants::BLACK}) {


    auto white_knights =
    position.piece_type_bb(constants::KNIGHT, color);

    while (white_knights) {
        Square square = white_knights.forward_bitscan();

        int index = square.value();

        if (color == constants::BLACK) {
        index = square.flipped().value();
    }

        knight_score += tables::knight_table[index];

        white_knights.forward_popbit();
    };

        auto white_bishops =
    position.piece_type_bb(constants::BISHOP, color);

    while (white_bishops) {
        Square square = white_bishops.forward_bitscan();

        int index = square.value();

        if (color == constants::BLACK) {
        index = square.flipped().value();
    }

        bishop_score += tables::bishop_table[index];

        white_bishops.forward_popbit();
    };

        auto white_pawns =
    position.piece_type_bb(constants::PAWN, color);

    while (white_pawns) {
        Square square = white_pawns.forward_bitscan();

        int index = square.value();

        if (color == constants::BLACK) {
        index = square.flipped().value();
    }

        pawn_score += tables::pawn_table[index];

        white_pawns.forward_popbit();
    };

        auto white_rooks =
    position.piece_type_bb(constants::ROOK, color);

    while (white_rooks) {
        Square square = white_rooks.forward_bitscan();

        int index = square.value();

        if (color == constants::BLACK) {
        index = square.flipped().value();
    }

        rook_score += tables::rook_table[index];

        white_rooks.forward_popbit();
    };

        auto white_queens =
    position.piece_type_bb(constants::QUEEN, color);

    while (white_queens) {
        Square square = white_queens.forward_bitscan();

        int index = square.value();

        if (color == constants::BLACK) {
        index = square.flipped().value();
    }

        queen_score += tables::queen_table[index];

        white_queens.forward_popbit();
    };


    int positional_score = knight_score + bishop_score + pawn_score + rook_score + queen_score;

    if (color == constants::WHITE) {
    score += positional_score;
} else {
    score -= positional_score;
}

    // std::cout << score << '\n'; <- prints the scores in its head as it evaluates


}
return score + material_score;
}


#endif