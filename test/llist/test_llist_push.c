#include "test/testing_utility.h"
#include "inc/llist/llist.h"

INIT_TEST_FILE()

TEST(test_givenNullArgument_thenPushBackFails) {
    int i = 0;
    llist_status_t result = llist_push_back(NULL, &i);

    ASSERT_EQUAL(LLIST_ERROR_NULL, result, "push back should fail for null llist")

    llist_t llist;
    llist_init(&llist, sizeof(int));

    result = llist_push_back(&llist, NULL);

    ASSERT_EQUAL(LLIST_ERROR_NULL, result, "push back should fail for null buffer")

    return 0;
}

TEST(test_givenNullArgument_thenPushFrontFails) {
    int i = 0;
    llist_status_t result = llist_push_front(NULL, &i);

    ASSERT_EQUAL(LLIST_ERROR_NULL, result, "push front should fail for null llist")

    llist_t llist;
    llist_init(&llist, sizeof(int));

    result = llist_push_front(&llist, NULL);

    ASSERT_EQUAL(LLIST_ERROR_NULL, result, "push front should fail for null buffer")

    return 0;
}

TEST(test_givenEmptyList_whenElementIsPushedToBack_thenHeadAndTailPointToElement) {
    llist_t llist;
    llist_init(&llist, sizeof(int));

    int i = 0;
    llist_push_back(&llist, &i);

    ASSERT_TRUE(llist.head == llist.tail, "head and tail should point to the same element") 
    ASSERT_EQUAL(i, *(int*) llist.head->payload, "value of element should match pushed value")

    return 0;
}

TEST(test_givenEmptyList_whenElementIsPushedToFront_thenHeadAndTailPointToElement) {
    llist_t llist;
    llist_init(&llist, sizeof(int));

    int i = 0;
    llist_push_front(&llist, &i);

    ASSERT_TRUE(llist.head == llist.tail, "head and tail should point to the same element") 
    ASSERT_EQUAL(i, *(int*) llist.head->payload, "value of element should match pushed value")

    return 0;
}

TEST(test_whenMultipleElementsArePushedToBack_thenOrderMatchesExpectation) {
    const int n = 100;

    llist_t llist;
    llist_init(&llist, sizeof(int));

    for (int i = 0; i < n; i++) {
        llist_push_back(&llist, &i); 
    }

    for (int i = 0; i < n; i++) {
        int actual;
        llist_get(&llist, i, &actual); 

        ASSERT_EQUAL(i, actual, "values should match what was added")
    }

    return 0;
}

TEST(test_whenMultipleElementsArePushedToFront_thenOrderMatchesExpectation) {
    const int n = 100;

    llist_t llist;
    llist_init(&llist, sizeof(int));

    for (int i = 0; i < n; i++) {
        llist_push_front(&llist, &i); 
    }

    for (int i = 0; i < n; i++) {
        int actual;
        llist_get(&llist, i, &actual); 

        ASSERT_EQUAL(n - i - 1, actual, "values should match what was added")
    }

    return 0;
}

int main(void) {
    REGISTER(test_givenNullArgument_thenPushBackFails)
    REGISTER(test_givenNullArgument_thenPushFrontFails)
    REGISTER(test_givenEmptyList_whenElementIsPushedToBack_thenHeadAndTailPointToElement)
    REGISTER(test_givenEmptyList_whenElementIsPushedToFront_thenHeadAndTailPointToElement)
    REGISTER(test_whenMultipleElementsArePushedToBack_thenOrderMatchesExpectation)
    REGISTER(test_whenMultipleElementsArePushedToFront_thenOrderMatchesExpectation)

    RUN_TESTS()
}
