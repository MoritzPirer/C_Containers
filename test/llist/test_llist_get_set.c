
#include "test/testing_utility.h"
#include "inc/llist/llist.h"

#include <stdint.h>

INIT_TEST_FILE()

TEST(test_get_givenNullList_whenCalled_thenReturnNull) {
    int destination = 0;

    ASSERT_EQUAL(LLIST_ERROR_NULL, llist_get(NULL, 0, &destination), "Expected LLIST_ERROR_NULL when list is NULL");

    return 0;
}

TEST(test_get_givenNullDestination_whenCalled_thenReturnNull) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int value = 42;
    llist_push_back(&list, &value);

    ASSERT_EQUAL(LLIST_ERROR_NULL, llist_get(&list, 0, NULL), "Expected LLIST_ERROR_NULL when destination is NULL");

    return 0;
}

TEST(test_get_givenEmptyList_whenCalled_thenReturnBounds) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int destination = 0;

    ASSERT_EQUAL(LLIST_ERROR_BOUNDS, llist_get(&list, 0, &destination), "Expected LLIST_ERROR_BOUNDS when accessing an empty list");

    ASSERT_EQUAL(0, llist_size(&list), "List size should remain zero");

    return 0;
}

TEST(test_get_givenSingleElement_whenCalled_thenReturnElement) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int value = 42;
    int destination = 0;

    llist_push_back(&list, &value);

    ASSERT_EQUAL(LLIST_OK, llist_get(&list, 0, &destination), "Expected LLIST_OK when accessing the only element");

    ASSERT_EQUAL(42, destination, "Expected destination to contain the stored value");

    return 0;
}

TEST(test_get_givenMultipleElements_whenAccessingFirst_thenReturnFirstElement) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int values[] = {10, 20, 30, 40, 50};
    int destination = 0;

    for (size_t i = 0; i < 5; i++) {
        llist_push_back(&list, &values[i]);
    }

    ASSERT_EQUAL(LLIST_OK, llist_get(&list, 0, &destination), "Expected LLIST_OK when accessing the first element");

    ASSERT_EQUAL(10, destination, "Expected the first element to be 10");

    return 0;
}

TEST(test_get_givenMultipleElements_whenAccessingMiddle_thenReturnMiddleElement) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int values[] = {10, 20, 30, 40, 50};
    int destination = 0;

    for (size_t i = 0; i < 5; i++) {
        llist_push_back(&list, &values[i]);
    }

    ASSERT_EQUAL(LLIST_OK, llist_get(&list, 2, &destination), "Expected LLIST_OK when accessing a middle element");

    ASSERT_EQUAL(30, destination, "Expected the middle element to be 30");

    return 0;
}

TEST(test_get_givenMultipleElements_whenAccessingLast_thenReturnLastElement) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int values[] = {10, 20, 30, 40, 50};
    int destination = 0;

    for (size_t i = 0; i < 5; i++) {
        llist_push_back(&list, &values[i]);
    }

    ASSERT_EQUAL(LLIST_OK, llist_get(&list, 4, &destination), "Expected LLIST_OK when accessing the last element");

    ASSERT_EQUAL(50, destination, "Expected the last element to be 50");

    return 0;
}

TEST(test_get_givenIndexEqualToSize_whenCalled_thenReturnBounds) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int values[] = {10, 20, 30};
    int destination = 0;

    for (size_t i = 0; i < 3; i++) {
        llist_push_back(&list, &values[i]);
    }

    ASSERT_EQUAL(LLIST_ERROR_BOUNDS, llist_get(&list, 3, &destination), "Expected LLIST_ERROR_BOUNDS when index equals list size");

    return 0;
}

TEST(test_get_givenIndexGreaterThanSize_whenCalled_thenReturnBounds) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int values[] = {10, 20, 30};
    int destination = 0;

    for (size_t i = 0; i < 3; i++) {
        llist_push_back(&list, &values[i]);
    }

    ASSERT_EQUAL(LLIST_ERROR_BOUNDS, llist_get(&list, 10, &destination), "Expected LLIST_ERROR_BOUNDS when index exceeds list size");

    return 0;
}

TEST(test_get_givenMaximumIndex_whenCalled_thenReturnBounds) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int value = 42;
    int destination = 0;

    llist_push_back(&list, &value);

    ASSERT_EQUAL(LLIST_ERROR_BOUNDS, llist_get(&list, SIZE_MAX, &destination), "Expected LLIST_ERROR_BOUNDS when index is SIZE_MAX");

    return 0;
}

TEST(test_get_givenMultipleElements_whenCalledRepeatedly_thenReturnCorrectElements) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int values[] = {10, 20, 30, 40, 50};
    int destination = 0;

    for (size_t i = 0; i < 5; i++) {
        llist_push_back(&list, &values[i]);
    }

    for (size_t i = 0; i < 5; i++) {
        ASSERT_EQUAL(LLIST_OK, llist_get(&list, i, &destination), "Expected LLIST_OK when accessing a valid index");
        ASSERT_EQUAL(values[i], destination, "Expected destination to contain the corresponding element");
    }

    return 0;
}

TEST(test_get_givenMultipleElements_whenCalled_thenDoNotModifyList) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int values[] = {10, 20, 30};
    int destination = 0;
    int actual = 0;

    for (size_t i = 0; i < 3; i++) {
        llist_push_back(&list, &values[i]);
    }

    ASSERT_EQUAL(LLIST_OK, llist_get(&list, 1, &destination), "Expected LLIST_OK when reading an element");
    ASSERT_EQUAL(3, llist_size(&list), "Reading an element should not change list size");

    for (size_t i = 0; i < 3; i++) {
        ASSERT_EQUAL(LLIST_OK, llist_get(&list, i, &actual), "Expected LLIST_OK when verifying list contents");
        ASSERT_EQUAL(values[i], actual, "Reading an element should not modify list contents");
    }

    return 0;
}

TEST(test_set_givenNullList_whenCalled_thenReturnNull) {
    int value = 42;

    ASSERT_EQUAL(LLIST_ERROR_NULL, llist_set(NULL, 0, &value), "Expected LLIST_ERROR_NULL when list is NULL");

    return 0;
}

TEST(test_set_givenNullSource_whenCalled_thenReturnNull) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int value = 42;
    llist_push_back(&list, &value);

    ASSERT_EQUAL(LLIST_ERROR_NULL, llist_set(&list, 0, NULL), "Expected LLIST_ERROR_NULL when source is NULL");

    return 0;
}

TEST(test_set_givenEmptyList_whenCalled_thenReturnBounds) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int value = 42;

    ASSERT_EQUAL(LLIST_ERROR_BOUNDS, llist_set(&list, 0, &value), "Expected LLIST_ERROR_BOUNDS when setting an element in an empty list");
    ASSERT_EQUAL(0, llist_size(&list), "List size should remain zero");

    return 0;
}

TEST(test_set_givenSingleElement_whenCalled_thenReplaceElement) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int original = 10;
    int replacement = 42;
    int actual = 0;

    llist_push_back(&list, &original);

    ASSERT_EQUAL(LLIST_OK, llist_set(&list, 0, &replacement), "Expected LLIST_OK when replacing the only element");

    ASSERT_EQUAL(LLIST_OK, llist_get(&list, 0, &actual), "Expected LLIST_OK when verifying the replacement");

    ASSERT_EQUAL(42, actual, "Expected element to contain the replacement value");

    return 0;
}

TEST(test_set_givenMultipleElements_whenSettingFirst_thenReplaceFirstElement) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int values[] = {10, 20, 30};
    int replacement = 99;
    int actual = 0;

    for (size_t i = 0; i < 3; i++) {
        llist_push_back(&list, &values[i]);
    }

    ASSERT_EQUAL(LLIST_OK, llist_set(&list, 0, &replacement), "Expected LLIST_OK when setting the first element");
    ASSERT_EQUAL(LLIST_OK, llist_get(&list, 0, &actual), "Expected LLIST_OK when reading the first element");
    ASSERT_EQUAL(99, actual, "Expected the first element to contain the replacement value");

    return 0;
}

TEST(test_set_givenMultipleElements_whenSettingMiddle_thenReplaceMiddleElement) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int values[] = {10, 20, 30, 40, 50};
    int replacement = 99;
    int actual = 0;

    for (size_t i = 0; i < 5; i++) {
        llist_push_back(&list, &values[i]);
    }

    ASSERT_EQUAL(LLIST_OK, llist_set(&list, 2, &replacement), "Expected LLIST_OK when setting a middle element");

    ASSERT_EQUAL(LLIST_OK, llist_get(&list, 2, &actual), "Expected LLIST_OK when reading the modified element");

    ASSERT_EQUAL(99, actual, "Expected the middle element to contain the replacement value");

    return 0;
}

TEST(test_set_givenMultipleElements_whenSettingLast_thenReplaceLastElement) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int values[] = {10, 20, 30, 40, 50};
    int replacement = 99;
    int actual = 0;

    for (size_t i = 0; i < 5; i++) {
        llist_push_back(&list, &values[i]);
    }

    ASSERT_EQUAL(LLIST_OK, llist_set(&list, 4, &replacement), "Expected LLIST_OK when setting the last element");
    ASSERT_EQUAL(LLIST_OK, llist_get(&list, 4, &actual), "Expected LLIST_OK when reading the modified element");
    ASSERT_EQUAL(99, actual, "Expected the last element to contain the replacement value");

    return 0;
}

TEST(test_set_givenIndexEqualToSize_whenCalled_thenReturnBounds) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int values[] = {10, 20, 30};
    int replacement = 99;

    for (size_t i = 0; i < 3; i++) {
        llist_push_back(&list, &values[i]);
    }

    ASSERT_EQUAL(LLIST_ERROR_BOUNDS, llist_set(&list, 3, &replacement), "Expected LLIST_ERROR_BOUNDS when index equals list size");

    return 0;
}

TEST(test_set_givenIndexGreaterThanSize_whenCalled_thenReturnBounds) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int values[] = {10, 20, 30};
    int replacement = 99;

    for (size_t i = 0; i < 3; i++) {
        llist_push_back(&list, &values[i]);
    }

    ASSERT_EQUAL(
        LLIST_ERROR_BOUNDS,
        llist_set(&list, 10, &replacement),
        "Expected LLIST_ERROR_BOUNDS when index exceeds list size"
    );

    return 0;
}

TEST(test_set_givenMaximumIndex_whenCalled_thenReturnBounds) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int value = 42;
    int replacement = 99;

    llist_push_back(&list, &value);

    ASSERT_EQUAL(LLIST_ERROR_BOUNDS, llist_set(&list, SIZE_MAX, &replacement), "Expected LLIST_ERROR_BOUNDS when index is SIZE_MAX");

    return 0;
}

TEST(test_set_givenMultipleElements_whenSettingElement_thenPreserveOtherElements) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int values[] = {10, 20, 30, 40, 50};
    int replacement = 99;
    int expected[] = {10, 20, 99, 40, 50};
    int actual = 0;

    for (size_t i = 0; i < 5; i++) {
        llist_push_back(&list, &values[i]);
    }

    ASSERT_EQUAL(LLIST_OK, llist_set(&list, 2, &replacement), "Expected LLIST_OK when replacing an element");

    for (size_t i = 0; i < 5; i++) {
        ASSERT_EQUAL(LLIST_OK, llist_get(&list, i, &actual), "Expected LLIST_OK when verifying list contents");
        ASSERT_EQUAL(expected[i], actual, "Setting an element should not modify neighboring elements");
    }

    return 0;
}

TEST(test_set_givenMultipleElements_whenCalledRepeatedly_thenReplaceCorrectElements) {
    llist_t list;
    llist_init(&list, sizeof(int));

    int values[] = {10, 20, 30, 40};
    int replacements[] = {100, 200, 300, 400};
    int actual = 0;

    for (size_t i = 0; i < 4; i++) {
        llist_push_back(&list, &values[i]);
    }

    for (size_t i = 0; i < 4; i++) {
        ASSERT_EQUAL(LLIST_OK, llist_set(&list, i, &replacements[i]), "Expected LLIST_OK when replacing a valid element");
    }

    for (size_t i = 0; i < 4; i++) {
        ASSERT_EQUAL(LLIST_OK, llist_get(&list, i, &actual), "Expected LLIST_OK when reading a replaced element");

        ASSERT_EQUAL(replacements[i], actual, "Expected the element to contain its corresponding replacement");
    }

    return 0;
}


int main(void) {
    REGISTER(test_get_givenNullList_whenCalled_thenReturnNull)
    REGISTER(test_get_givenNullDestination_whenCalled_thenReturnNull)
    REGISTER(test_get_givenEmptyList_whenCalled_thenReturnBounds)
    REGISTER(test_get_givenSingleElement_whenCalled_thenReturnElement)
    REGISTER(test_get_givenMultipleElements_whenAccessingFirst_thenReturnFirstElement)
    REGISTER(test_get_givenMultipleElements_whenAccessingMiddle_thenReturnMiddleElement)
    REGISTER(test_get_givenMultipleElements_whenAccessingLast_thenReturnLastElement)
    REGISTER(test_get_givenIndexEqualToSize_whenCalled_thenReturnBounds)
    REGISTER(test_get_givenIndexGreaterThanSize_whenCalled_thenReturnBounds)
    REGISTER(test_get_givenMaximumIndex_whenCalled_thenReturnBounds)
    REGISTER(test_get_givenMultipleElements_whenCalledRepeatedly_thenReturnCorrectElements)
    REGISTER(test_get_givenMultipleElements_whenCalled_thenDoNotModifyList)

    // Set
    REGISTER(test_set_givenNullList_whenCalled_thenReturnNull)
    REGISTER(test_set_givenNullSource_whenCalled_thenReturnNull)
    REGISTER(test_set_givenEmptyList_whenCalled_thenReturnBounds)
    REGISTER(test_set_givenSingleElement_whenCalled_thenReplaceElement)
    REGISTER(test_set_givenMultipleElements_whenSettingFirst_thenReplaceFirstElement)
    REGISTER(test_set_givenMultipleElements_whenSettingMiddle_thenReplaceMiddleElement)
    REGISTER(test_set_givenMultipleElements_whenSettingLast_thenReplaceLastElement)
    REGISTER(test_set_givenIndexEqualToSize_whenCalled_thenReturnBounds)
    REGISTER(test_set_givenIndexGreaterThanSize_whenCalled_thenReturnBounds)
    REGISTER(test_set_givenMaximumIndex_whenCalled_thenReturnBounds)
    REGISTER(test_set_givenMultipleElements_whenSettingElement_thenPreserveOtherElements)
    REGISTER(test_set_givenMultipleElements_whenCalledRepeatedly_thenReplaceCorrectElements)

    RUN_TESTS()
}
