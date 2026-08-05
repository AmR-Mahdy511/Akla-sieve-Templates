#include "../Template.h"

/* Topic: Sqrt Decomposition Advanced (Sorted Blocks / Block Sorting)
 * Description: Data structure that splits the array into sorted blocks of size ~sqrt(N).
 *              Supports point updates and value-based range queries (Frequency, <= K, Range [V_min, V_max]).
 *              Maintains sorted order in each block for binary searching.
 *              Uses 0-based indexing and closed ranges [l, r].
 * Complexities: Build: O(N log(sqrt N)) | Update: O(sqrt N) | Query: O(sqrt N log(sqrt N)) | Space: O(N)
 * Usage: 
 *   SqrtDecompositionAdvanced sq(n);             // Initialize with size 'n'
 *   sq.build(a);                                 // Build structure from array 'a'
 *   sq.update(idx, val);                         // Set element at 'idx' to 'val'
 *   sq.query_freq(l, r, x);                      // Count occurrences of 'x' in interval [l, r]
 *   sq.query_less_equal(l, r, k);                // Count elements <= 'k' in interval [l, r]
 *   sq.query_value_range(l, r, v_min, v_max);    // Count elements in value range [v_min, v_max] in interval [l, r]
 */

struct SqrtDecomposition {
    int n, sq;
    vector<int> a;
    vector<vector<int>> blocks;

    // Constructor to initialize structure sizes
    SqrtDecomposition(int n_val) {
        n = n_val;
        sq = sqrt(n) + 1; // Block size ≈ sqrt(N)
        a.assign(n, 0);
        blocks.resize(sq);
    }

    // Build structure from an existing array - O(N log(sqrt N))
    void build(const vector<int>& input_array) {
        a = input_array;
        int num_blocks = (n + sq - 1) / sq;
        
        for (int i = 0; i < num_blocks; i++) {
            blocks[i].clear();
        }
        for (int i = 0; i < n; i++) {
            blocks[i / sq].push_back(a[i]);
        }
        for (int i = 0; i < num_blocks; i++) {
            sort(all(blocks[i]));
        }
    }

    // Point Update: a[idx] = val - O(sqrt N)
    void update(int idx, int val) {
        int blk = idx / sq;
        int old_val = a[idx];
        a[idx] = val;

        // 1. Erase old_val from sorted block
        auto it = lower_bound(all(blocks[blk]), old_val);
        blocks[blk].erase(it);

        // 2. Insert new val keeping block sorted
        auto pos = upper_bound(all(blocks[blk]), val);
        blocks[blk].insert(pos, val);
    }

    // Prefix Query [0, r): Count elements == x
    int query_freq_prefix(int r, int x) {
        if (r <= 0) return 0;
        int blk_num = r / sq;
        int cnt = 0;

        // Full blocks
        for (int i = 0; i < blk_num; i++) {
            cnt += upper_bound(all(blocks[i]), x) - lower_bound(all(blocks[i]), x);
        }
        // Partial block
        for (int i = blk_num * sq; i < r; i++) {
            cnt += (a[i] == x);
        }
        return cnt;
    }

    // Prefix Query [0, r): Count elements <= x
    int query_less_equal_prefix(int r, int x) {
        if (r <= 0) return 0;
        int blk_num = r / sq;
        int cnt = 0;

        // Full blocks
        for (int i = 0; i < blk_num; i++) {
            cnt += upper_bound(all(blocks[i]), x) - blocks[i].begin();
        }
        // Partial block
        for (int i = blk_num * sq; i < r; i++) {
            cnt += (a[i] <= x);
        }
        return cnt;
    }

    // Range Frequency Query [L, R]: Count elements == x (0-based)
    int query_freq(int l, int r, int x) {
        return query_freq_prefix(r + 1, x) - query_freq_prefix(l, x);
    }

    // Range Count Query [L, R]: Count elements <= x (0-based)
    int query_less_equal(int l, int r, int x) {
        return query_less_equal_prefix(r + 1, x) - query_less_equal_prefix(l, x);
    }

    // Range Value Count [L, R]: Count elements in value range [v_min, v_max]
    int query_value_range(int l, int r, int v_min, int v_max) {
        return query_less_equal(l, r, v_max) - query_less_equal(l, r, v_min - 1);
    }
};

/* Topic: Sqrt Range Updates & Sum Queries (Lazy Sqrt)
 * Description: Range Addition & Range Sum Queries using Sqrt Decomposition.
 * Complexities: Time: O(sqrt N) per op | Space: O(N)
 */

struct SqrtRangeLazy {
    int n, sq;
    vector<long long> a, block_sum, lazy;

    SqrtRangeLazy(int n_val) {
        n = n_val;
        sq = sqrt(n) + 1;
        a.assign(n, 0);
        block_sum.assign(sq, 0);
        lazy.assign(sq, 0);
    }

    void range_update(int l, int r, long long val) {
        int c_l = l / sq, c_r = r / sq;
        if (c_l == c_r) {
            for (int i = l; i <= r; i++) { a[i] += val; block_sum[c_l] += val; }
        } else {
            for (int i = l, end = (c_l + 1) * sq; i < end; i++) { a[i] += val; block_sum[c_l] += val; }
            for (int i = c_l + 1; i < c_r; i++) { lazy[i] += val; }
            for (int i = c_r * sq; i <= r; i++) { a[i] += val; block_sum[c_r] += val; }
        }
    }

    long long range_query(int l, int r) {
        long long sum = 0;
        int c_l = l / sq, c_r = r / sq;
        if (c_l == c_r) {
            for (int i = l; i <= r; i++) sum += a[i] + lazy[c_l];
        } else {
            for (int i = l, end = (c_l + 1) * sq; i < end; i++) sum += a[i] + lazy[c_l];
            for (int i = c_l + 1; i < c_r; i++) sum += block_sum[i] + lazy[i] * sq;
            for (int i = c_r * sq; i <= r; i++) sum += a[i] + lazy[c_r];
        }
        return sum;
    }
};

/* Topic: Sqrt Batch Processing / Rebuilding
 * Description: Buffers updates and periodically rebuilds the global state every sqrt(Q) queries.
 * Complexities: Amortized Query: O(sqrt Q) | Rebuild: O(N) every sqrt(Q) steps
 */

struct BatchRebuilder {
    int sq;
    vector<pair<int, int>> updates; // Stores pending (idx, val) updates

    BatchRebuilder(int q) {
        sq = sqrt(q) + 1;
    }

    void add_update(int idx, int val) {
        updates.push_back({idx, val});
        if (updates.size() >= sq) {
            rebuild();
        }
    }

    void rebuild() {
        // Apply all buffered updates to the main data structure in O(N)
        updates.clear();
    }

    int query(int l, int r) {
        int ans = 0; // Get answer from main data structure
        // Manually adjust using buffered updates in O(sqrt Q)
        for (auto& [idx, val] : updates) {
            if (idx >= l && idx <= r) {
                // Adjust answer based on pending update
            }
        }
        return ans;
    }
};

