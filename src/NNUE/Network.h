#ifndef SQUIDBRAIN_NNUE_NETWORK_H
#define SQUIDBRAIN_NNUE_NETWORK_H

#include <fstream>
#include <cstdint>
#include <string>
#include "Square.h"
#include "PieceType.h"
#include "Color.h"


#define SCALE 400
#define QA 255
#define QB 64


struct alignas(64) Network {

    int16_t accumulator_weights[768][256];
    int16_t accumulator_biases[256];
    int16_t output_weights[2 * 256];
    int16_t output_bias;
};

struct Accumulator {
    int16_t values[256];
};


inline int calculateIndex(libchess::Color perspective, libchess::Square square,
                        libchess::PieceType pieceType, libchess::Color side)
{
    int c  = side;
    int sq = square.value();
    int pt = pieceType;

    if (perspective == libchess::constants::BLACK) {
        c  ^= 1;
        sq ^= 56;
    }

    return c * 384 + pt * 64 + sq;
}

struct AccumulatorPair {
    Accumulator white;
    Accumulator black;
};

void accumulatorAdd(const struct Network* const network, struct Accumulator* accumulator, size_t index)
{
    for (int i = 0; i < 256; i ++)
        accumulator->values[i] += network->accumulator_weights[index][i];
}

void accumulatorSub(const struct Network* const network, struct Accumulator* accumulator, size_t index)
{
    for (int i = 0; i < 256; i ++)
        accumulator->values[i] -= network->accumulator_weights[index][i];
}
int16_t CReLU(int16_t value, int16_t min, int16_t max)
{
    if (value <= min)
        return min;

    if (value >= max)
        return max;

    return value;
}

// Example: CReLU activation
int32_t activation(int16_t value)
{
    return CReLU(value, 0, QA);
}

// When forwarding the accumulator values, the network does not consider the color of the perspectives.
// Rather, we are more interested in whether the accumulator is from the perspective of the side-to-move.
int32_t forward(const struct Network*     const network,
                const struct Accumulator* const stm_accumulator,
                const struct Accumulator* const nstm_accumulator)
{
    int32_t eval = 0;

    // Dot product to the weights
    for (int i = 0; i < 256; i++)
    {
        // BEWARE of integer overflows here.
        eval += activation( stm_accumulator->values[i]) * network->output_weights[i];
        eval += activation(nstm_accumulator->values[i]) * network->output_weights[i + 256];
    }

    // Uncomment the following dequantization step when using SCReLU
    // eval /= QA;
    eval += network->output_bias;

    eval *= SCALE;
    eval /= QA * QB;

    return eval;
}

inline Network net;

inline bool loadNetwork(const std::string& path)
{
    std::ifstream file(path, std::ios::binary);

    if (!file.is_open()) {
        std::cerr << "Could not open: " << path << '\n';
        return false;
    }

    if (!file.read(reinterpret_cast<char*>(&net), sizeof(Network))) {
        std::cerr << "Could not read network data. Bytes read: "
                << file.gcount() << '\n';
        return false;
    }

    return true;
}
#endif