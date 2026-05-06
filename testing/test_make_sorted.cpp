#include <cstdlib>
#include <vector>
#include "gtest/gtest.h"
#include "sorting.h"
#include "rapidcheck/gtest.h"
#include "test_helpers.h"

TEST(MakeSortedTests, SimpleSortSortedArray) {
    /*
     * Check that we can sort an array that is already sorted.
     * Don't forget to free any memory that was dynamically allocated as part of your test.
     */
    int testArray[3] = {2, 1, 3};
    make_sorted(testArray, 3);

    for (int i = 0; i < 3 -1; i++) {
        EXPECT_LE(testArray[i], testArray[i+1]);
    }
}

TEST(MakeSortedTests, SimpleSortReverseSortedArray) {
    /*
     * Check that we can sort an array that is reverse sorted order.
     * Don't forget to free any memory that was dynamically allocated as part of your test.
     */
    int testArray[3] = {3, 2, 1};
    int sortedArray[3] = {1, 2, 3};
    make_sorted(testArray, 3);

    for (int i = 0; i < 3; i++) {
        EXPECT_EQ(testArray[i], sortedArray[i]);
    }
}


TEST(MakeSortedTests, SimpleSortAverageArray) {
    /*
     * Check that we can sort an array where the elements in it are in random order.
     * Don't forget to free any memory that was dynamically allocated as part of your test.
     */
    int testArray[3] = {2, 3, 1};
    int sortedArray[3] = {1, 2, 3};
    make_sorted(testArray, 3);

    for (int i = 0; i < 3; i++) {
        EXPECT_EQ(testArray[i], sortedArray[i]);
    }

}

TEST(MakeSortedTests, SimpleSortArrayWithDuplicates) {
    /*
     * Check that we can sort an array where there are duplicate elements in it.
     * Don't forget to free any memory that was dynamically allocated as part of your test.
     */

    int testArray[3] = {2, 1, 2};
    int sortedArray[3] = {1, 2, 2};
    make_sorted(testArray, 3);

    for (int i = 0; i < 3; i++) {
        EXPECT_EQ(testArray[i], sortedArray[i]);
    }

}

RC_GTEST_PROP(MakeSortedTests,
              PropertyAfterSortingValuesAreInAscendingOrder,
              ( std::vector<int> values)
) {
    /* Test that after sorting an array, the values are in ascending order
     * Don't forget to free any memory that was dynamically allocated as part of your test.
     */
    int* sorted = get_sorted(values.data(), values.size());

    for (size_t i = 0; i + 1 < values.size(); i++) {
        RC_ASSERT(sorted[i] <= sorted[i+1]);
    }
}
