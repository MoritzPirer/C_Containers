#include "inc/vec/vec_algs.h"
#include "test/testing_utility.h"

INIT_TEST_FILE()

TEST(test_givenNullVec_thenFindFirstReturnsError) {
    size_t index;
    vec_status_t result = vec_find_first(NULL, vec_natural_condition_64, &index, NULL); 

    ASSERT_EQUAL(VEC_ERROR_NULL, result, "find first should faile if NULL vec is given")

    return 0;
}

TEST(test_givenNullIndex_thenFindFirstReturnsError) {
    vec_t vec;
    vec_init(&vec, 0, sizeof(size_t));

    vec_status_t result = vec_find_first(&vec, vec_natural_condition_64, NULL, NULL); 

    ASSERT_EQUAL(VEC_ERROR_NULL, result, "find first should faile if NULL index is given")

    return 0;
}

TEST(test_givenEmptyVec_thenTargetIsNotFound) {
    vec_t vec;
    vec_init(&vec, 0, sizeof(size_t));

    size_t index;
    size_t data = 0;

    vec_status_t result = vec_find_first(&vec, vec_natural_condition_64, &index, &data); 

    ASSERT_EQUAL(VEC_NOT_FOUND, result, "target should not be found on empty vec")

    return 0;
}

TEST(test_givenVecWithoutTarget_thenTargetIsNotFound) {
    vec_t vec;
    vec_init(&vec, 0, sizeof(size_t));

    for (size_t i = 0; i < 10; i++) {
        vec_push_back(&vec, &i);
    }

    size_t index;
    size_t data = 100;

    vec_status_t result = vec_find_first(&vec, vec_natural_condition_64, &index, &data); 

    ASSERT_EQUAL(VEC_NOT_FOUND, result, "target should not be found in vec not containing target")

    return 0;
}

TEST(test_givenVecWithTarget_thenTargetIsFound) {
    vec_t vec;
    vec_init(&vec, 0, sizeof(size_t));

    for (size_t i = 0; i < 10; i++) {
        vec_push_back(&vec, &i);
    }

    size_t index;
    size_t data = 5;

    vec_status_t result = vec_find_first(&vec, vec_natural_condition_64, &index, &data); 

    ASSERT_EQUAL(VEC_OK, result, "target should not be found in vec not containing target")
    ASSERT_EQUAL(5, index, "found index should match actual index")

    return 0;
}

TEST(test_givenMultipleTargets_thenFirstTargetIsFound) {
    vec_t vec;
    vec_init(&vec, 0, sizeof(size_t));

    for (size_t i = 0; i < 10; i++) {
        vec_push_back(&vec, &i);
    }

    size_t index = 0;
    size_t data = 5;
    vec_push_back(&vec, &data);

    vec_status_t result = vec_find_first(&vec, vec_natural_condition_64, &index, &data); 

    ASSERT_EQUAL(VEC_OK, result, "target should not be found in vec not containing target")
    ASSERT_EQUAL(5, index, "found index should match first index")

    return 0;
}

int main(void) {
    REGISTER(test_givenNullVec_thenFindFirstReturnsError)
    REGISTER(test_givenNullIndex_thenFindFirstReturnsError)
    REGISTER(test_givenEmptyVec_thenTargetIsNotFound)
    REGISTER(test_givenVecWithoutTarget_thenTargetIsNotFound)
    REGISTER(test_givenVecWithTarget_thenTargetIsFound)
    REGISTER(test_givenMultipleTargets_thenFirstTargetIsFound)
    RUN_TESTS()
}
/*
vec algs:

find last / contains, biniary search:
- combinations of null
- no target
- empty vec
- multiple targets

any:
- null
- empty vec
- exaclty one passes
- all pass

all:
- null
- empty vec
- all but one pass
- all pass

none:
- null
- empty vec
- one passes
- none pass

filter:
- null
- empty input
- all convert
- non convert
- some convert

transform
- null
- empty
- happy path

ranges
- null
- step away
- start stop swapped
- exact stop
- overshoot stop

is / get unique
- null
- empty
- all same
- all unique
- one doubled

intersection / union
- null
- one empty
- no overlap
- not sorted
- mismatched sort
- subset

sort
- null
- happy

is sorted
- null
- empty
- happy

equals
- null
- different size
- happy
- one mismatch

*/
