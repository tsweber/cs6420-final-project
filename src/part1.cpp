#include <iomanip>
#include <iostream>
#include <string_view>
#include <vector>
#include "alg_obst.h"

namespace
{
  constexpr int keyCount = 15;

  std::vector<SearchKey> uniformKeys(int frequency)
  {
    std::vector<SearchKey> keys;

    for (int key = 1; key <= keyCount; key++)
    {
      keys.push_back({key, frequency});
    }

    return keys;
  }

  std::vector<SearchKey> hotKeyWorkload(int hotKey, int hotFrequency, int otherFrequency)
  {
    std::vector<SearchKey> keys = uniformKeys(otherFrequency);
    keys[hotKey - 1].frequency = hotFrequency;
    return keys;
  }

  void printComparison(std::string_view label, const std::vector<SearchKey> &keys)
  {
    const BstResult optimal = buildOptimalBst(keys);
    const BstResult balanced = buildBalancedBst(keys);
    const double reduction =
        100.0 * (balanced.expectedCost - optimal.expectedCost) / balanced.expectedCost;

    std::cout << std::left << std::setw(22) << label
              << std::right << std::setw(10) << optimal.root->entry.key
              << std::setw(10) << optimal.expectedCost
              << std::setw(10) << balanced.expectedCost
              << std::setw(11) << reduction << "%\n";
  }
}

int main()
{
  const int middleKey = (keyCount + 1) / 2;

  // assign frequencies from highest at the smallest key to lowest at the largest
  std::vector<SearchKey> descending = uniformKeys(0);
  for (SearchKey &entry : descending)
  {
    entry.frequency = keyCount + 1 - entry.key;
  }

  std::cout << "Expected nodes visited per successful search (keys 1 through "
            << keyCount << ")\n"
            << "The balanced BST uses median splits and has root " << middleKey << ".\n"
            << "In each hot-key workload, the remaining searches are spread evenly.\n\n"
            << std::left << std::setw(22) << "Frequency distribution"
            << std::right << std::setw(10) << "OBST root"
            << std::setw(10) << "OBST"
            << std::setw(10) << "Balanced"
            << std::setw(12) << "Reduction" << '\n'
            << std::fixed << std::setprecision(3);

  // compare the same search frequencies on both trees
  printComparison("Uniform", uniformKeys(1));
  printComparison("Descending (15 to 1)", descending);

  // put the most searched key at the balanced root or at the edge
  printComparison("50% on key 8 (root)", hotKeyWorkload(middleKey, 700, 50));
  printComparison("50% on key 1 (edge)", hotKeyWorkload(1, 700, 50));
  printComparison("90% on key 8 (root)", hotKeyWorkload(middleKey, 1260, 10));
  printComparison("90% on key 1 (edge)", hotKeyWorkload(1, 1260, 10));

  return 0;
}
