#include "../headers/RandomElementsGenerator.h"

#include <random>
#include <stdexcept>

RandomElementsGenerator::RandomElementsGenerator(
    std::size_t size,
    std::optional<std::uint32_t> seed
) : nOfElements(size), seed(seed) {}

void RandomElementsGenerator::setSize(std::size_t size) {
    nOfElements = size;
}

std::size_t RandomElementsGenerator::size() const {
    return nOfElements;
}

void RandomElementsGenerator::setSeed(std::optional<std::uint32_t> newSeed) {
    seed = newSeed;
}

std::optional<std::uint32_t> RandomElementsGenerator::getSeed() const {
    return seed;
}

std::uint32_t RandomElementsGenerator::resolveSeed() const {
    if (seed.has_value()) {
        return *seed;
    }
    return std::random_device{}();
}

std::vector<int> RandomElementsGenerator::generatePack(int minValue, int maxValue) const {
    if (minValue > maxValue) {
        throw std::invalid_argument("minValue cannot be greater than maxValue.");
    }

    std::mt19937 engine(resolveSeed());
    std::uniform_int_distribution<int> dist(minValue, maxValue);

    std::vector<int> values;
    values.reserve(nOfElements);

    for (std::size_t i = 0; i < nOfElements; ++i) {
        values.push_back(dist(engine));
    }
    return values;
}

void RandomElementsGenerator::fillStructure(
    const std::function<void()>& clearFn,
    const std::function<void(int)>& insertFn,
    int minValue,
    int maxValue
) const {
    if (!clearFn || !insertFn) {
        throw std::invalid_argument("clearFn and insertFn must be valid.");
    }

    clearFn();
    const std::vector<int> values = generatePack(minValue, maxValue);
    for (int value : values) {
        insertFn(value);
    }
}
