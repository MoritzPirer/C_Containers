#include "inc/vec/vec.h"
#include "test/testing_utility.h"

INIT_TEST_FILE()

TEST(test_givenNullVec_thenSwapFails) {
    vec_t vec;
    vec_init(&vec, 0, sizeof(int));

    vec_status_t result = vec_swap(NULL, NULL);
    ASSERT_EQUAL(VEC_ERROR_NULL, result, "Swap should return an error if it was given a NULL vec")
    result = vec_swap(&vec, NULL);
    ASSERT_EQUAL(VEC_ERROR_NULL, result, "Swap should return an error if it was given a NULL vec")
    result = vec_swap(NULL, &vec);
    ASSERT_EQUAL(VEC_ERROR_NULL, result, "Swap should return an error if it was given a NULL vec")

    return 0;
}

TEST(test_givenTwoVecs_whenSwapped_thenValuesAreSwapped) {
    vec_t a, b;
    vec_init(&a, 0, sizeof(int));
    vec_init(&b, 0, sizeof(int));

    int value = 1;
    vec_push_back(&a, &value);
    value = 2;
    vec_push_back(&b, &value);

    vec_status_t result = vec_swap(&a, &b);

    ASSERT_EQUAL(VEC_OK, result, "swapping vecs should work")
    vec_get(&a, 0, &value);
    ASSERT_EQUAL(2, value, "a should now hold b's values")

    vec_get(&b, 0, &value);
    ASSERT_EQUAL(1, value, "b should now hold a's values")

    return 0;
}

TEST(test_givenVec_thenSwapWithSelfDoesNotCrash) {
    vec_t a;
    vec_init(&a, 0, sizeof(int));

    int value = 1;
    vec_push_back(&a, &value);

    vec_status_t result = vec_swap(&a, &a);

    ASSERT_EQUAL(VEC_OK, result, "self-swapping should work")
    vec_get(&a, 0, &value);
    ASSERT_EQUAL(1, value, "a should still have its values")

    return 0;
}

int main(void) {
    REGISTER(test_givenNullVec_thenSwapFails)
    REGISTER(test_givenTwoVecs_whenSwapped_thenValuesAreSwapped)
    REGISTER(test_givenVec_thenSwapWithSelfDoesNotCrash)

    SKIP_RUN_TESTS()
}
