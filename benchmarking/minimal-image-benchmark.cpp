#include <chrono>
#include <vector>
#include <random>
#include <iostream>
#include <algorithm>

#include "../orderly/MinimalImage.h"
#include "../SymmetricGroupElement.h"
#include "../SymmetricGroupUtils.h"
#include "../AbstractOvalUtils.h"

std::vector<SymmetricGroupElement<11>> getPseudoRandomListOfInvolutions(const std::vector<SymmetricGroupElement<11>>& universe, size_t size, std::mt19937& gen) {
    std::vector<SymmetricGroupElement<11>> result;
    result.reserve(size);
    size_t currentIndex = 0;
    for (int i = 0; i < size; ++i) {
        size_t finalPermissibleIndex = universe.size() - size + i;
        std::uniform_int_distribution<size_t> distrib(currentIndex, finalPermissibleIndex);
        size_t selectedIndex = distrib(gen);
        result.push_back(universe.at(selectedIndex));
        currentIndex = selectedIndex + 1;
    }
    //std::cout << listOfPermutationsToString(result) << "\n";
    return result;
}

std::vector<std::vector<SymmetricGroupElement<11>>> getMultiplePseudoRandomListsOfInvolutions() {
    constexpr int listSize = 100;
    constexpr int listCount = 20000;
    constexpr unsigned int fixedSeed = 1;
    std::mt19937 gen;
    gen.seed(fixedSeed);
    auto universe = getAbstractOvalCandidatePermutations<10>();
    std::sort(universe.begin(), universe.end());
    std::vector<std::vector<SymmetricGroupElement<11>>> lists;
    lists.reserve(listCount);
    for (int i = 0; i < listCount; ++i) {
        lists.push_back(getPseudoRandomListOfInvolutions(universe, listSize, gen));
    }
    return lists;
}

void benchmarkMinimalImageChecker() {
    std::vector<std::vector<SymmetricGroupElement<11>>> listOflistsOfInvolutions = getMultiplePseudoRandomListsOfInvolutions();
    auto start = std::chrono::steady_clock::now();
    for (const std::vector<SymmetricGroupElement<11>>& list: listOflistsOfInvolutions) {
        isSetOfInvolutionsMinimal_V2<11>(list, 1);
    }
    auto end = std::chrono::steady_clock::now();
    auto elapsed = end - start;
    std::cout << "Calculating minimal image took " << std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count() << " microseconds \n";
}

int main() {
    benchmarkMinimalImageChecker();
    std::exit(0);
}