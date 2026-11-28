#include "test/testing_utility.h"
#include "inc/llist/llist.h"

INIT_TEST_FILE()

TEST(test_givenNullList_whenPopping_thenErrorIsReturned) {
    ASSERT_EQUAL(LLIST_ERROR_NULL, llist_pop(NULL, 0, NULL), "pop with null llist should fail")

    return 0;
}

TEST(test_givenIndexOutOfRange_whenPopping_thenErrorIsReturned) {
    llist_t llist;
    llist_init(&llist, sizeof(int));

    for (int i = 0; i < 10; i++) {
        llist_push_back(&llist, &i);
    }

    ASSERT_EQUAL(LLIST_ERROR_BOUNDS, llist_pop(&llist, 10, NULL), "pop with out of bounds index should fail")

    return 0;
}

TEST(test_givenList_whenInputsAreValid_thenPopWorks) {
    llist_t llist;
    llist_init(&llist, sizeof(int));

    for (int i = 0; i < 10; i++) {
        llist_push_back(&llist, &i);
    }

    int destination = 0;
    ASSERT_EQUAL(LLIST_OK, llist_pop(&llist, 4, &destination), "pop should work")
    ASSERT_EQUAL(4, destination, "expected popped value to match value at that index")

    return 0;
}

TEST(test_givenList_whenPoppingOnlyElement_thenSuccess) {
    llist_t llist;
    llist_init(&llist, sizeof(int));

    int i = 1;
    llist_push_back(&llist, &i);

    int destination = 0;
    ASSERT_EQUAL(LLIST_OK, llist_pop(&llist, 0, &destination), "pop should work")
    ASSERT_EQUAL(1, destination, "expected popped value to match value at that index")
    ASSERT_TRUE(llist_is_empty(&llist), "expected list to be empty")

    return 0;

}

TEST(test_givenNullList_whenInserting_thenErrorIsReturned) {
    int source = 0;
    ASSERT_EQUAL(LLIST_ERROR_NULL, llist_insert(NULL, 0, &source), "insert with null llist should fail")

    return 0;
}

TEST(test_givenIndexOutOfRange_whenInserting_thenErrorIsReturned) {
    llist_t llist;
    llist_init(&llist, sizeof(int));

    for (int i = 0; i < 10; i++) {
        llist_push_back(&llist, &i);
    }

    int source = 0;
    ASSERT_EQUAL(LLIST_ERROR_BOUNDS, llist_insert(&llist, 11, &source), "insert with out of bounds index should fail")

    return 0;
}

TEST(test_givenList_whenInputsAreValid_thenInsertWorks) {
    llist_t llist;
    llist_init(&llist, sizeof(int));

    for (int i = 0; i < 10; i++) {
        llist_push_back(&llist, &i);
    }

    int source = 5;
    ASSERT_EQUAL(LLIST_OK, llist_insert(&llist, 4, &source), "insert should work")

    int actual;
    llist_get(&llist, 4, &actual);
    ASSERT_EQUAL(source, actual, "expected insert value to match value at that index")

    return 0;
}

int main(void) {
    REGISTER(test_givenNullList_whenPopping_thenErrorIsReturned)
    REGISTER(test_givenIndexOutOfRange_whenPopping_thenErrorIsReturned)
    REGISTER(test_givenList_whenInputsAreValid_thenPopWorks)
    REGISTER(test_givenList_whenPoppingOnlyElement_thenSuccess)
    REGISTER(test_givenNullList_whenInserting_thenErrorIsReturned)
    REGISTER(test_givenIndexOutOfRange_whenInserting_thenErrorIsReturned)
    REGISTER(test_givenList_whenInputsAreValid_thenInsertWorks)

    RUN_TESTS()
}
