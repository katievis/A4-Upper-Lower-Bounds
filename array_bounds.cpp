#include "array_bounds.hpp"
#include <algorithm> 

// Standard library functions for testing
int std_lower_bound(const int* arr, int n, int target){
    auto it = std::lower_bound(arr, arr + n, target);
    return static_cast<int>(it - arr);
}
int std_upper_bound(const int* arr, int n, int target){
    auto it = std::upper_bound(arr, arr + n, target);
    return static_cast<int>(it - arr);
}
int std_frequency(const int *arr, int n, int target) {
    int lb = std_lower_bound(arr, n, target);
    int ub = std_upper_bound(arr, n, target);
    return ub - lb;
}

// Iteratives
int lower_bound_iterative(const int* arr, int n, int target) {
    int low = 0, high = n;                   
    while (low < high) {
        int mid = low + (high - low) / 2;    
        if (arr[mid] < target) {
            low = mid + 1;                   
        } else {
            high = mid;                      
        }
    }
    return low; 
}

int upper_bound_iterative(const int* arr, int n, int target) {
    int low = 0, high = n;                   
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] <= target) {
            low = mid + 1;                   
        } else {
            high = mid;                     
        }
    }
    return low; 
}

int frequency_iterative(const int *arr, int n, int target) {
    int lb = lower_bound_iterative(arr, n, target);
    int ub = upper_bound_iterative(arr, n, target);
    return ub - lb;
}

// recursive implementations
int lower_bound_recursive(const int* arr, int low, int high, int target) {
    if (low >= high) return low;             
    int mid = low + (high - low) / 2;
    if (arr[mid] < target) {
        return lower_bound_recursive(arr, mid + 1, high, target);
    } else {
        return lower_bound_recursive(arr, low, mid, target);
    }
}

int upper_bound_recursive(const int* arr, int low, int high, int target) {
    if (low >= high) return low;
    int mid = low + (high - low) / 2;
    if (arr[mid] <= target) {
        return upper_bound_recursive(arr, mid + 1, high, target);
    } else {
        return upper_bound_recursive(arr, low, mid, target);
    }
}

int lower_bound(const int* arr, int n, int target) {
    return lower_bound_recursive(arr, 0, n, target);
}

int upper_bound(const int* arr, int n, int target) {
    return upper_bound_recursive(arr, 0, n, target);
}

int frequency(const int *arr, int n, int target) {
    int lb = lower_bound(arr, n, target);
    int ub = upper_bound(arr, n, target);
    return ub - lb;
}
