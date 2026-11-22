#include <vector>
#include <iostream>
#include <string>
#include <sstream>
#include <map>
#include <optional>
#include "IncreasingOrderShared.h"
#include "IncreasingOrderHybridShared.h"

void hideOption(std::vector<ENode>& nodes, size_t indexForNormalNode, bool removeEncounteredOptionNodes) {
    size_t currentIndex = indexForNormalNode + 1;
    while (currentIndex != indexForNormalNode) {
        if (nodes[currentIndex].type == 1) { // option node
            // Loop back around to the previous option node. i.e. the option node associated with the input normal node.
            currentIndex = nodes[currentIndex].L;
            if (removeEncounteredOptionNodes) {
                // remove option node from vertical list of option nodes
                nodes[nodes[currentIndex].U].D = nodes[currentIndex].D;
                nodes[nodes[currentIndex].D].U = nodes[currentIndex].U;
            }
            ++currentIndex;
        } else {
            nodes[nodes[currentIndex].U].D = nodes[currentIndex].D;
            nodes[nodes[currentIndex].D].U = nodes[currentIndex].U;
            --nodes[nodes[currentIndex].L].count; // decrement counter of remaining options covering item
            ++currentIndex; // proceed to the next node belonging to the current option.
        }
    }
}

void unhideOption(std::vector<ENode>& nodes, size_t indexForNormalNode, bool restoreEncounteredOptionNodes) {
    size_t currentIndex = indexForNormalNode - 1;
    while (currentIndex != indexForNormalNode) {
        if (nodes[currentIndex].type == 1) { // option node
            if (restoreEncounteredOptionNodes) {
                nodes[nodes[currentIndex].U].D = currentIndex;
                nodes[nodes[currentIndex].D].U = currentIndex;
            }
            currentIndex = nodes[currentIndex].R - 1; // loop back around to the last node belonging to the current option.
        } else {
            nodes[nodes[currentIndex].U].D = currentIndex;
            nodes[nodes[currentIndex].D].U = currentIndex;
            ++nodes[nodes[currentIndex].L].count; // increment counter of remaining options covering item
            --currentIndex; // proceed to the previous node belonging to the current option.
        }
    }
}

void hideOptionUsingOptionNode(std::vector<ENode>& nodes, size_t indexForOptionNode) {
    nodes[nodes[indexForOptionNode].U].D = nodes[indexForOptionNode].D;
    nodes[nodes[indexForOptionNode].D].U = nodes[indexForOptionNode].U;
    size_t currentIndex = indexForOptionNode + 1;
    while (nodes[currentIndex].type == 2) {
        nodes[nodes[currentIndex].U].D = nodes[currentIndex].D;
        nodes[nodes[currentIndex].D].U = nodes[currentIndex].U;
        --nodes[nodes[currentIndex].L].count; // decrement counter of remaining options covering item
        ++currentIndex; // proceed to the next node belonging to the current option.
    }
}

void unhideOptionUsingOptionNode(std::vector<ENode>& nodes, size_t indexForOptionNode) {
    size_t currentIndex = nodes[indexForOptionNode].R - 1;
    while (nodes[currentIndex].type == 2) {
        nodes[nodes[currentIndex].U].D = currentIndex;
        nodes[nodes[currentIndex].D].U = currentIndex;
        ++nodes[nodes[currentIndex].L].count; // decrement counter of remaining options covering item
        --currentIndex; // proceed to the next node belonging to the current option.
    }
    nodes[nodes[indexForOptionNode].U].D = indexForOptionNode;
    nodes[nodes[indexForOptionNode].D].U = indexForOptionNode;
}

void cover(std::vector<ENode>& nodes, size_t indexForItemNode, bool removeEncounteredOptionNodes) {
    size_t currentIndex = nodes[indexForItemNode].D;
    while (currentIndex != indexForItemNode) {
        hideOption(nodes, currentIndex, removeEncounteredOptionNodes);
        currentIndex = nodes[currentIndex].D;
    }
    nodes[nodes[indexForItemNode].L].R = nodes[indexForItemNode].R;
    nodes[nodes[indexForItemNode].R].L = nodes[indexForItemNode].L;
}

void uncover(std::vector<ENode>& nodes, size_t indexForItemNode, bool restoreEncounteredOptionNodes) {
    nodes[nodes[indexForItemNode].L].R = indexForItemNode;
    nodes[nodes[indexForItemNode].R].L = indexForItemNode;
    size_t currentIndex = nodes[indexForItemNode].U;
    while (currentIndex != indexForItemNode) {
        unhideOption(nodes, currentIndex, restoreEncounteredOptionNodes);
        currentIndex = nodes[currentIndex].U;
    }
}

void algorithmXHelper(std::vector<ENode>& nodes, int level, std::vector<size_t>& partialSolution, std::vector<std::vector<int>>& solutions) {
    if (nodes[0].R == 0) { // all items covered
        // note a copy of partialSolution is made.
        solutions.emplace_back(partialSolution.cbegin(), partialSolution.cbegin() + level);
        return;
    }
    bool flag = true;
    size_t minOptionsCovering;
    size_t currentNodeIndex = nodes[0].R;
    size_t indexOfChosenItem;
    while (currentNodeIndex != 0) {
        if (flag || nodes[currentNodeIndex].count < minOptionsCovering) {
            flag = false;
            minOptionsCovering = nodes[currentNodeIndex].count;
            indexOfChosenItem = currentNodeIndex;
        }
        currentNodeIndex = nodes[currentNodeIndex].R;
    }
    cover(nodes, indexOfChosenItem, false);

    size_t currentOptionNodeIndex = nodes[indexOfChosenItem].D;
    while (currentOptionNodeIndex != indexOfChosenItem) {
        // now cover all the items covered by the current option
        size_t curr = currentOptionNodeIndex + 1;
        while (curr != currentOptionNodeIndex) {
            size_t top = nodes[curr].L;
            if (nodes[curr].type == 1) { // option node
                curr = nodes[curr].L + 1;
            } else {
                cover(nodes, top, false);
                ++curr;
            }
        }
        partialSolution[level] = nodes[currentOptionNodeIndex].R; // on normal nodes, the R property is used to point to the index of the associated option
        algorithmXHelper(nodes, level + 1, partialSolution, solutions);

        // undo the covering
        curr = currentOptionNodeIndex - 1;
        while (curr != currentOptionNodeIndex) {
            size_t top = nodes[curr].L;
            if (nodes[curr].type == 1) { // option node
                curr = nodes[curr].R - 1;
            } else {
                uncover(nodes, top, false);
                --curr;
            }
        }
        currentOptionNodeIndex = nodes[currentOptionNodeIndex].D;
    }

    uncover(nodes, indexOfChosenItem, false);
}