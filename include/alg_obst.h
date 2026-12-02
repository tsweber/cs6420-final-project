#ifndef ALG_OBST_H
#define ALG_OBST_H

#include <cstdint>
#include <memory>
#include <vector>

struct SearchKey
{
  int key;
  int frequency;
};

struct BstNode
{
  SearchKey entry;
  std::unique_ptr<BstNode> left;
  std::unique_ptr<BstNode> right;
};

struct BstResult
{
  std::unique_ptr<BstNode> root;

  // total visits across all searches and average visits per search
  std::int64_t weightedCost;
  double expectedCost;
};

// both builders require strictly increasing keys and nonnegative frequencies.
// an empty input or zero total frequency has an expected cost of zero.
BstResult buildOptimalBst(const std::vector<SearchKey> &keys);
BstResult buildBalancedBst(const std::vector<SearchKey> &keys);

#endif
