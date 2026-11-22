#include <vector>
#include <iostream>
#include <string>
#include <sstream>
#include <map>
#include <optional>
#include "IncreasingOrderShared.h"
#include "IncreasingOrderHybridShared.h"
#include "IncreasingOrderHybridDLX.h"

namespace {

    void increasingOrderHybridSolver_Helper(std::vector<ENode>& nodes, size_t currentOptionNodeIndex, int level, const std::map<size_t, size_t>& optionNodeIndexToOptionIndex, std::vector<size_t>& partialSolution, std::vector<std::vector<int>>& solutions, std::vector<size_t>& toUnhideStorage, size_t sizeToTransitionAt) {
        if (nodes[0].R == 0) { // all items covered
            solutions.emplace_back(partialSolution.cbegin(), partialSolution.cbegin() + level);
            return;
        }

        if (level < sizeToTransitionAt) {
            std::optional<size_t> indexOfNodeInFinalPlausibleOption = getFinalPlausibleIndex(nodes);
            if (!indexOfNodeInFinalPlausibleOption) {
                return;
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
                increasingOrderHybridSolver_Helper(nodes, next, level + 1, optionNodeIndexToOptionIndex, partialSolution, solutions, toUnhideStorage, sizeToTransitionAt);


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
}

std::vector<std::vector<int>> increasingOrderHybridSolver(const std::vector<std::vector<int>>& data, int itemCount, size_t sizeToTransitionAt) {
    std::vector<std::vector<int>> solutions;
    auto [nodes, optionNodeIndexToOptionIndex] = makeLinkStructure<ENode>(data, itemCount);
    std::vector<size_t> partialSolution(itemCount); // assumes every option covers at least one item.
    std::vector<size_t> toUnhideStorage;
    toUnhideStorage.reserve(data.size()); // large enough to hold an index for every option.
    increasingOrderHybridSolver_Helper(nodes, nodes[0].D, 0, optionNodeIndexToOptionIndex, partialSolution, solutions, toUnhideStorage, sizeToTransitionAt);
    return solutions;
}