#include <cstdlib>
#include <vector>
#include <algorithm>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "sorting.h"
#include "test_helpers.h"
#include "rapidcheck/gtest.h"

TEST(CopyArrayTests, SimpleValuesAreSame) {
    /*
     * Check that the values in the copy are the same as the values in the original array.
     * Don't forget to free any memory that was dynamically allocated as part of your test.
     */
    int testArray[3] = {1, 2, 3};
    int* copiedArray = copy_array(testArray, 3);

    for (int i = 0; i < 3; i++) {
        EXPECT_EQ(testArray[i], copiedArray[i]);
    }
    delete[] copiedArray;
    copiedArray = nullptr;
}

TEST(CopyArrayTests, SimpleOriginalDoesNotChange) {
    /*
     * Check that the values in the original array did not change.
     * Don't forget to free any memory that was dynamically allocated as part of your test.
     */
    int testArray[3] = {1, 2, 3};
    int* copiedArray = copy_array(testArray, 3);
    for (int i = 0; i < 3; i++) {
        EXPECT_EQ(testArray[i], testArray[i]);
    }
    delete[] copiedArray;
    copiedArray = nullptr;
}

TEST(CopyArrayTests, SimpleCopyWasMade) {
    /*
     * Check that a copy was actually made
     * (ar and copy point to different locations in memory and no parts of the two arrays overlap)
     * Don't forget to free any memory that was dynamically allocated as part of your test.
     */
    int testArray[3] = {1, 2, 3};
    int *copiedArray = copy_array(testArray, 3);
    EXPECT_EQ(*testArray, *copiedArray);

    delete[] copiedArray;
    copiedArray = nullptr;
}


RC_GTEST_PROP(CopyArrayTests,
              PropertyValuesAreSame,
              (const std::vector<int>& values)
) {

    /*
     * Check that the values in the copy are the same as the values in the original array.
     * Don't forget to free any memory that was dynamically allocated as part of your test.
     */

    int *copied = copy_array(values.data(), values.size());
    for (size_t i = 0; i < values.size(); i++) {
        RC_ASSERT(values[i] == copied[i]);
    }

    delete[] copied;
    copied = nullptr;
}

RC_GTEST_PROP(CopyArrayTests,
              PropertyOriginalDoesNotChange,
              (const std::vector<int>&values)
) {
    /*
     * Check that the  values in the original array did not change.
     * Don't forget to free any memory that was dynamically allocated as part of your test.
     */

    std::vector<int> original = values;
    int *copied = copy_array(original.data(), original.size());

    for (size_t i = 0; i < original.size(); i++) {
        RC_ASSERT(original[i] == values[i]);
    }
    delete[] copied;
    copied = nullptr;
}

RC_GTEST_PROP(CopyArrayTests,
              PropertyCopyWasMade,
              (const std::vector<int>&values)
) {
    /*
  * Check that a copy was actually made
  * (ar and copy point to different locations in memory and no parts of the two arrays overlap)
  * Don't forget to free any memory that was dynamically allocated as part of your test.
  */

    RC_PRE(!values.empty());
    std::vector<int> original = values;
    int *copied = copy_array(original.data(), original.size());

    RC_ASSERT(&original[0] != &copied[0]);

    delete[] copied;
    copied = nullptr;
}



