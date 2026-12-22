/// @file rng.h
/// @brief A generalized random number generator utility.
//         Requires C++17.

#pragma once

#include <random>

class Rng
{
    private:
        // Shared Class-Level RNG State 
        inline static std::mt19937 rng;
        inline static bool isSeeded = false;

        // Private seed functions
        static void seedRNG();
        static void seedRNG(int);

    public:
        // Constructors
        Rng();
        explicit Rng(int seedValue);

        // Core Generation (Overloaded for ints and floats)
        int getRandom(int min, int max);
        float getRandom(float min, float max);

        // Prevention of copying the generator interface
        Rng(const Rng&) = delete;
        Rng& operator=(const Rng&) = delete;
};