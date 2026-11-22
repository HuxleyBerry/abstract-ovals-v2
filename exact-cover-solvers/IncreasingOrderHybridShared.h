#ifndef INCREASING_ORDER_HYBRID_SHARED_H
#define INCREASING_ORDER_HYBRID_SHARED_H

void hideOption(std::vector<ENode>& nodes, size_t indexForNormalNode, bool removeEncounteredOptionNodes);

void unhideOption(std::vector<ENode>& nodes, size_t indexForNormalNode, bool restoreEncounteredOptionNodes);

void hideOptionUsingOptionNode(std::vector<ENode>& nodes, size_t indexForOptionNode);

void unhideOptionUsingOptionNode(std::vector<ENode>& nodes, size_t indexForOptionNode);

void cover(std::vector<ENode>& nodes, size_t indexForItemNode, bool removeEncounteredOptionNodes);

void uncover(std::vector<ENode>& nodes, size_t indexForItemNode, bool restoreEncounteredOptionNodes);

void algorithmXHelper(std::vector<ENode>& nodes, int level, std::vector<size_t>& partialSolution, std::vector<std::vector<int>>& solutions);

#endif