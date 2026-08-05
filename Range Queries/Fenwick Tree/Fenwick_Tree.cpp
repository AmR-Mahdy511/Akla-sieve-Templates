#include "../Template.h"

/*
    ===========================================================================
    [1] DESCRIPTION
    An extended 0-based indexing Fenwick Tree (Binary Indexed Tree) supporting:
    - Mode 1: Point Update & Range Query (Standard Fenwick Tree)
    - Mode 2: Range Update & Point Query (Difference Array Technique)
    Supports linear-time O(N) array initialization, point overrides via update(),
    and fast order statistics (k-th element / bounds) using Binary Lifting.

    [2] USAGE
    - FenwickTree ft(n);                   // Initialize empty tree of size n
    - FenwickTree ft(arr);                 // Build tree from vector in O(N) time
    - ft.add(idx, val);                    // Add 'val' to element at 'idx'
    - ft.update(idx, val);                 // Set element at 'idx' directly to 'val'
    - ft.sum_query(l, r);                  // Get sum on range [l, r]
    - ft.range_add_point_query(l, r, val); // Add 'val' to all elements in range [l, r]
    - ft.point_query_from_range_adds(idx); // Query value at single 'idx' after range adds
    - ft.lower_bound(x);                   // Smallest index with prefix sum >= x in O(log N)

    [3] PROBLEMS SOLVED
    - Dynamic Range Sum/XOR Queries with Point Updates in O(log N).
    - Range Updates with Single Point Value Queries (Difference BIT).
    - Order Statistics (finding target prefix sum index without Binary Search).
    - Inversion Count & Order Ranks in permutations.
    ===========================================================================
*/

// finweck and 2d finweck are sutable for inverse operations (sum, xor, product)
// all comments with "changes here" if we need to use template with any operation instead of summation
class FenwickTree {
private:
    vector<long long> bit; // binary indexed tree
    int n;

public:
    FenwickTree(int n) : n(n) {
        bit.assign(n + 5, 0); // identity element (for sum : 0), (for product : 1), (for xor : 0)
    }

    FenwickTree(vector<int> const &a) : FenwickTree(sz(a)) {
        for (int i = 0; i < n; i++) {
            bit[i] += a[i]; // changes here
            int nxt = i | (i + 1);
            if (nxt < n) bit[nxt] += bit[i]; // changes here
        }
    }

    // --- Basic Operations ---
    void add(int idx, long long x) {
        for (; idx < n; idx = idx | (idx + 1)) {
            bit[idx] += x; // changes here
        }
    }

    long long sum_query(int r) { // prefix sum from 0 to r
        long long ret = 0;
        for (; r >= 0; r = (r & (r + 1)) - 1) {
            ret += bit[r]; // changes here
        }
        return ret;
    }

    long long sum_query(int l, int r) { // sum on range [l, r]
        if (l > r) return 0; // identity element
        if (l == 0) return sum_query(r);
        return sum_query(r) - sum_query(l - 1);
    }

    // in product query, we should use ModInverse when updating and quering

    void update(int idx, long long x) {
        long long curr = sum_query(idx, idx);
        long long delta = x - curr;
        add(idx, delta);
    }

    // --- Mode 2: Range Update & Point Query ---
    // Goal: Add 'val' to all elements in range [l, r]
    void range_add_point_query(int l, int r, long long val) {
        add(l, val);
        add(r + 1, -val);
    }

    // Goal: Get the single value at index 'idx' after range updates
    long long point_query_from_range_adds(int idx) {
        return sum_query(idx);
    }

    // --- Binary Lifting Bounds ---
    // lower & upper bound using binary lifting
    int lower_bound(long long x) { // returns lowest index with sum >= x
        int idx = -1, mask = 1;
        while (mask < n) mask <<= 1;
        for (; mask > 0; mask >>= 1) {
            int nxt = idx + mask;
            if (nxt < n && bit[nxt] < x) {
                x -= bit[nxt];
                idx = nxt;
            }
        }
        return idx + 1;
    }

    int upper_bound(long long x) { // returns lowest index with sum > x
        int idx = -1, mask = 1;
        while (mask < n) mask <<= 1;
        for (; mask > 0; mask >>= 1) {
            int nxt = idx + mask;
            if (nxt < n && bit[nxt] <= x) {
                x -= bit[nxt];
                idx = nxt;
            }
        }
        return idx + 1;
    }
    // benefits that we are calculating the lower and upper within O(log n) instead of using Binary search with regular prefix with O(log^2 n)
};

/*
    ===========================================================================
    [1] DESCRIPTION
    Dual-BIT implementation supporting BOTH Full Range Updates and Full Range Sum 
    Queries in O(log N) time without requiring Segment Trees with Lazy Propagation.
    Uses algebraic identity: PrefixSum(i) = BIT1.query(i) * i - BIT2.query(i).

    [2] USAGE
    - RangeRangeFenwickTree ft(n);         // Initialize dual BIT of size n
    - ft.range_add(l, r, val);             // Add 'val' to all elements in range [l, r]
    - ft.range_query(l, r);                // Query sum of elements in range [l, r]

    [3] PROBLEMS SOLVED
    - Full Range Addition Updates AND Range Sum Queries in O(log N).
    - Lightweight, low-overhead alternative to Lazy Segment Trees for sum operations.
    ===========================================================================
*/
class RangeRangeFenwickTree {
private:
    FenwickTree bit1, bit2;
    int n;

    // Helper: Prefix sum from 0 to idx using Math equation
    long long prefix_sum(int idx) {
        if (idx < 0) return 0;
        return bit1.sum_query(idx) * idx - bit2.sum_query(idx);
    }

public:
    RangeRangeFenwickTree(int n) : n(n), bit1(n), bit2(n) {}

    // Goal: Add 'val' to all elements in range [l, r] in O(log N)
    void range_add(int l, int r, long long val) {
        bit1.add(l, val);
        bit1.add(r + 1, -val);

        bit2.add(l, val * (l - 1));
        bit2.add(r + 1, -val * r);
    }

    // Goal: Query sum of elements in range [l, r] in O(log N)
    long long range_query(int l, int r) {
        if (l > r) return 0;
        return prefix_sum(r) - prefix_sum(l - 1);
    }
};