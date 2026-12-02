#include <limits>
#include <stdexcept>
#include <utility>
#include "alg_obst.h"

namespace
{
  using Index = std::size_t;
  using Cost = std::int64_t;

  // check the input and save running totals for the frequency of each range
  std::vector<Cost> frequencySums(const std::vector<SearchKey> &keys)
  {
    std::vector<Cost> sums(keys.size() + 1, 0);

    for (Index i = 0; i < keys.size(); i++)
    {
      if (i > 0 && keys[i - 1].key >= keys[i].key)
      {
        throw std::invalid_argument("Keys must be in strictly increasing order.");
      }

      if (keys[i].frequency < 0)
      {
        throw std::invalid_argument("Search frequencies must be nonnegative.");
      }

      sums[i + 1] = sums[i] + keys[i].frequency;
    }

    return sums;
  }

  template <typename RootSelector>
  std::unique_ptr<BstNode> buildTree(const std::vector<SearchKey> &keys, Index begin, Index end, const RootSelector &selectRoot)
  {
    if (begin == end)
    {
      return nullptr;
    }

    Index root = selectRoot(begin, end);

    return std::make_unique<BstNode>(BstNode{
        keys[root],
        buildTree(keys, begin, root, selectRoot),
        buildTree(keys, root + 1, end, selectRoot)});
  }

  Cost weightedSearchCost(const BstNode *node, Cost visits)
  {
    if (node == nullptr)
    {
      return 0;
    }

    return node->entry.frequency * visits +
           weightedSearchCost(node->left.get(), visits + 1) +
           weightedSearchCost(node->right.get(), visits + 1);
  }

  double expectedSearchCost(Cost cost, Cost totalFrequency)
  {
    return totalFrequency == 0 ? 0.0 : static_cast<double>(cost) / totalFrequency;
  }
}

BstResult buildOptimalBst(const std::vector<SearchKey> &keys)
{
  const std::vector<Cost> sums = frequencySums(keys);
  const Index size = keys.size();

  // save the best cost and root for each range [begin, end)
  std::vector<std::vector<Cost>> costs(size + 1, std::vector<Cost>(size + 1, 0));
  std::vector<std::vector<Index>> roots(size + 1, std::vector<Index>(size + 1, 0));

  // solve shorter ranges before trying roots for longer ranges
  for (Index length = 1; length <= size; length++)
  {
    for (Index begin = 0; begin <= size - length; begin++)
    {
      const Index end = begin + length;
      const Cost frequency = sums[end] - sums[begin];
      Cost best = std::numeric_limits<Cost>::max();

      for (Index root = begin; root < end; root++)
      {
        // add one visit for every search that reaches this range
        const Cost candidate = frequency + costs[begin][root] + costs[root + 1][end];
        if (candidate < best)
        {
          best = candidate;
          roots[begin][end] = root;
        }
      }

      costs[begin][end] = best;
    }
  }

  // follow the saved roots to build the optimal tree
  auto selectRoot = [&roots](Index begin, Index end)
  {
    return roots[begin][end];
  };

  const Cost cost = costs[0][size];
  return {buildTree(keys, 0, size, selectRoot), cost, expectedSearchCost(cost, sums.back())};
}

BstResult buildBalancedBst(const std::vector<SearchKey> &keys)
{
  const std::vector<Cost> sums = frequencySums(keys);


  // split each range at its median
  auto selectRoot = [](Index begin, Index end)
  {
    return begin + (end - begin) / 2;
  };

  std::unique_ptr<BstNode> tree = buildTree(keys, 0, keys.size(), selectRoot);
  const Cost cost = weightedSearchCost(tree.get(), 1);
  return {std::move(tree), cost, expectedSearchCost(cost, sums.back())};
}
