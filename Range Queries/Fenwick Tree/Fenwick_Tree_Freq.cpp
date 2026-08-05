#include "../Template.h"

/*
    [1] DESCRIPTION
    A specialized use of the 0-based Fenwick Tree where array indices represent 
    element values [0, MAX_VALUE], and array values represent frequency counts. 
    Functions as a memory-efficient Multiset for frequency queries and order ranks.

    [2] USAGE
    - FenwickTree freq(max_val);           // Initialize with range up to max element value
    - freq.add(val, 1);                    // Insert one instance of 'val'
    - freq.add(val, -1);                   // Remove one instance of 'val'
    - freq.sum_query(val, val);            // Get exact frequency count of 'val'
    - freq.sum_query(r);                   // Get count of all elements <= r

    [3] PROBLEMS SOLVED
    - Lightweight, low-overhead alternative to std::multiset for positive integer values.
    - Finding element frequencies and range frequencies (elements in range [L, R]).
    - Calculating relative ranks (count of numbers smaller than or equal to X).
    - Processing dynamic offline queries with Coordinate Compression.
*/

class FenwickTree {
private:
    vector<int> bit;
    int n;

public:
    // n represents the maximum element value we can store
    FenwickTree(int n)
    {
        this->n = n;
        bit.assign(n + 5, 0);
    }

    // to insert an element idx: add(idx, 1)
    // to remove an element idx: add(idx, -1)
    void add(int idx, int x)
    {
        for(; idx < n; idx = idx | (idx + 1))
        {
            bit[idx] += x;
        }
    }

    // Returns the count of elements in range [0, r] (elements <= r)
    int sum_query(int r)
    {
        int ret = 0;
        for(; r >= 0; r = (r & (r + 1)) - 1)
        {
            ret += bit[r];
        }
        return ret;
    }

    // Returns the count of elements in range [l, r]
    int sum_query(int l, int r)
    {
        if(l > r) return 0;
        if(l == 0) return sum_query(r);
        return sum_query(r) - sum_query(l - 1);
    }
};