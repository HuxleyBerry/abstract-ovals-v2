#ifndef FIND_GENERATED_ELEMENTS_H
#define FIND_GENERATED_ELEMENTS_H

#include <queue>
#include <unordered_set>
#include <vector>
#include <array>
#include <cstdint>

#include "../SymmetricGroupElement.h"


template <size_t N>
struct PermutationHasher {
    // Source - https://stackoverflow.com/a/2595226
    size_t operator()(const SymmetricGroupElement<N>& el) const {
        const std::array<size_t, N>& arr = el.getInternalArray();
        constexpr std::uint32_t phiMagicConstant = 0x9e3779b9;
        size_t seed = 0;
        for (int i = 0; i < arr.size(); ++i) {
            seed ^= (arr[i] + phiMagicConstant + (seed << 6) + (seed >> 2));
        }
        return seed;
    }
};

template <size_t N>
std::vector<SymmetricGroupElement<N>> findGeneratedElements(const std::vector<SymmetricGroupElement<N>>& generators) {
    std::unordered_set<SymmetricGroupElement<N>, PermutationHasher<N>> visited;
    std::vector<SymmetricGroupElement<N>> visitedVector;
    std::queue<SymmetricGroupElement<N>> queue;
    queue.emplace("()");
    visited.emplace("()");
    visitedVector.emplace_back("()");
    while (queue.size() != 0) {
        const SymmetricGroupElement<N>& top = queue.front();
        for (const SymmetricGroupElement<N>& generator: generators) {
            const SymmetricGroupElement<N> product = top * generator;
            if (visited.count(product) == 0) {
                queue.emplace(product);
                visited.insert(product);
                visitedVector.push_back(product);
            }
        }
        queue.pop();
    }
    return visitedVector;
}

#endif