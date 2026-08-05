#include "../Template.h"

/*
================================================================================
  WAVELET TREE TEMPLATE
================================================================================
  
  * 1-indexed for Query Ranges [l, r].
  * Ideal replacement for Persistent Segment Tree in STATIC queries (NO UPDATES).
  * Time Complexity:
      - Build (init): O(N log(MAXV))
      - Queries (kth, LTE, sum, freq): O(log(MAXV)) per query
  * Memory Complexity: O(N log(MAXV))
  
  ------------------------------------------------------------------------------
  HOW TO USE:
  ------------------------------------------------------------------------------
  1. Define and initialize:
        wavelet_tree wt;
        wt.init(arr + 1, arr + n + 1, min_val, max_val);
     - Note: Values inside `arr` must be >= 0 (or range properly set).
     - Range `[min_val, max_val]` is the range of VALUES in the array.

  2. Queries (1-indexed range [l, r]):
     - K-th smallest in range [l, r]:
         int val = wt.kth(l, r, k); // 1-indexed k (1st smallest, 2nd smallest...)
         
     - Count of elements <= K in range [l, r]:
         int count = wt.LTE(l, r, k);
         
     - Sum of elements <= K in range [l, r]:
         long long val_sum = wt.sum(l, r, k);
         
     - Frequency of element K in range [l, r]:
         int occurrences = wt.freq(l, r, k);

  ------------------------------------------------------------------------------
  COMMON PROBLEMS:
  ------------------------------------------------------------------------------
  1. Range K-th Smallest / Largest Element.
  2. Range Count in Range [Vmin, Vmax]:
        count = wt.LTE(l, r, Vmax) - wt.LTE(l, r, Vmin - 1);
  3. Range Sum of elements within range [Vmin, Vmax]:
        range_sum = wt.sum(l, r, Vmax) - wt.sum(l, r, Vmin - 1);
  4. 2D Orthogonal Range Counting (Count points (x, y) in rectangle [X1, X2] x [Y1, Y2]):
        Set X as index, Y as value -> wt.LTE(X2, Y2) - wt.LTE(X2, Y1-1) ...
  5. Swap / Inversion counting on subarray queries.
================================================================================
*/


class wavelet_tree
{
private:
    int lo, hi;
    wavelet_tree *left, *right;
    int *b, *c, bSz, cSz; // c holds prefix sum of elements

public:
    wavelet_tree() : lo(1), hi(0), bSz(0), cSz(0), left(nullptr), right(nullptr) {}

    void init(int *from, int *to, int lx, int rx)
    {
        lo = lx, hi = rx;
        if (from >= to)
            return;

        int mid = (lo + hi) >> 1;

        b = (int *)malloc((to - from + 2) * sizeof(int));
        c = (int *)malloc((to - from + 2) * sizeof(int));
        bSz = 0, cSz = 0;
        b[bSz++] = 0, c[cSz++] = 0;

        auto sm = [mid](int x)
        { return x <= mid; };

        for (auto it = from; it != to; it++)
        {
            b[bSz] = (b[bSz - 1] + sm(*it));
            c[cSz] = (c[cSz - 1] + (*it));
            bSz++, cSz++;
        }

        if (hi == lo)
            return;

        auto pivot = stable_partition(from, to, sm); // this function splite the them into two arrays based on condition
        left = new wavelet_tree(), right = new wavelet_tree();
        left->init(from, pivot, lo, mid), right->init(pivot, to, mid + 1, hi);
    }

    // kth smallest element
    int kth(int l, int r, int k)
    {
        if (l > r)
            return 0;

        if (lo == hi)
            return lo;

        int inLeft = b[r] - b[l - 1];
        int lb = b[l - 1], rb = b[r];

        if (k <= inLeft)
            return this->left->kth(lb + 1, rb, k);
        else
            return this->right->kth(l - lb, r - rb, k - inLeft);
    }

    // count of numbers in [l, r] Less than or equal to k
    int LTE(int l, int r, int k)
    {
        if (l > r || k < lo)
            return 0;

        if (hi <= k)
            return r - l + 1;

        int lb = b[l - 1], rb = b[r];

        return this->left->LTE(lb + 1, rb, k) + this->right->LTE(l - lb, r - rb, k);
    }

    // sum of numbers in [l ,r] less than or equal to k
    int sum(int l, int r, int k)
    {
        if (l > r || k < lo)
            return 0;

        if (hi <= k)
            return c[r] - c[l - 1];

        int lb = b[l - 1], rb = b[r];

        return this->left->sum(lb + 1, rb, k) + this->right->sum(l - lb, r - rb, k);
    }

    // count of numbers in [l, r] equal to k
    int freq(int l, int r, int k)
    {
        if (l > r || k < lo)
            return 0;

        if (lo == hi)
            return r - l + 1;

        int lb = b[l - 1], rb = b[r], mid = (lo + hi) >> 1;

        if (k <= mid)
            return this->left->freq(lb + 1, rb, k);
        else
            return this->right->freq(l - lb, r - rb, k);
    }

    ~wavelet_tree()
    {
        delete left;
        delete right;
    }
};
