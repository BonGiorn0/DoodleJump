#include "RandomFunction.hpp"
#include <random>

float getRandomFloat(float a, float b) {
    // Create a random device to seed the random number generator
    std::random_device rd;
    // Create a random engine using the random device as the seed
    std::mt19937 gen(rd());
    // Create a uniform distribution over the specified range [a, b]
    std::uniform_real_distribution<float> dis(a, b);
    // Generate a random float within the specified range and return it
    return dis(gen);
}

int getRandomInt(int a, int b) {
    // Create a random device to seed the random number generator
    std::random_device rd;
    // Create a random engine using the random device as the seed
    std::mt19937 gen(rd());
    // Create a uniform distribution over the specified range [a, b]
    std::uniform_int_distribution<int> dis(a, b);
    // Generate a random integer within the specified range and return it
    return dis(gen);
}

bool probabilityCheck(float percentPossibility) {
    // Ensure the input is within the valid range [0.0, 100.0]
    percentPossibility /= 100;  

    // Create a random device to seed the random number generator
    std::random_device rd;
    // Create a random engine using the random device as the seed
    std::mt19937 gen(rd());
    // Create a uniform real distribution over the range [0.0, 100.0]
    std::uniform_real_distribution<float> dis;

    // Generate a random float between 0.0 and 100.0
    float randomValue = dis(gen);

    // Return true if the random value is less than the given percentage
    return randomValue < percentPossibility;
}

