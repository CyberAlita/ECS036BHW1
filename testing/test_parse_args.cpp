#include <cstdlib>
#include <string>
#include "gtest/gtest.h"
#include "formatting.h"
#include "test_helpers.h"
#include "rapidcheck/gtest.h"

auto word_generator() {
    /* Creates a generator for a string made up of
     * characters from [a - z]
     */
    const int wordLength = 5;
    int randomNum;
    std::vector<char> word;
    srand(time(0));

    std::vector<char> alphabet = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z'};
    for (int i = 0; i < wordLength; i++) {
        randomNum = rand() % 26;
        word.push_back(alphabet[randomNum]);
    }
    std::string result{word.begin(), word.end()};
    return result;
}

auto vector_of_ints_to_vector_of_strings(const std::vector<int>& numbers) {
    /* Create a vector of strings from a vector of ints
     */
    std::vector<std::string> result;
    for (int i:numbers) {
        result.push_back(std::to_string(i));
    }
    return result;
}


TEST(ParseArgsTests, SimpleCheckArgumentsParsedSuccessfully) {
    /*
     * Check that you parse the command line arguments correctly.
     * (ar_out and len_out are set to the right values).
     * Don't forget to free any memory that was dynamically allocated as part of your test.'
     */
    std::string program = word_generator();
    const char* input[] = {program.c_str(), "1", "2", "3"};
    int length = 4;
    int* arOut = nullptr;
    int lenOut;
    parse_args(length, input, &arOut, &lenOut);
    EXPECT_EQ(1, arOut[0]);
    EXPECT_EQ(2, arOut[1]);
    EXPECT_EQ(3, arOut[2]);
    delete[] arOut;
    arOut = nullptr;
}

TEST(ParseArgsTests, SimpleCheckParseNoArgs) {
    /*
     * Check that you parse you can successfully parse "no" command line arguments.
     */
    std::string program = word_generator();
    const char* input[] = {program.c_str()};
    int length = 1;
    int* arOut = nullptr;
    int lenOut;
    parse_args(length, input, &arOut, &lenOut);
    EXPECT_EQ(lenOut, 0);
    delete[] arOut;
    arOut = nullptr;
}


RC_GTEST_PROP(ParseArgsTests,
              PropertyCheckArgumentsParsedSuccessfully,
              ()
) {
    /* Check that we can correctly parse the command line
     * arguments when we receive 1 or more arguments.
     * Don't forget to free any memory that was dynamically allocated as part of this test
     */
    std::string program = word_generator();
    const char* input[] = {program.c_str(), "1", "2", "3"};
    int length = 4;
    int* arOut = nullptr;
    int lenOut;
    parse_args(length, input, &arOut, &lenOut);
    RC_ASSERT(1 == arOut[0]);
    RC_ASSERT(2 == arOut[1]);
    RC_ASSERT(3 == arOut[2]);
    delete[] arOut;
    arOut = nullptr;

}

RC_GTEST_PROP(ParseArgsTests,
              PropertyCheckParseNoArgs,
              ()
) {
    /*
     * Check that you parse you can successfully parse "no" command line arguments.
     */

    std::string program = word_generator();
    const char* input[] = {program.c_str()};
    int length = 1;
    int* arOut = nullptr;
    int lenOut;
    parse_args(length, input, &arOut, &lenOut);
    RC_ASSERT(lenOut == 0);
    delete[] arOut;
    arOut = nullptr;
}
