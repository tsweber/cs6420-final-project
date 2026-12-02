#include <catch2/catch_all.hpp>
#include <limits>
#include <stdexcept>
#include <vector>
#include "alg_obst.h"

TEST_CASE("A single key takes one visit", "[tag1]")
{
    for (auto build : {buildOptimalBst, buildBalancedBst})
    {
        const BstResult result = build({{-5, 17}});

        REQUIRE(result.root);
        CHECK(result.root->entry.key == -5);
        CHECK(result.root->left == nullptr);
        CHECK(result.root->right == nullptr);
        CHECK(result.weightedCost == 17);
        CHECK(result.expectedCost == 1.0);
    }
}

TEST_CASE("Uniform frequencies give both trees the same expected cost", "[tag1]")
{
    const std::vector<SearchKey> keys = {
        {1, 10}, {2, 10}, {3, 10}, {4, 10}, {5, 10}, {6, 10}, {7, 10}
    };

    const BstResult optimal = buildOptimalBst(keys);
    const BstResult balanced = buildBalancedBst(keys);

    REQUIRE(optimal.root);
    CHECK(optimal.root->entry.key == 4);
    CHECK(optimal.weightedCost == 170);
    CHECK(optimal.expectedCost == Catch::Approx(17.0 / 7.0));
    CHECK(balanced.weightedCost == optimal.weightedCost);
    CHECK(balanced.expectedCost == optimal.expectedCost);
}

TEST_CASE("A frequent edge key moves above the median", "[tag1]")
{
    const std::vector<SearchKey> keys = {{1, 90}, {2, 5}, {3, 5}};
    const BstResult optimal = buildOptimalBst(keys);
    const BstResult balanced = buildBalancedBst(keys);

    REQUIRE(optimal.root);
    REQUIRE(balanced.root);
    CHECK(optimal.root->entry.key == 1);
    CHECK(balanced.root->entry.key == 2);
    CHECK(optimal.weightedCost == 115);
    CHECK(balanced.weightedCost == 195);
    CHECK(optimal.expectedCost == Catch::Approx(1.15));
    CHECK(balanced.expectedCost == Catch::Approx(1.95));
}

TEST_CASE("A frequent median key already has the lowest possible depth", "[tag1]")
{
    const std::vector<SearchKey> keys = {{1, 5}, {2, 90}, {3, 5}};
    const BstResult optimal = buildOptimalBst(keys);
    const BstResult balanced = buildBalancedBst(keys);

    REQUIRE(optimal.root);
    CHECK(optimal.root->entry.key == 2);
    CHECK(optimal.expectedCost == Catch::Approx(1.1));
    CHECK(optimal.expectedCost == balanced.expectedCost);
}

TEST_CASE("Zero-frequency keys remain in both trees", "[tag1]")
{
    const std::vector<SearchKey> keys = {{1, 0}, {2, 12}, {3, 0}};

    for (auto build : {buildOptimalBst, buildBalancedBst})
    {
        const BstResult result = build(keys);

        REQUIRE(result.root);
        REQUIRE(result.root->left);
        REQUIRE(result.root->right);
        CHECK(result.root->entry.key == 2);
        CHECK(result.root->left->entry.key == 1);
        CHECK(result.root->right->entry.key == 3);
        CHECK(result.weightedCost == 12);
        CHECK(result.expectedCost == 1.0);
    }
}

TEST_CASE("An all-zero workload has zero cost", "[tag1]")
{
    for (auto build : {buildOptimalBst, buildBalancedBst})
    {
        const BstResult result = build({{1, 0}, {2, 0}, {3, 0}});

        CHECK(result.root);
        CHECK(result.weightedCost == 0);
        CHECK(result.expectedCost == 0.0);
    }
}

TEST_CASE("The optimal root can differ from the most searched key", "[tag1]")
{
    const std::vector<SearchKey> keys = {{1, 5}, {2, 4}, {3, 3}, {4, 2}};
    const BstResult optimal = buildOptimalBst(keys);
    const BstResult balanced = buildBalancedBst(keys);

    // the optimal tree puts key 2 at the root and key 4 three visits away
    REQUIRE(optimal.root);
    REQUIRE(optimal.root->left);
    REQUIRE(optimal.root->right);
    REQUIRE(optimal.root->right->right);
    CHECK(optimal.root->entry.key == 2);
    CHECK(optimal.root->left->entry.key == 1);
    CHECK(optimal.root->right->entry.key == 3);
    CHECK(optimal.root->right->right->entry.key == 4);
    CHECK(optimal.weightedCost == 4 + 2 * 5 + 2 * 3 + 3 * 2);
    CHECK(optimal.expectedCost == Catch::Approx(26.0 / 14.0));
    CHECK(balanced.weightedCost == 30);
}