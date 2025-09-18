#include <gtest/gtest.h>
#include "own_vector.hpp"

TEST(VectorTest, PushBackIncreasesSizeAndStoresValue) {
    Vector<int> vec;
    vec.push_back(10);
    vec.push_back(20);
    EXPECT_EQ(vec.size(), 2);
    EXPECT_EQ(vec[0], 10);
    EXPECT_EQ(vec[1], 20);
}

TEST(VectorTest, PopBackReducesSize) {
    Vector<int> vec;
    vec.push_back(5);
    vec.push_back(15);
    vec.pop_back();
    EXPECT_EQ(vec.size(), 1);
    EXPECT_EQ(vec[0], 5);
}

TEST(VectorTest, InsertAddsElementAtPosition) {
    Vector<int> vec;
    vec.push_back(1);
    vec.push_back(3);
    vec.insert(vec.begin(), 2);
    EXPECT_EQ(vec.size(), 3);
    EXPECT_EQ(vec[0], 1);
    EXPECT_EQ(vec[1], 2);
    EXPECT_EQ(vec[2], 3);
}


TEST(VectorTest, EraseRemovesElementAtPosition) {
    Vector<int> vec;
    vec.push_back(1);
    vec.push_back(2);
    vec.push_back(3);
    vec.erase(vec.begin() + 1);
    EXPECT_EQ(vec.size(), 2);
    EXPECT_EQ(vec[0], 1);
    EXPECT_EQ(vec[1], 3);
}

TEST(VectorTest, ClearRemovesAllElements) {
    Vector<int> vec;
    vec.push_back(7);
    vec.push_back(8);
    vec.clear();
    EXPECT_EQ(vec.size(), 0);
}

TEST(VectorTest, SwapExchangesContents) {
    Vector<int> v1, v2;
    v1.push_back(1);
    v1.push_back(2);
    v2.push_back(3);
    v1.swap(v2);
    EXPECT_EQ(v1.size(), 1);
    EXPECT_EQ(v1[0], 3);
    EXPECT_EQ(v2.size(), 2);
    EXPECT_EQ(v2[0], 1);
    EXPECT_EQ(v2[1], 2);
}

TEST(VectorTest, CopyConstructorCreatesDeepCopy) {
    Vector<int> v1;
    v1.push_back(42);
    Vector<int> v2 = v1;
    EXPECT_EQ(v2.size(), 1);
    EXPECT_EQ(v2[0], 42);
    v1[0] = 99;
    EXPECT_EQ(v2[0], 42);
}

TEST(VectorTest, AssignmentOperatorPerformsDeepCopy) {
    Vector<int> v1, v2;
    v1.push_back(1);
    v1.push_back(2);
    v2 = v1;
    EXPECT_EQ(v2.size(), 2);
    EXPECT_EQ(v2[0], 1);
    EXPECT_EQ(v2[1], 2);
    v1[0] = 100;
    EXPECT_EQ(v2[0], 1);
}

TEST(VectorTest, ReserveIncreasesCapacity) {
    Vector<int> vec;
    vec.reserve(10);
    EXPECT_GE(vec.capacity(), 10);
}

TEST(VectorTest, ShrinkToFitReducesCapacityToSize) {
    Vector<int> vec;
    for (int i = 0; i < 5; ++i) vec.push_back(i);
    vec.reserve(20);
    vec.shrink_to_fit();
    EXPECT_EQ(vec.capacity(), vec.size());
}

TEST(VectorTest, IteratorFunctionality) {
    Vector<int> vec;
    vec.push_back(1);
    vec.push_back(2);
    vec.push_back(3);
    auto it = vec.begin();
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
    it++;
    EXPECT_EQ(*it, 3);
    --it;
    EXPECT_EQ(*it, 2);
    it--;
    EXPECT_EQ(*it, 1);
}
