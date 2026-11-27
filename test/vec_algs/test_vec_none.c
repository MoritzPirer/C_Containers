#include "inc/vec/vec_algs.h"
#include "test/testing_utility.h"

INIT_TEST_FILE()

bool none_pass(const void* element, const void* data) {
    (void) element;
    (void) data;
    return false;
}

TEST(test_givenEmptyVec_thenReturnsFalse) {
    vec_t vec;
    vec_init(&vec, 0, sizeof(int));

    ASSERT_TRUE(vec_none(&vec, none_pass, NULL), "should return true for empty vec");

    return 0;
}

TEST(test_givenVec_whenOnePasses_thenReturnsFalse) {
    vec_t vec;
    vec_init(&vec, 0, sizeof(int));
    for (int i = 0; i < 10; i++) {
        vec_push_back(&vec, &i);
    }

    int data = 1;

    ASSERT_FALSE(vec_none(&vec, vec_condition_equals_32, &data), "should return false when an element returns true");

    return 0;
}

TEST(test_givenVec_whenNonePass_thenReturnsTrue) {
    vec_t vec;
    vec_init(&vec, 0, sizeof(int));
    for (int i = 0; i < 10; i++) {
        vec_push_back(&vec, &i);
    }

    ASSERT_TRUE(vec_none(&vec, none_pass, NULL), "should return true when no element returns true");

    return 0;
}

int main(void) {
    REGISTER(test_givenEmptyVec_thenReturnsFalse)
    REGISTER(test_givenVec_whenOnePasses_thenReturnsFalse)
    REGISTER(test_givenVec_whenNonePass_thenReturnsTrue)

    RUN_TESTS();
}
