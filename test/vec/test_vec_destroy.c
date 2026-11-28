#include "test/testing_utility.h"
#include "inc/vec/vec.h"

INIT_TEST_FILE()

TEST(test_givenInitializedVec_whenDestroyed_thenValuesAreReset) {
    vec_t vec;
    vec_init(&vec, 1, sizeof(int));

    vec_status_t result = vec_destroy(&vec);
    ASSERT_EQUAL(VEC_OK, result, "destruction should succeed")
    ASSERT_NULL(vec.array, "Data pointer should be null after destroy")
    ASSERT_EQUAL(0, vec.capacity, "Allocated capacity should be 0 after destroy")
    ASSERT_EQUAL(0, vec.size, "Size used should be 0 after destroy")

    return 0;
}

TEST(test_givenNullVec_thenDestroyFailsGracefully) {
    vec_status_t result = vec_destroy(NULL);
    ASSERT_EQUAL(VEC_ERROR_NULL, result, "Destroying a null pointer should return an error")

    return 0;
}

TEST(test_givenInitializedVec_whenDestroyedTwice_secondDestroyIsHarmless) {
    vec_t vec;
    vec_init(&vec, 1, sizeof(int));

    vec_status_t result = vec_destroy(&vec);
    ASSERT_EQUAL(VEC_OK, result, "destruction should succeed")
    ASSERT_NULL(vec.array, "Data pointer should be null after destroy")
    ASSERT_EQUAL(0, vec.capacity, "Allocated capacity should be 0 after destroy")
    ASSERT_EQUAL(0, vec.size, "Size used should be 0 after destroy")

    result = vec_destroy(&vec);
    ASSERT_EQUAL(VEC_OK, result, "double destruction should work")
    ASSERT_NULL(vec.array, "Data pointer should be null after destroy")
    ASSERT_EQUAL(0, vec.capacity, "Allocated capacity should be 0 after destroy")
    ASSERT_EQUAL(0, vec.size, "Size used should be 0 after destroy")

    return 0;

}

int main(void) {
    REGISTER(test_givenInitializedVec_whenDestroyed_thenValuesAreReset)
    REGISTER(test_givenNullVec_thenDestroyFailsGracefully)
    REGISTER(test_givenInitializedVec_whenDestroyedTwice_secondDestroyIsHarmless)

    SKIP_RUN_TESTS()
}
