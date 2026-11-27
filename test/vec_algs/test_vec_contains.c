#include "inc/vec/vec_algs.h"
#include "test/testing_utility.h"

INIT_TEST_FILE()

TEST(test_givenEmptyVec_thenTargetIsNotFound) {
    vec_t vec;
    vec_init(&vec, 0, sizeof(size_t));

    size_t data = 0;

    ASSERT_FALSE(vec_contains(&vec, vec_natural_condition_u64, &data), "target should not be contained") 

    return 0;
}

TEST(test_givenVecWithoutTarget_thenTargetIsNotFound) {
    vec_t vec;
    vec_init(&vec, 0, sizeof(size_t));

    size_t data = 100;

    for (size_t i = 0; i < 10; i++) {
        vec_push_back(&vec, &i);
    }

    ASSERT_FALSE(vec_contains(&vec, vec_natural_condition_u64, &data), "target should not be contained") 

    return 0;
}

TEST(test_givenVecWithTarget_thenTargetIsFound) {
    vec_t vec;
    vec_init(&vec, 0, sizeof(size_t));

    for (size_t i = 0; i < 10; i++) {
        vec_push_back(&vec, &i);
    }

    size_t data = 5;

    ASSERT_TRUE(vec_contains(&vec, vec_natural_condition_u64, &data), "target should not be contained") 

    return 0;
}

TEST(test_givenMultipleTargets_thenContainsIsTrue) {
    vec_t vec;
    vec_init(&vec, 0, sizeof(size_t));

    for (size_t i = 0; i < 10; i++) {
        vec_push_back(&vec, &i);
    }

    size_t data = 5;
    vec_push_back(&vec, &data);

    ASSERT_TRUE(vec_contains(&vec, vec_natural_condition_u64, &data), "target should not be contained") 

    return 0;
}

int main(void) {
    REGISTER(test_givenEmptyVec_thenTargetIsNotFound)
    REGISTER(test_givenVecWithoutTarget_thenTargetIsNotFound)
    REGISTER(test_givenVecWithTarget_thenTargetIsFound)
    REGISTER(test_givenMultipleTargets_thenContainsIsTrue)
    RUN_TESTS()
}
