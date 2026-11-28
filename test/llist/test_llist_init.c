#include "test/testing_utility.h"
#include "inc/llist/llist.h"

INIT_TEST_FILE()

TEST(test_givenNullVec_thenInitFails) {
    llist_status_t result = llist_init(NULL, sizeof(int));
    ASSERT_EQUAL(LLIST_ERROR_NULL, result, "Initialization with null llist_t should fail")

    return 0;
}

TEST(test_givenElementSizeZero_thenInitFails) {
    llist_t llist;
    llist_status_t result = llist_init(&llist, 0);

    ASSERT_EQUAL(LLIST_ERROR_INVALID, result, "Initialization with element size 0 should fail")

    return 0;
}

TEST(test_givenValidInputs_thenInitSucceeds) {
    llist_t llist;
    llist_status_t result = llist_init(&llist, sizeof(int));

    ASSERT_EQUAL(LLIST_OK, result, "Initialization should succeed")
    ASSERT_EQUAL(sizeof(int), llist.item_size, "Item size should match given element size")
    ASSERT_NULL((void*) llist.head, "head should be null")
    ASSERT_NULL((void*) llist.tail, "tail should be null")
    ASSERT_EQUAL(0, llist.size, "Size used should be exactly 0")

    return 0;
}

int main(void) {
    REGISTER(test_givenElementSizeZero_thenInitFails)
    REGISTER(test_givenNullVec_thenInitFails)
    REGISTER(test_givenElementSizeZero_thenInitFails)
    REGISTER(test_givenValidInputs_thenInitSucceeds)

    SKIP_RUN_TESTS()
}
