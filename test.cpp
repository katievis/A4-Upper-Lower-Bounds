#include <catch2/catch_test_macros.hpp>
#include "array_bounds.hpp"

TEST_CASE("Empty array") {
    int a[] = {};
    int n = 0;
    REQUIRE(lower_bound(a, n, 5) == 0);
    REQUIRE(upper_bound(a, n, 5) == 0);
    REQUIRE(frequency(a, n, 5) == 0);
}

TEST_CASE("Single element") {
    int a[] = {7};
    int n = 1;
    REQUIRE(lower_bound(a, n, 7) == 0);
    REQUIRE(upper_bound(a, n, 7) == 1);
    REQUIRE(frequency(a, n, 7) == 1);

    REQUIRE(lower_bound(a, n, 6) == 0);
    REQUIRE(upper_bound(a, n, 6) == 0);
    REQUIRE(frequency(a, n, 6) == 0);

    REQUIRE(lower_bound(a, n, 8) == 1);
    REQUIRE(upper_bound(a, n, 8) == 1);
    REQUIRE(frequency(a, n, 8) == 0);
}

TEST_CASE("Duplicates and edges") {
    int a[] = {2, 5, 5, 5, 10};
    int n = 5;

    SECTION("Targets present") {
        REQUIRE(lower_bound(a, n, 2) == 0);
        REQUIRE(upper_bound(a, n, 2) == 1);
        REQUIRE(frequency(a, n, 2) == 1);

        REQUIRE(lower_bound(a, n, 5) == 1);
        REQUIRE(upper_bound(a, n, 5) == 4);
        REQUIRE(frequency(a, n, 5) == 3);

        REQUIRE(lower_bound(a, n, 10) == 4);
        REQUIRE(upper_bound(a, n, 10) == 5);
        REQUIRE(frequency(a, n, 10) == 1);
    }

    SECTION("Targets absent") {
        REQUIRE(lower_bound(a, n, -1) == 0);
        REQUIRE(upper_bound(a, n, -1) == 0);
        REQUIRE(frequency(a, n, -1) == 0);

        REQUIRE(lower_bound(a, n, 0) == 0);
        REQUIRE(upper_bound(a, n, 0) == 0);
        REQUIRE(frequency(a, n, 0) == 0);

        REQUIRE(lower_bound(a, n, 3) == 1);
        REQUIRE(upper_bound(a, n, 3) == 1);
        REQUIRE(frequency(a, n, 3) == 0);

        REQUIRE(lower_bound(a, n, 6) == 4);
        REQUIRE(upper_bound(a, n, 6) == 4);
        REQUIRE(frequency(a, n, 6) == 0);

        REQUIRE(lower_bound(a, n, 11) == 5);
        REQUIRE(upper_bound(a, n, 11) == 5);
        REQUIRE(frequency(a, n, 11) == 0);
    }
}

TEST_CASE("Iterative matches recursive and std helpers") {
    int a[] = {1, 3, 3, 3, 4, 8, 9};
    int n = 7;
    for (int t : {-5, 0, 1, 2, 3, 4, 7, 8, 9, 10}) {
        REQUIRE(lower_bound(a, n, t) == lower_bound_iterative(a, n, t));
        REQUIRE(upper_bound(a, n, t) == upper_bound_iterative(a, n, t));
        REQUIRE(frequency(a, n, t) == frequency_iterative(a, n, t));

        REQUIRE(lower_bound(a, n, t) == std_lower_bound(a, n, t));
        REQUIRE(upper_bound(a, n, t) == std_upper_bound(a, n, t));
        REQUIRE(frequency(a, n, t) == std_frequency(a, n, t));
    }
}
