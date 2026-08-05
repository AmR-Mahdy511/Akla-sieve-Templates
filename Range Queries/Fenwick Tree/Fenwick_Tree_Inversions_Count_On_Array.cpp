#include "../Template.h"


/*
    ===========================================================================
    [1] DESCRIPTION
    Counts total global inversion pairs (i < j and A[i] > A[j]) in an array in O(N log N).
    Uses 1-based Fenwick Tree combined with Coordinate Compression, making it fully 
    safe for negative values, duplicate elements, and large numbers up to 10^9.

    [2] TIME & SPACE COMPLEXITY
    - Time Complexity: O(N log N)
    - Space Complexity: O(N)

    [3] USAGE
    - long long inv = countInversions(a);  // Returns total inversion pairs in vector 'a'

    [4] PROBLEMS SOLVED
    - Minimum adjacent swaps needed to sort an array.
    - Global Inversion Counting on large, negative, or unconstrained arrays.
    ===========================================================================
*/

struct Fenwick {
    int n;
    vector<int> tree;
    Fenwick(int n) : n(n), tree(n + 1, 0) {}

    void add(int i, int delta) {
        for (; i <= n; i += i & -i) tree[i] += delta;
    }

    int query(int i) {
        int sum = 0;
        for (; i > 0; i -= i & -i) sum += tree[i];
        return sum;
    }
};

long long countInversions(vector<int>& a) {
    int n = a.size();

    // 1. Coordinate Compression
    vector<int> temp = a;
    sort(temp.begin(), temp.end());
    temp.erase(unique(temp.begin(), temp.end()), temp.end());

    vector<int> compressed(n);
    for (int i = 0; i < n; i++) {
        compressed[i] = lower_bound(temp.begin(), temp.end(), a[i]) - temp.begin() + 1;
    }

    // 2. Fenwick Tree Processing
    Fenwick bit(temp.size());
    long long inversions = 0;

    for (int i = 0; i < n; i++) {
        /*
            Note on Duplicate Values & Inversion Conditions:
            - Standard Strict Inversion (i < j and A[i] > A[j]):
              bit.query(compressed[i]) returns elements <= A[i]. Subtracting from 'i' 
              gives elements strictly greater than A[i] added before index i. (Correct as is)

            - Non-Strict Inversion (i < j and A[i] >= A[j]):
              Change bit.query(compressed[i]) to bit.query(compressed[i] - 1).
        */
        int greater_elements = i - bit.query(compressed[i]);
        inversions += greater_elements;
        bit.add(compressed[i], 1);
    }

    return inversions;
}