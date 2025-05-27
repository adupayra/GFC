#pragma once

#include <vector>

/**
 * Additional random number generator that is weak compared to GFC.
 * Random sampler based on Fibonacci LFSR PRNG. Those types of PRNG have the particularity (on top of cycling on its state space without repetition) to be designable for any numbers of bits
 * given the correct parameters. However, only the most significant bit is changed when generating the next state, so its randomness is pretty weak.
 * Will ouptut a value in O(2) on average, on the worst case where N is 2^n
*/
class NBitsLFSR
{
public:
    NBitsLFSR(uint64_t N);

    uint64_t GenerateRandom();

private:

    /** Transition to the next state */
    void Next();

    /** 
     * Correspond to the polynomials which are used to decide which bits are xored
     * These values should also be computable but I didn't dig into the maths to understand how they were found yet
    */
    std::vector<std::vector<uint8_t>> taps = {
    { 1 } , // 2
    { 2 } , // 3
    { 3 } , // 4
    { 3 } , // 5
    { 5 } , // 6
    { 6 } , // 7
    { 6, 5, 4 } , // 8
    { 5 } , // 9
    { 7 } , // 10
    { 9 } , // 11 
    { 11, 10, 4} , // 12
    { 12, 11, 8} , // 13
    { 13, 12, 2} , // 14
    { 14 }, // 15
    { 14, 13, 11}, // 16
    { 14} , // 17
    { 11} , // 18
    { 18, 17, 14} , // 19
    { 17} , // 20
    { 19} , // 21
    { 21} , // 22
    { 18} , // 23
    { 23, 22, 17} , //24
    { 22} , // 25
    { 6, 2, 1} , // 26
    { 5, 2, 1} , // 27
    { 25} , // 28
    { 27} , // 29
    { 6, 4, 1} , // 30
    { 28}, // 31
    { 22, 2, 1}, // 32
    { 20}, // 33
    { 27, 2, 1}, // 34
    { 33}, // 35
    { 25}, // 36
    { 5, 4, 3, 2, 1}, // 37
    { 6, 5, 1}, // 38
    { 35}, // 39
    { 38, 21, 19}, // 40
    { 38}, // 41
    { 41, 20, 19}, // 42
    { 42, 38, 37}, // 43
    { 43, 18, 17}, // 44
    { 44, 42, 41}, // 45
    { 45, 26, 25}, // 46
    { 42}, // 47
    { 47, 21, 20}, // 48
    { 40}, // 49
    { 49, 24, 23}, // 50
    { 50, 36, 35}, // 51
    { 49}, // 52
    { 52, 38, 37}, // 53
    { 53, 18, 17}, // 54
    { 31}, // 55
    { 55, 35, 34}, // 56
    { 50}, // 57
    { 39}, // 58
    { 58, 38, 37}, // 59
    { 59}, // 60
    { 60, 46, 45}, // 61
    { 61, 6, 5}, // 62
    { 62}, // 63
    { 63, 61, 60} // 64
    };

    unsigned int m_nbBits;

    /** The polynomial used by our NBits LFSR*/
    std::vector<uint8_t>* tapsArray = nullptr;
};