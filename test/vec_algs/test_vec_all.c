#include "inc/vec/vec_algs.h"
#include "test/testing_utility.h"

INIT_TEST_FILE()

bool all_pass(const void* element, const void* data) {
    (void) element;
    (void) data;
    return true;
}

TEST(test_givenEmptyVec_thenReturnsTrue) {
    vec_t vec;
    vec_init(&vec, 0, sizeof(int));

    ASSERT_TRUE(vec_all(&vec, all_pass, NULL), "should return true for empty vec");

    return 0;
}

TEST(test_givenVec_whenOneFails_thenReturnsFalse) {
    vec_t vec;
    vec_init(&vec, 0, sizeof(int));
    int helper = 0;
    for (int i = 0; i < 10; i++) {
        vec_push_back(&vec, &helper);
    }
    helper = 10;
    vec_push_back(&vec, &helper);

    int data = 0;

    ASSERT_FALSE(vec_all(&vec, vec_condition_equals_32, &data), "should return false when one element fails");

    return 0;
}

TEST(test_givenVec_whenAllPass_thenReturnsTrue) {
    vec_t vec;
    vec_init(&vec, 0, sizeof(int));
    int helper = 0;
    for (int i = 0; i < 10; i++) {
        vec_push_back(&vec, &helper);
    }

    int data = 0;

    ASSERT_TRUE(vec_all(&vec, vec_condition_equals_32, &data), "should return true when all elements pass");

    return 0;
}

int main(void) {
    REGISTER(test_givenEmptyVec_thenReturnsTrue)
    REGISTER(test_givenVec_whenOneFails_thenReturnsFalse)
    REGISTER(test_givenVec_whenAllPass_thenReturnsTrue)

    RUN_TESTS();
}
