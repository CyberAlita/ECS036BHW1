#include <cstdlib>
#include <vector>
#include <algorithm>
#include "test_helpers.h"
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "sorting.h"
#include "rapidcheck/gtest.h"


TEST(SwapTests, SimpleSwapTwoValues) {
    /*
     * Swap two values and see if the swap was successful.
     */
    int one = 1;
    int two = 2;
    swap(&one, &two);
    EXPECT_EQ(one, 2);
    EXPECT_EQ(two, 1);
}

TEST(SwapTests, SimpleSwapValuesInArray) {
    /*
     * Swap a few values in an array.
     * Check that the ones that swapped did swap and the ones that didn't swap
     * are still at the same locations
     */

    int* arr = new int[3]{1,2,3};
    int* swapped = new int[3]{2,1,3};

    swap(&arr[0], &arr[1]);
    for (int i = 0; i < 3; i++) {
        EXPECT_EQ(arr[i], swapped[i]);
    }

    delete[] arr;
    delete[] swapped;
    arr = nullptr;
    swapped = nullptr;
}

RC_GTEST_PROP(SwapTests,
              PropertySwapTwoValues,
              (int a_start, int b_start)
) {
    /*
     * Swap two values and see if the swap was successful.
     */

    int a = a_start;
    int b = b_start;
    swap(&a, &b);
    RC_ASSERT(a == b_start);
    RC_ASSERT(b == a_start);

}


RC_GTEST_PROP(SwapTests,
              PropertySwapValuesInArray,
              (const std::vector<int>& values)
) {
    /*
     * Swap two values in an array. See that they swapped and the others did not
     */
    size_t size = 2;
    RC_PRE(values.size() >= size);
    std::vector<int> swapped = values;

    swap(&swapped[0], &swapped[1]);
    RC_ASSERT(values[0] == swapped[1]);
    RC_ASSERT(values[1] == swapped[0]);
    for (size_t i = 2; i < values.size(); i++) {
        RC_ASSERT(values[i] == swapped[i]);
    }

}
