#include <vector>
#include <algorithm>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "rapidcheck/gtest.h"
#include "sorting.h"

TEST(MinIndexOfArrayTests, SimpleMinIndexAtFrontOfArray) {
    /*
     * See if we can find the index of the minimum value when it is at the front of the array
     */
    const int testArray[3] = {1, 2, 3};
    const int index = min_index_of_array(testArray, 3);

    EXPECT_EQ(0, index);
}

TEST(MinIndexOfArrayTests, SimpleMinIndexAtEndOfArray) {
    /*
     * See if we can find the index of the minimum value when it is at the end of the array
     */
    const int testArray[3] = {3, 2, 1};
    const int index = min_index_of_array(testArray, 3);

    EXPECT_EQ(2, index);
}

TEST(MinIndexOfArrayTests, SimpleMinIndexAtMiddleOfArray) {
    /*
     * See if we can find the index of the minimum value when it is somewhere
     * in the "middle" of the array.
     */
    const int testArray[3] = {2, 1, 3};
    const int index = min_index_of_array(testArray, 3);

    EXPECT_EQ(1, index);
}

TEST(MinIndexOfArrayTests, SimpleDuplicateMinimums) {
    /*
     * See if we return the index of the first minimum in the array
     * When there are multiple values that are the minimum.
     */
    const int testArray[3] = {1, 2, 1};
    const int index = min_index_of_array(testArray, 3);

    EXPECT_EQ(0, index);
}

TEST(MinIndexOfArrayTests, SimpleArrayDoesNotChange) {
    /*
     * Check that finding the minimum of the array did not change the contents of the array.
     */
    const int originalArray[3] = {1, 2, 3};
    const int testArray[3] = {1, 2, 3};
    const int index = min_index_of_array(testArray, 3);
    if (index == -1) {}
    for (int i = 0; i < 3; i++) {
        EXPECT_EQ(originalArray[i], testArray[i]);
    }
}


RC_GTEST_PROP(MinIndexOfArrayTests,
              PropertyFindMinIndex,
              ()) {
    /* Check that the value at the location of the minimum index
     * is not larger than any of the other values in the array
     */
    auto testArray = *rc::gen::nonEmpty<std::vector<int>>();

    const int index = min_index_of_array(testArray.data(), testArray.size());

    for (size_t i = 0; i < testArray.size(); i++) {
        RC_ASSERT(testArray[index] <= testArray[i]);
    }
 }

RC_GTEST_PROP(MinIndexOfArrayTests,
              PropertyArrayDoesNotChange,
              ()) {
    /*
     * Check that finding the minimum of the array did not change the contents of the array.
     */
    auto testArray = *rc::gen::nonEmpty<std::vector<int>>();
    std::vector<int> original = testArray;

    const int index = min_index_of_array(testArray.data(), testArray.size());
    if (index == -1) {}

    for (size_t i = 0; i < testArray.size(); i++) {
        RC_ASSERT(original[i] == testArray[i]);
    }

}
