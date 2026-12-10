# GFC
Generalized Feistel Cipher used to draw random numbers in a range between [0, N]. The random functions implemented are SplitMix, and AES128 with Intel SIMD instructions.

I also implemented a simple N Bits LFSR as an alternative random number generator.

The memory complexity is O(1), the time complexity is O(1) to draw 1 number. 

Using SplitMix will be faster than AES128 due to the multiple encoding rounds, but the GFC combined with SplitMix won't be cryptographically secure.

# Generalized Feistel Cipher

This algorithm decomposes a number to permute as two inputs to feed to a Feistel Network. This decomposition depends on a parameter based on the size of the range to sample from and allows the Feistel Network to never leave our range (up to the next power of 2 above N).
This is especially interesting since it allows us to use any random function while keeping its randomness and cryptographic properties without caring much about our range (whether it is contained in 4, 15, or 64 bits). In our case, we only need the random function to accept an input size of 64 bits and return 64 bits of output with acceptable randomness. I implemented two random functions for this exercise: 
• SplitMix
• AES128 ECB mode with AES-NI SIMD instructions

## SplitMix
SplitMix is a very simple, efficient and yet robust PRNG that passes very well known batteries of statistical tests such as TestU01’s BigCrush. Therefore, using it as a random function produces very good results, I just added a xor with the input key for it to fit in the GFC algorithm.

### Randomness tests results
This section lists the randomness tests results of the PractRand Framework on the Generalized Feistel Cipher with SplitMix round function. This framework provides a collection of statistical tests to determine whether or not a sequence of bits has good randomness. It would be a good idea to combine these tests with TestU01 small/medium/big crunches tests but I assumed it was already a pretty good proof of randomness for this exercise and adapting TestU01 to 64 bits (or anything else than 32) random generators can be cumbersome (need to test lower 32 bits part, upper part, in reverse order, and alternating lower and upper part, which makes 6 long tests to conduct if we go for big crush).
I ran 4 tests with different values for N: 64 (Fig 1), 32 (Fig 2), 16 (Fig 3) and 8 (Fig 4). As a note, to make sure the algorithm provides good randomness, we should also test on non power of 2 values, which I haven’t tried yet.

We can see that the implemented solution doesn’t fail except when the generated values exceeds the period of the internal state (Fig 2), for 32 bits, it fails between generating 228GB, which equals 231 bits, and 230 bytes, which equals
<img width="867" height="872" alt="image" src="https://github.com/user-attachments/assets/5ddbfd85-7fb7-4777-a70d-b540b1449f20" />
4 rounds GFC, 64 bits numbers generation, no failure

<img width="990" height="655" alt="image" src="https://github.com/user-attachments/assets/3c5c62d7-cab5-4cde-872a-ebd9a634531e" />
32 bits, failed between 228GB and 230GB generated numbers

233 bits. Our period N = 232 − 1 being in this range, the result is logical.
However some more accurate experiment should be conducted to ensure strong
randomness on the last power of 2 of our period. Indeed, the last power of 2
sampled values should not produce failures or suspiciousness, yet we don’t have
enough granularity in the PractRand results to reject this hypothesis. For better
assumption on the randomness, more range of values should also be tested.
For 64 bits The algorithm hasn’t shown failures in the test for 1 terabyte of
generated numbers. As a reference, Mersenne Twister fails between 256 and
512GB of numbers generated. The ”Evaluation unusual” mention appears when
we have low p-value but not low enough to assert suspicion on the randomness
quality.
I also ran the test with 3 Feistel rounds instead of 4, which showed statistical
failures as expected (Fig 3)

## AES128
As a bonus, I also implemented the AES128 in ECB mode using the intel AESNI
SIMD instructions. If we only cared about randomness, using SplitMix will
be enough and faster, however, to have a cryptographically secure solution, this
round function would be far better (but not perfect as ECB is vulnerable to
some attacks).
<img width="996" height="887" alt="image" src="https://github.com/user-attachments/assets/38d11a8e-349f-48a3-89d3-c5f3a6bc3b63" />

3 rounds GFC, 64 bits numbers generation, failure

Regarding the results, I did ran a quick PractRand on only 16GB of output
values for slight sanity check as I already had interesting results with the
SplitMixbut, though it is far from enough to assume it has good randomness.
Also, if we ever wanted a cryptographically secure solution, it would be important
to be run statistical tests to ensure the randomness of the function
(TestU01, PractRand) and test the resilience of the generator to cryptographic
attacks, since a random function might not be cryptographically secure (though
a cryptographically secure function must have strong randomness).

# Other candidates: LFSR and PCG
Another possible solution was to implement a period-scalable PRNG, which
LFSR and LCG can be.
## LFSR
However, the LFSR, despite meeting the space and time complexity requirements,
yields poor randomness by design. Indeed, each iteration will only
change the first bit of our input, which makes it a bad candidate randomness
wise.
To get good randomness properties, we would need to use more robust PRNGs
based on this technique. Maybe generators such as xoshiro256++/xoshiro256**
[3] could give satisfying results but scaling these algorithms to work on any number
of bits require a little bit of work (if it is possible in the first place).
In this exercise, I implemented a Fibonacci LFSR and did not try to get beyond
that point.
## PCG
From my researches, these types of PRNGs seemed like strong potential candidates.
They all rely on LCG, which can yield full period for any number of
bits providing a good choice of parameters a and c in the computation of our
next state Xn+1 = (aXn + c) mod m where m is the next power of 2 above N.
However LCGs are very weak randomness-wise, which is why PCG algorithms,
which apply a random permutation on top of LCG to improve statistical randomness,
could be a very strong candidate.
