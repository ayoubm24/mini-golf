/// @file rng.cpp
/// @brief Implementation of the Rng class.
//         Requires C++17.


#include <random>
#include "rng.h"

using std::random_device;
using std::seed_seq;
using std::uniform_int_distribution;
using std::uniform_real_distribution;

Rng::Rng()
{
    if (!isSeeded) 
    {
        seedRNG();
    }
}

Rng::Rng(int seedValue)  
{
    // If a specific seed is provided, force the sequence reset
    seedRNG(seedValue);
}

int Rng::getRandom(int min, int max) 
{
    // Generating the distribution locally allows dynamic ranges 
    // on every call while safely reusing the static engine.
    uniform_int_distribution<int> dist(min, max);
    return dist(rng);  
}

float Rng::getRandom(float min, float max) 
{
    // uniform_real_distribution generates a float in the range [min, max)
    uniform_real_distribution<float> dist(min, max);
    return dist(rng);  
}

void Rng::seedRNG() 
{
    random_device rd;
    
    // Stretch the entropy using 8 32-bit values 
    seed_seq seq{rd(), rd(), rd(), rd(), rd(), rd(), rd(), rd()};
    rng.seed(seq);
    
    isSeeded = true;
}

void Rng::seedRNG(int seedValue) 
{
    rng.seed(seedValue);
    isSeeded = true;
}