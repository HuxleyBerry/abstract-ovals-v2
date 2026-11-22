#ifndef ORDERLY_ABSTRACT_OVAL_FINDER_V2_H
#define ORDERLY_ABSTRACT_OVAL_FINDER_V2_H

#include <vector>
#include <map>
#include <optional>
#include "MinimalImageWithCache.h"
#include "../orderly/MinimalImage.h"
#include "../AbstractOvalUtils.h"
#include "../SymmetricGroupElement.h"
#include "../exact-cover-solvers/IncreasingOrderShared.h"
#include "../exact-cover-solvers/IncreasingOrderHybridShared.h"


namespace OAOF_V2 {
    template <size_t order>
    void orderlyExactCoverSolverHelper2(const std::vector<SymmetricGroupElement<order + 1>>& candidateInvolutions, std::vector<ENode>& nodes, size_t currentOptionNodeIndex, int level, const std::map<size_t, size_t>& optionNodeIndexToOptionIndex, std::vector<size_t>& partialSolution, std::vector<std::vector<int>>& solutions, MinimalImageWithCache::StabilizerCache<order + 1>& sCache, std::vector<size_t>& toUnhideStorage, size_t sizeToTransitionAt) {
        //printAllNodes(nodes);
        if (nodes[0].R == 0) { // all items covered
            //std::cout << "SOLUTION FOUND\n";
            solutions.emplace_back(partialSolution.cbegin(), partialSolution.cbegin() + level);
            return;
        }

        if (level < sizeToTransitionAt) {
            std::optional<size_t> indexOfNodeInFinalPlausibleOption = getFinalPlausibleIndex(nodes);
            if (!indexOfNodeInFinalPlausibleOption) {
                return;
            }

            if (level != 0) {
                // level is the length of the current partial solution, so one more than the index most recently set in the partial solution
                // Therefore, we just changed the partial solution at index (level - 1)
                // The stabilizers will still be valid up until index (level - 2)
                sCache.cacheFreshUpTo = std::min(sCache.cacheFreshUpTo, level - 2);
                if (!MinimalImageWithCache::isSetOfInvolutionsMinimal<order + 1>(candidateInvolutions, partialSolution, level, sCache)) {
                    //std::cout << "level " << level << ": pruning due to being non-minimal\n";
                    return;
                }
            }

            size_t initialUnhideStorageSize = toUnhideStorage.size();
            
            while (currentOptionNodeIndex != 0) {
                if (currentOptionNodeIndex > indexOfNodeInFinalPlausibleOption) {
                    break;
                }
                size_t currIndexWithinOption = currentOptionNodeIndex + 1;

                while (nodes[currIndexWithinOption].type == 2) {
                    cover(nodes, nodes[currIndexWithinOption].L, true);
                    ++currIndexWithinOption;
                }

                size_t next = nodes[0].D;

                partialSolution[level] = optionNodeIndexToOptionIndex.at(currentOptionNodeIndex);
                orderlyExactCoverSolverHelper2<order>(candidateInvolutions, nodes, next, level + 1, optionNodeIndexToOptionIndex, partialSolution, solutions, sCache, toUnhideStorage, sizeToTransitionAt);


                --currIndexWithinOption;
                while (nodes[currIndexWithinOption].type == 2) {
                    uncover(nodes, nodes[currIndexWithinOption].L, true);
                    --currIndexWithinOption;
                }

                // TODO: rather than hiding, consider amending the uncovering above to skip the unhiding that this hiding undoes
                // TODO: or even better, don't hide at all, and modify the algorithm X to only work below the selected option
                hideOptionUsingOptionNode(nodes, currentOptionNodeIndex);
                toUnhideStorage.push_back(currentOptionNodeIndex);

                currentOptionNodeIndex = nodes[0].D;
            }

            while (toUnhideStorage.size() > initialUnhideStorageSize) {
                unhideOptionUsingOptionNode(nodes, toUnhideStorage.back());
                toUnhideStorage.pop_back();
            }
        } else {
            algorithmXHelper(nodes, level, partialSolution, solutions);
        }
    }

    template <size_t order>
    std::vector<std::vector<int>> orderlyExactCoverSolver(const std::vector<SymmetricGroupElement<order + 1>>& candidateInvolutions, const std::vector<std::vector<int>>& coveringData, int itemCount, size_t sizeToTransitionAt) {
        std::vector<std::vector<int>> solutions;
        auto [nodes, optionNodeIndexToOptionIndex] = makeLinkStructure<ENode>(coveringData, itemCount);
        std::vector<size_t> partialSolution(itemCount); // assumes every option covers at least one item.
        MinimalImageWithCache::StabilizerCache<order + 1> sCache(sizeToTransitionAt);
        std::vector<size_t> toUnhideStorage;
        toUnhideStorage.reserve(coveringData.size()); // large enough to hold an index for every option.
        orderlyExactCoverSolverHelper2<order>(candidateInvolutions, nodes, nodes[0].D, 0, optionNodeIndexToOptionIndex, partialSolution, solutions, sCache, toUnhideStorage, sizeToTransitionAt);
        return solutions;
    }

    template <size_t order>
    std::vector<std::vector<SymmetricGroupElement<order + 1>>> orderlyAbstractOvalFinder(size_t sizeToTransitionAt) {
        std::vector<SymmetricGroupElement<order + 1>> candidateInvolutions(getAbstractOvalCandidatePermutations<order>());
        // need to sort to be compatible with the minimal image checking
        std::sort(candidateInvolutions.begin(), candidateInvolutions.end());
        std::vector<FourPoints> quadruplesToBeCovered(getPointCombinationsForAbstractOval(order));
        auto coveringData = getCovering<order>(candidateInvolutions, quadruplesToBeCovered);
        std::vector<std::vector<int>> solutionsAsIndices = orderlyExactCoverSolver<order>(candidateInvolutions, coveringData, quadruplesToBeCovered.size(), sizeToTransitionAt);
        return involutionIndicesToAbstractOvals<order>(solutionsAsIndices, candidateInvolutions, false);
    }

    template <size_t order>
    std::vector<std::vector<SymmetricGroupElement<order + 1>>> orderlyAbstractOvalFinderNoIsomorphs(size_t sizeToTransitionAt) {
        auto unfiltered = orderlyAbstractOvalFinder<order>(sizeToTransitionAt);
        std::cout << unfiltered.size() << "\n";
        std::cout << "Abstract Ovals found, now filtering out isomorphs\n";
        std::vector<std::vector<SymmetricGroupElement<order + 1>>> filtered;
        for (auto& invList: unfiltered) {
            // because we've used a hybrid method, the latter part of the involution list may not be sorted
            // we need to sort before checking for minimality
            std::sort(invList.begin() + sizeToTransitionAt, invList.end());
            if (isSetOfInvolutionsMinimal<order + 1>(invList)) {
                if (order%2 == 1) {
                    invList.emplace_back("()");
                }
                filtered.push_back(std::move(invList));
            }
        }
        return filtered;
    }

    template <size_t N>
    void printAllAbstractOvals(size_t sizeToTransitionAt = 0) {
        ::printAllAbstractOvals<N>([&](){ return orderlyAbstractOvalFinderNoIsomorphs<N>(sizeToTransitionAt); });
    }

    void printAllAbstractOvalsOfOrder(int order);
}

#endif