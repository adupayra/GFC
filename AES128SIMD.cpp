#include "AES128SIMD.h"

AES128SIMD::AES128SIMD(uint64_t key[2])
{
	m_roundKeys[0] = _mm_load_si128(reinterpret_cast<__m128i*>(key)); // First key is the seed
	ComputeKeys();
}

__m128i AES128SIMD::FinalizeKeyComputation(__m128i firstStepScheduling, __m128i previousKey)
{
	previousKey = _mm_xor_si128(previousKey, _mm_slli_si128(previousKey, 4));
	previousKey = _mm_xor_si128(previousKey, _mm_slli_si128(previousKey, 4));
	previousKey = _mm_xor_si128(previousKey, _mm_slli_si128(previousKey, 4));
	return _mm_xor_si128(previousKey, _mm_shuffle_epi32(firstStepScheduling, _MM_SHUFFLE(3, 3, 3, 3)));
}

void AES128SIMD::ComputeKeys()
{
	m_roundKeys[1] = FinalizeKeyComputation(_mm_aeskeygenassist_si128(m_roundKeys[0], 0x01), m_roundKeys[0]);
	m_roundKeys[2] = FinalizeKeyComputation(_mm_aeskeygenassist_si128(m_roundKeys[1], 0x02), m_roundKeys[1]);
	m_roundKeys[3] = FinalizeKeyComputation(_mm_aeskeygenassist_si128(m_roundKeys[2], 0x04), m_roundKeys[2]);
	m_roundKeys[4] = FinalizeKeyComputation(_mm_aeskeygenassist_si128(m_roundKeys[3], 0x08), m_roundKeys[3]);
	m_roundKeys[5] = FinalizeKeyComputation(_mm_aeskeygenassist_si128(m_roundKeys[4], 0x10), m_roundKeys[4]);
	m_roundKeys[6] = FinalizeKeyComputation(_mm_aeskeygenassist_si128(m_roundKeys[5], 0x20), m_roundKeys[5]);
	m_roundKeys[7] = FinalizeKeyComputation(_mm_aeskeygenassist_si128(m_roundKeys[6], 0x40), m_roundKeys[6]);
	m_roundKeys[8] = FinalizeKeyComputation(_mm_aeskeygenassist_si128(m_roundKeys[7], 0x80), m_roundKeys[7]);
	m_roundKeys[9] = FinalizeKeyComputation(_mm_aeskeygenassist_si128(m_roundKeys[8], 0x1B), m_roundKeys[8]);
	m_roundKeys[10] = FinalizeKeyComputation(_mm_aeskeygenassist_si128(m_roundKeys[9], 0x36), m_roundKeys[9]);
}

uint64_t AES128SIMD::Encode(uint64_t input)
{
	// Padding our value to 128 bits
	uint64_t paddedInput[2] = { input, 0 };
	__m128i* castInput = reinterpret_cast<__m128i*>(paddedInput);
	__m128i registerInput = _mm_load_si128(castInput);
	registerInput = _mm_xor_si128(registerInput, m_roundKeys[0]); // First round, only xoring input with first round key
	for (size_t i = 0; i < NB_ROUNDS - 1; i++)
	{
		registerInput = _mm_aesenc_si128(registerInput, m_roundKeys[i + 1]);
	}

	_mm_store_si128(castInput, _mm_aesenclast_si128(registerInput, m_roundKeys[NB_ROUNDS])); // Last round where column mixing step is omitted 
	return reinterpret_cast<uint64_t*>(castInput)[0]; // This specific return is not compliant with the AES implementation, it is specific to our needs. In our case, we only need 64 bits.
}