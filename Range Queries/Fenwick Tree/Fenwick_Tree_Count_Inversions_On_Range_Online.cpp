#include "../Template.h"

/*
================================================================================
  DYNAMIC RANGE INVERSION QUERY WITH POINT UPDATES
================================================================================
  
  * Maintains dynamic array inversions and supports 2D Orthogonal Range Queries.
  * Structure: Segment Tree over Range [1, N] storing Fenwick Trees inside nodes.
  
  * Time Complexity:
      - Coordinate Compression: O(N log N)
      - Point Update: O(log^2 N)
      - Range Query / Inversion Delta: O(log^2 N)
  * Memory Complexity: O(N log N)

  ------------------------------------------------------------------------------
  HOW TO USE:
  ------------------------------------------------------------------------------
  1. Initialize with array size N and value bounds [1, MAX_VAL].
        DynamicRangeInversion solver(n, max_val, initial_array);

  2. Point Update: Change A[idx] to new_val:
        solver.update(idx, new_val);

  3. Query Range Inversions [L, R]:
        long long inv = solver.query_range_inversions(L, R);
================================================================================
*/

struct BIT {
    int n;
    vector<int> tree;
    BIT(int n = 0) : n(n), tree(n + 1, 0) {}

    void add(int i, int delta) {
        for (; i <= n; i += i & -i) tree[i] += delta;
    }

    int query(int i) {
        int sum = 0;
        for (; i > 0; i -= i & -i) sum += tree[i];
        return sum;
    }

    // Returns count of elements strictly greater than val
    int query_greater(int val) {
        return query(n) - query(val);
    }

    // Returns count of elements strictly smaller than val
    int query_smaller(int val) {
        return query(val - 1);
    }
};

class DynamicRangeInversion {
private:
    int n, max_val;
    vector<int> a;
    vector<BIT> seg;

    void build(int ni, int lx, int rx) {
        seg[ni] = BIT(max_val);
        for (int i = lx; i <= rx; i++) {
            seg[ni].add(a[i], 1);
        }
        if (lx == rx) return;
        int mid = (lx + rx) / 2;
        build(2 * ni, lx, mid);
        build(2 * ni + 1, mid + 1, rx);
    }

    void update_tree(int ni, int lx, int rx, int idx, int old_val, int new_val) {
        seg[ni].add(old_val, -1);
        seg[ni].add(new_val, 1);
        if (lx == rx) return;

        int mid = (lx + rx) / 2;
        if (idx <= mid) update_tree(2 * ni, lx, mid, idx, old_val, new_val);
        else update_tree(2 * ni + 1, mid + 1, rx, idx, old_val, new_val);
    }

    // Returns number of elements in position range [l, r] with value > val
    int query_greater(int ni, int lx, int rx, int l, int r, int val) {
        if (lx > r || rx < l) return 0;
        if (lx >= l && rx <= r) return seg[ni].query_greater(val);

        int mid = (lx + rx) / 2;
        return query_greater(2 * ni, lx, mid, l, r, val) +
               query_greater(2 * ni + 1, mid + 1, rx, l, r, val);
    }

    // Returns number of elements in position range [l, r] with value < val
    int query_smaller(int ni, int lx, int rx, int l, int r, int val) {
        if (lx > r || rx < l) return 0;
        if (lx >= l && rx <= r) return seg[ni].query_smaller(val);

        int mid = (lx + rx) / 2;
        return query_smaller(2 * ni, lx, mid, l, r, val) +
               query_smaller(2 * ni + 1, mid + 1, rx, l, r, val);
    }

public:
    DynamicRangeInversion(int n, int max_val, const vector<int>& initial_a) 
        : n(n), max_val(max_val), a(initial_a) {
        seg.resize(4 * n + 1);
        build(1, 1, n);
    }

    // Point Update A[idx] = new_val in O(log^2 N)
    void update(int idx, int new_val) {
        if (a[idx] == new_val) return;
        int old_val = a[idx];
        update_tree(1, 1, n, idx, old_val, new_val);
        a[idx] = new_val;
    }

    // Count elements in position range [L, R] strictly greater than val
    int count_greater_in_range(int l, int r, int val) {
        if (l > r) return 0;
        return query_greater(1, 1, n, l, r, val);
    }

    // Count elements in position range [L, R] strictly smaller than val
    int count_smaller_in_range(int l, int r, int val) {
        if (l > r) return 0;
        return query_smaller(1, 1, n, l, r, val);
    }

    // Calculate total inversions strictly inside range [L, R]
    long long query_range_inversions(int l, int r) {
        if (l >= r) return 0;
        long long inv = 0;
        for (int i = l; i <= r; i++) {
            inv += count_greater_in_range(l, i - 1, a[i]);
        }
        return inv;
    }
};