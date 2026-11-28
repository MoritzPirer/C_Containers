
#include "test/testing_utility.h"
#include "inc/vec/vec_algs.h"

INIT_TEST_FILE()

TEST(test_givenNullVec_thenErrorIsReturned) {
    size_t data = 0;

    vec_status_t result = vec_filter(NULL, vec_condition_equals_u64, NULL, &data);
    ASSERT_EQUAL(VEC_ERROR_NULL, result, "filter should abort for null input")

    vec_t a;
    vec_init(&a, 0, sizeof(size_t));
    result = vec_filter(&a, vec_condition_equals_u64, NULL, &data);
    ASSERT_EQUAL(VEC_ERROR_NULL, result, "filter should abort for null input")

    vec_destroy(&a);

    vec_t b;
    result = vec_filter(NULL, vec_condition_equals_u64, &b, &data);
    ASSERT_EQUAL(VEC_ERROR_NULL, result, "filter should abort for null input")

    return 0;
}

TEST(test_givenEmptyVec_thenResultIsEmpty) {
    vec_t vec;
    vec_init(&vec, 0, sizeof(int));

    int data = 0;
    
    vec_t filtered;
    vec_status_t result = vec_filter(&vec, vec_condition_equals_32, &filtered, &data);


    ASSERT_EQUAL(VEC_OK, result, "filter should work")
    ASSERT_EQUAL(0UL, vec_size(&filtered), "result should be empty")

    return 0;
}

TEST(test_givenVec_filterIsCorrect) {
    vec_t vec;
    vec_init(&vec, 0, sizeof(int));

    for (int i = 0; i < 10; i++) {
        vec_push_back(&vec, &i);
    }

    int data = 5;
    vec_t filtered;
    vec_status_t result = vec_filter(&vec, vec_condition_equals_32, &filtered, &data);

    ASSERT_EQUAL(VEC_OK, result, "filter should work")
    ASSERT_EQUAL(1, vec_size(&filtered), "result should contain only one element")

    return 0;
}

int main(void) {
    REGISTER(test_givenNullVec_thenErrorIsReturned)
    REGISTER(test_givenEmptyVec_thenResultIsEmpty)
    REGISTER(test_givenVec_filterIsCorrect)

    RUN_TESTS()
}
