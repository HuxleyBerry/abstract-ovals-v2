#ifndef FIND_GENERATED_ELEMENTS_H
#define FIND_GENERATED_ELEMENTS_H

#include <queue>
#include <unordered_set>
#include <unordered_map>
#include <vector>
#include <array>
#include <cstdint>
#include <utility>
#include <functional>
#include <cassert>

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

enum class GroupAction {
    LeftMultiplication,
    Conjugation
};

template <size_t N>
void breadthFirstSearchWithGenerators(const std::vector<SymmetricGroupElement<N>>& generators, const SymmetricGroupElement<N>& start, GroupAction action, std::function<void(const SymmetricGroupElement<N>&, const SymmetricGroupElement<N>&, const SymmetricGroupElement<N>&)> func) {
    std::unordered_set<SymmetricGroupElement<N>, PermutationHasher<N>> visited;
    std::queue<SymmetricGroupElement<N>> queue;
    queue.push(start);
    visited.insert(start);
    while (queue.size() != 0) {
        const SymmetricGroupElement<N>& top = queue.front();
        for (const SymmetricGroupElement<N>& generator: generators) {
            const SymmetricGroupElement<N> result = action == GroupAction::LeftMultiplication ? generator * top : conjugate(top, generator);
            if (visited.count(result) == 0) {
                queue.emplace(result);
                visited.insert(result);
                //std::cout << "bfs found: " << product.toString() << " from " << generator << " and " << top << "\n";
                func(result, generator, top);
            }
        }
        queue.pop();
    }
}

template <size_t N>
std::vector<SymmetricGroupElement<N>> findGeneratedElements(const std::vector<SymmetricGroupElement<N>>& generators) {
    std::vector<SymmetricGroupElement<N>> visitedVector;
    visitedVector.emplace_back();
    breadthFirstSearchWithGenerators<N>(generators, SymmetricGroupElement<N>(), GroupAction::LeftMultiplication, [&visitedVector](const SymmetricGroupElement<N>& perm, const SymmetricGroupElement<N>& generatorUsed, const SymmetricGroupElement<N>& prevPerm) {
        visitedVector.push_back(perm);
    });
    return visitedVector;
}

// Uses basic version of Schreier Sims algorithm
template <size_t N>
std::vector<SymmetricGroupElement<N>> findGeneratorsForStabilizer(const std::vector<SymmetricGroupElement<N>>& overgroupGenerators, const SymmetricGroupElement<N>& toStabilize) {
    // we store a transversal for each element in the orbit
    // for large orbit sizes, it may make more sense to use a Schreier vector, but I don't believe that to be important for the orbit sizes
    // we are dealing with
    std::unordered_map<SymmetricGroupElement<N>, SymmetricGroupElement<N>, PermutationHasher<N>> orbitElementToTransversal;
    orbitElementToTransversal.insert({toStabilize, SymmetricGroupElement<N>()});
    breadthFirstSearchWithGenerators<N>(overgroupGenerators, toStabilize, GroupAction::Conjugation, [&orbitElementToTransversal](const SymmetricGroupElement<N>& perm, const SymmetricGroupElement<N>& generatorUsed, const SymmetricGroupElement<N>& prevPerm) {
        // a ^ (hg) = (a^g)^h
        orbitElementToTransversal.insert({perm, generatorUsed * orbitElementToTransversal.at(prevPerm)});
    });
    std::unordered_set<SymmetricGroupElement<N>,PermutationHasher<N>> stabilizerGenerators;
    for (const auto& [orbitElement, transversal]: orbitElementToTransversal) {
        for (const auto& generator: overgroupGenerators) {
            SymmetricGroupElement<N> toInsert = orbitElementToTransversal[conjugate(orbitElement, generator)].inverse() * generator * transversal;
            if (!toInsert.isIdentity()) {
                stabilizerGenerators.insert(toInsert);
            }
        }
    }
    return std::vector(stabilizerGenerators.cbegin(), stabilizerGenerators.cend());
}

#endif