#pragma once

#include <immintrin.h>
#include <stdint.h>

/**
 * This is a pretty straightforward implementation of AES-128 ECB mode using AES-NI SIMD instructions
*/
class AES128SIMD
{
#define NB_ROUNDS 10
public:

    AES128SIMD(uint64_t cipherKey[2]);

    /** 
     * @brief Encodes the input using AES128 in ECB
     * return truncated least 64 least significant bits out of the 128 bits AES outputs
    */
    uint64_t Encode(uint64_t input);

private:

    /**
     * @brief Performs the last step of the Key scheduling for the given round key, which is a mix of xoring the words inside the previous key and xoring the result with the first step scheduling result
     * @param firstStepScheduling given by _mm_aeskeygenassist_si128, which performs rotations and substitutions on the 4 32 bits words input
     * @param previousKey the last key that was generated
     * return the 128 bits key that will be used in one of the encryption rounds
    */
    __m128i FinalizeKeyComputation(__m128i firstStepScheduling, __m128i previousKey);

    /**
     * Computes the whole 11 keys that will be used for each round of the AES encryption, stores them in m_roundKeys
    */
    void ComputeKeys();

    // We need 11 keys for AES128
    __m128i m_roundKeys[NB_ROUNDS + 1];
};