#include "inc/vec/vec_algs.h"
#include "test/testing_utility.h"

INIT_TEST_FILE()

void transformation(void* element, const void* data) {
    *(int*) element += *(int*) data;
}

TEST(test_givenNullvec_thenErrorIsThrown) {
    int data = 0;
    vec_status_t result = vec_transform(NULL, transformation, &data);
    
    ASSERT_EQUAL(VEC_ERROR_NULL, result, "null vec should cause error")

    return 0;
}

TEST(test_givenEmptyVec_thenTransormationResultIsEmpty) {
    int data = 0;
    vec_t vec;
    vec_init(&vec, 0, sizeof(int));

    vec_status_t result = vec_transform(&vec, transformation, &data);
    
    ASSERT_EQUAL(VEC_OK, result, "transformation should work on empty vec")
    ASSERT_EQUAL(0, vec_size(&vec), "vec should remain empty")

    return 0;
}

TEST(test_givenVec_thenTransformationSucceeds) {
    vec_t vec;
    vec_init(&vec, 0, sizeof(int));

    for (int i = 0; i < 10; i++) {
        vec_push_back(&vec, &i);
    }

    int data = 1;
    vec_status_t result = vec_transform(&vec, transformation, &data);

    
    ASSERT_EQUAL(VEC_OK, result, "transformation should work on non-empty vec")
    for (int i = 0; i < 10; i++) {
        int actual;
        vec_get(&vec, i, &actual);
        ASSERT_EQUAL(i + 1, actual, "transformation should be applied correctly")
    }

    return 0;
}

int main(void) {
    REGISTER(test_givenNullvec_thenErrorIsThrown)
    REGISTER(test_givenEmptyVec_thenTransormationResultIsEmpty)
    REGISTER(test_givenVec_thenTransformationSucceeds)

    RUN_TESTS()
}
