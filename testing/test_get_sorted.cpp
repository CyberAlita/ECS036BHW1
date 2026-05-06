#include <cstdlib>
#include "gtest/gtest.h"
#include "sorting.h"
#include "test_helpers.h"
#include "rapidcheck/gtest.h"
TEST(GetSortedTests, SimpleSortSortedArray) {
    /*
     * Check that we can sort an array that is already sorted.
     * Don't forget to free any memory that was dynamically allocated as part of your test.
     */

    int testArray[3] = {1, 2, 3};
    int* sortedArray = get_sorted(testArray, 3);

    for (int i = 0; i < 3; i++) {
        EXPECT_EQ(testArray[i], sortedArray[i]);
    }
    delete[] sortedArray;
    sortedArray = nullptr;
}


TEST(GetSortedTests, SimpleSortReverseSortedArray) {
    /*
     * Check that we can sort an array that is reverse sorted order.
     * Don't forget to free any memory that was dynamically allocated as part of your test.
     */

    int testArray[3] = {3, 2, 1};
    int* sortArray = get_sorted(testArray, 3);
    int sortedArray[3] = {1, 2, 3};

    for (int i = 0; i < 3; i++) {
        EXPECT_EQ(sortArray[i], sortedArray[i]);
    }

    delete[] sortArray;
    sortArray = nullptr;
}

TEST(GetSortedTests, SimpleSortAverageArray) {
    /*
     * Check that we can sort an array where the elements in it are in random order.
     * Don't forget to free any memory that was dynamically allocated as part of your test.
     */

    int testArray[3] = {2, 3, 1};
    int* sortArray = get_sorted(testArray, 3);
    int sortedArray[3] = {1, 2, 3};

    for (int i = 0; i < 3; i++) {
        EXPECT_EQ(sortArray[i], sortedArray[i]);
    }

    delete[] sortArray;
    sortArray = nullptr;

}

TEST(GetSortedTests, SimpleSortArrayWithDuplicates) {
    /*
     * Check that we can sort an array where there are duplicate elements in it.
     * Don't forget to free any memory that was dynamically allocated as part of your test.
     */

    int testArray[3] = {2, 2, 1};
    int* sortArray = get_sorted(testArray, 3);
    int sortedArray[3] = {1, 2, 2};

    for (int i = 0; i < 3; i++) {
        EXPECT_EQ(sortArray[i], sortedArray[i]);
    }

    delete[] sortArray;
    sortArray = nullptr;

}

TEST(GetSortedTests, SimpleOriginalDoesNotChange) {
    /*
     * Check that the original array was not modified.
     * Don't forget to free any memory that was dynamically allocated as part of your test.
     */
    int testArray[3] = {2, 3, 1};
    int* sortArray = get_sorted(testArray, 3);

    for (int i = 0; i < 3; i++) {
        EXPECT_EQ(testArray[i], testArray[i]);
    }

    delete[] sortArray;
    sortArray = nullptr;

}

TEST(GetSortedTests, SimpleCopyWasMade) {
    /*
     * Check that the sorted array is copy of the original array in sorted order.
     * (ar and copy point to different locations in memory and no parts of the two arrays overlap)
     * Don't forget to free any memory that was dynamically allocated as part of your test.
     */

    int testArray[3] = {2, 3, 1};
    int* sortArray = get_sorted(testArray, 3);
    int sortedArray[3] = {1, 2, 3};

    for (int i = 0; i < 3; i++) {
        EXPECT_EQ(sortArray[i], sortedArray[i]);
        EXPECT_NE(&sortArray[i], &sortedArray[i]);

    }

    delete[] sortArray;
    sortArray = nullptr;
}


RC_GTEST_PROP(GetSortedTests,
              PropertyAfterSortingValuesAreInAscendingOrder,
              ( std::vector<int> values)
) {
    /* Check that after sorting an array, the values are in ascending order
     * Don't forget to free any memory that was dynamically allocated as part of this test
     */
    int* sorted = get_sorted(values.data(), values.size());

    for (size_t i = 0; i + 1 < values.size(); i++) {
        RC_ASSERT(sorted[i] <= sorted[i+1]);
    }
    delete[] sorted;
    sorted = nullptr;
}

RC_GTEST_PROP(GetSortedTests,
              PropertyOriginalDoesNotChange,
              (const std::vector<int>&values)
) {
    /*
     * Check that the original array was not modified.
     * Don't forget to free any memory that was dynamically allocated as part of your test.
     */
    std::vector<int> original = values;
    int* sorted = get_sorted(original.data(), original.size());

    for (size_t i = 0; i < values.size(); i++) {
        RC_ASSERT(values[i] == original[i]);
    }
    delete[] sorted;
    sorted = nullptr;
}

RC_GTEST_PROP(GetSortedTests,
              PropertyCopyWasMade,
              (const std::vector<int>&values)
) {
    /*
     * Check that the sorted array is copy of the original array in sorted order.
     * (ar and copy point to different locations in memory and no parts of the two arrays overlap)
     * Don't forget to free any memory that was dynamically allocated as part of your test.
     */

    std::vector<int> original = values;
    int* sorted = get_sorted(original.data(), original.size());

    for (size_t i = 1; i < values.size(); i++) {
        RC_ASSERT(sorted[i - 1] <= sorted[i]);
    }
    RC_ASSERT(sorted != values.data());

    delete[] sorted;
    sorted = nullptr;
}











