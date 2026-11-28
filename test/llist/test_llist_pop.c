
#include "test/testing_utility.h"
#include "inc/llist/llist.h"

INIT_TEST_FILE()

TEST(test_pop_back_givenNullList_whenCalled_thenReturnNull) {
    int destination = 0;

    ASSERT_EQUAL(LLIST_ERROR_NULL, llist_pop_back(NULL, &destination), "pop_back should fail if llist is null");

    return 0;
}

TEST(test_pop_back_givenEmptyList_whenCalled_thenReturnBounds) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int destination = 0;

    ASSERT_EQUAL(LLIST_ERROR_BOUNDS, llist_pop_back(&list, &destination), "pop_back should fail when popping from empty llist");
    ASSERT_TRUE(llist_is_empty(&list), "llist should remain empty after attempted pop");

    return 0;
}

TEST(test_pop_back_givenSingleElement_whenCalled_thenReturnElement) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int value = 42;
    int destination = 0;

    llist_push_back(&list, &value);

    ASSERT_EQUAL(LLIST_OK, llist_pop_back(&list, &destination), "pop_back should work");
    ASSERT_EQUAL(value, destination, "popped value should match what was pushed");
    ASSERT_EQUAL(0, llist_size(&list), "llist should be empty after popping last element");

    return 0;
}

TEST(test_pop_back_givenMultipleElements_whenCalled_thenReturnLastElement) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int values[] = {10, 20, 30, 40, 50};
    int destination = 0;

    for (size_t i = 0; i < 5; i++) {
        llist_push_back(&list, &values[i]);
    }

    ASSERT_EQUAL(LLIST_OK, llist_pop_back(&list, &destination), "pop_back should work");
    ASSERT_EQUAL(50, destination, "popped value should macht what was pushed");
    ASSERT_EQUAL(4, llist_size(&list), "llist should keep other values");

    return 0;
}

TEST(test_pop_back_givenMultipleElements_whenRepeatedlyCalled_thenReturnElementsInReverseOrder) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int values[] = {10, 20, 30, 40};
    int expected[] = {40, 30, 20, 10};
    int destination = 0;

    for (size_t i = 0; i < 4; i++) {
        llist_push_back(&list, &values[i]);
    }

    for (size_t i = 0; i < 4; i++) {
        ASSERT_EQUAL(LLIST_OK, llist_pop_back(&list, &destination), "pop_back should work");
        ASSERT_EQUAL(expected[i], destination, "popped value should match what was pushed");
        ASSERT_EQUAL(3 - i, llist_size(&list), "size should match remaining elements");
    }

    return 0;
}

TEST(test_pop_front_givenNullList_whenCalled_thenReturnNull) {
    int destination = 0;

    ASSERT_EQUAL(LLIST_ERROR_NULL, llist_pop_front(NULL, &destination), "pop_front should fail for null llist");

    return 0;
}

TEST(test_pop_front_givenEmptyList_whenCalled_thenReturnBounds) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int destination = 0;

    ASSERT_EQUAL(LLIST_ERROR_BOUNDS, llist_pop_front(&list, &destination), "pop_front should fail when popping from empty llist");

    return 0;
}

TEST(test_pop_front_givenSingleElement_whenCalled_thenReturnElement) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int value = 42;
    int destination = 0;

    llist_push_back(&list, &value);

    ASSERT_EQUAL(LLIST_OK, llist_pop_front(&list, &destination), "pop_front should succeed");
    ASSERT_EQUAL(value, destination, "popped value should match what was pushed");
    ASSERT_TRUE(llist_is_empty(&list), "llist should be empty after popping only element");

    return 0;
}

TEST(test_pop_front_givenMultipleElements_whenCalled_thenReturnFirstElement) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int values[] = {10, 20, 30, 40, 50};
    int destination = 0;

    for (size_t i = 0; i < 5; i++) {
        llist_push_back(&list, &values[i]);
    }

    ASSERT_EQUAL(LLIST_OK, llist_pop_front(&list, &destination), "pop_front should work");
    ASSERT_EQUAL(10, destination, "popped value should match what was pushed");
    ASSERT_EQUAL(4, llist_size(&list), "remaining elements should stay in llist");

    return 0;
}

TEST(test_pop_front_givenMultipleElements_whenRepeatedlyCalled_thenReturnElementsInForwardOrder) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int values[] = {10, 20, 30, 40};
    int expected[] = {10, 20, 30, 40};
    int destination = 0;

    for (size_t i = 0; i < 4; i++) {
        llist_push_back(&list, &values[i]);
    }

    for (size_t i = 0; i < 4; i++) {
        ASSERT_EQUAL(LLIST_OK, llist_pop_front(&list, &destination), "pop_front should work");
        ASSERT_EQUAL(expected[i], destination, "popped value should match what was pushed");
    }

    return 0;
}

TEST(test_pop_back_givenStructElements_whenCalled_thenReturnCorrectElement) {
    typedef struct {
        int id;
        double value;
    } test_element_t;

    llist_t list;
    llist_init(&list, sizeof(test_element_t));

    test_element_t values[] = {
        {1, 1.5},
        {2, 2.5},
        {3, 3.5}
    };

    test_element_t destination = {0};

    for (size_t i = 0; i < 3; i++) {
        llist_push_back(&list, &values[i]);
    }

    ASSERT_EQUAL(LLIST_OK, llist_pop_back(&list, &destination), "pop_back should work");
    ASSERT_EQUAL(values[2].id, destination.id, "all individual fields should be preserved");
    ASSERT_EQUAL(values[2].value, destination.value, "all individual fields should be preserved");

    return 0;
}

TEST(test_pop_front_givenStructElements_whenCalled_thenReturnCorrectElement) {
    typedef struct {
        int id;
        double value;
    } test_element_t;

    llist_t list;
    llist_init(&list, sizeof(test_element_t));

    test_element_t values[] = {
        {1, 1.5},
        {2, 2.5},
        {3, 3.5}
    };

    test_element_t destination = {0};

    for (size_t i = 0; i < 3; i++) {
        llist_push_back(&list, &values[i]);
    }

    ASSERT_EQUAL(LLIST_OK, llist_pop_front(&list, &destination), "pop_back should work");
    ASSERT_EQUAL(values[0].id, destination.id, "all individual fields should be preserved");
    ASSERT_EQUAL(values[0].value, destination.value, "all individual fields should be preserved");

    return 0;
}

int main(void) {
    // Pop back
    REGISTER(test_pop_back_givenNullList_whenCalled_thenReturnNull)
    REGISTER(test_pop_back_givenEmptyList_whenCalled_thenReturnBounds)
    REGISTER(test_pop_back_givenSingleElement_whenCalled_thenReturnElement)
    REGISTER(test_pop_back_givenMultipleElements_whenCalled_thenReturnLastElement)
    REGISTER(test_pop_back_givenMultipleElements_whenRepeatedlyCalled_thenReturnElementsInReverseOrder)

    // Pop front
    REGISTER(test_pop_front_givenNullList_whenCalled_thenReturnNull)
    REGISTER(test_pop_front_givenEmptyList_whenCalled_thenReturnBounds)
    REGISTER(test_pop_front_givenSingleElement_whenCalled_thenReturnElement)
    REGISTER(test_pop_front_givenMultipleElements_whenCalled_thenReturnFirstElement)
    REGISTER(test_pop_front_givenMultipleElements_whenRepeatedlyCalled_thenReturnElementsInForwardOrder)

    // Different element types
    REGISTER(test_pop_back_givenStructElements_whenCalled_thenReturnCorrectElement)
    REGISTER(test_pop_front_givenStructElements_whenCalled_thenReturnCorrectElement)

    RUN_TESTS()
}

