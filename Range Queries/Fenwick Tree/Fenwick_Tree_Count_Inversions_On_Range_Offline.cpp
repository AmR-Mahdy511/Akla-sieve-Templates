#include "../Template.h"

/*
================================================================================
  RANGE INVERSION QUERIES (MO'S ALGORITHM + FENWICK TREE / BIT)
================================================================================
  
  * 0-based indexing for Input Array and Query Range [l, r].
  * Calculates the number of inversion pairs (i < j and A[i] > A[j]) inside [l, r].
  * Fully safe for large/negative numbers via automatic Coordinate Compression.
  
  * Time Complexity:  O((N + Q) * sqrt(N) * log N)
  * Space Complexity: O(N + Q)

  ------------------------------------------------------------------------------
  HOW TO USE :
  ------------------------------------------------------------------------------
  1. Initialize Mo solver:
        Mo mo(n, v);

  2. Add queries (0-based indices l and r):
        mo.addQuery(l, r, query_id);

  3. Process & Get results:
        vector<long long> ans = mo.process();
================================================================================
*/

struct BIT {
    vector<int> tree;
    int n;

    BIT(int size = 0) : n(size) {
        tree.assign(n + 1, 0);
    }

    void init(int size) {
        n = size;
        tree.assign(n + 1, 0);
    }

    void add(int idx, int value) {
        for (; idx <= n; idx += idx & -idx) {
            tree[idx] += value;
        }
    }

    int sum(int idx) {
        int result = 0;
        for (; idx > 0; idx -= idx & -idx) {
            result += tree[idx];
        }
        return result;
    }

    int range_sum(int l, int r) {
        if (l > r) return 0;
        return sum(r) - sum(l - 1);
    }
};

struct Mo {
    int n, sq;
    long long curAns = 0;
    int window_size = 0;
    vector<int> v;
    BIT bit;

    struct query {
        int l, r, id, block_id;

        query(int l, int r, int id, int sq) : l(l), r(r), id(id), block_id(l / sq) {}

        // Optimized Mo's sorting rule (Zig-zag)
        bool operator<(const query &other) const {
            if (block_id != other.block_id) return block_id < other.block_id;
            return (block_id & 1) ? r < other.r : r > other.r;
        }
    };

    vector<query> Q;

    Mo(int n, vector<long long> raw_v) : n(n), bit(n) {
        sq = max(1, (int)(sqrt(n)));
        v.resize(n);

        // 1. Coordinate Compression
        vector<long long> temp = raw_v;
        sort(temp.begin(), temp.end());
        temp.erase(unique(temp.begin(), temp.end()), temp.end());

        for (int i = 0; i < n; i++) {
            v[i] = lower_bound(temp.begin(), temp.end(), raw_v[i]) - temp.begin() + 1;
        }

        bit.init(temp.size());
    }

    void addQuery(int l, int r, int id) {
        Q.emplace_back(l, r, id, sq);
    }

    // st = 1: Expanding Right (++curR) -> Count elements strictly GREATER than v[i]
    // st = 0: Expanding Left (--curL)  -> Count elements strictly SMALLER than v[i]
    void add(int i, int st) {
        if (st) {
            curAns += window_size - bit.sum(v[i]);
        } else {
            curAns += bit.sum(v[i] - 1);
        }
        bit.add(v[i], 1);
        window_size++;
    }

    // st = 1: Shrinking Right (curR--) -> Remove element at R
    // st = 0: Shrinking Left (curL++)  -> Remove element at L
    void remove(int i, int st) {
        if (st) {
            bit.add(v[i], -1);
            curAns -= window_size - 1 - bit.sum(v[i]);
        } else {
            bit.add(v[i], -1);
            curAns -= bit.sum(v[i] - 1);
        }
        window_size--;
    }

    vector<long long> process() {
        vector<long long> ans(Q.size());
        
        // Recalculate block size for optimal Q queries
        if (!Q.empty()) {
            sq = max(1, (int)(n / sqrt(Q.size())));
            for (auto &q : Q) q.block_id = q.l / sq;
        }
        
        sort(Q.begin(), Q.end());

        int curL = 0, curR = -1;
        curAns = 0;
        window_size = 0;

        for (auto [l, r, id, block_Id] : Q) {
            while (curL > l) add(--curL, 0);
            while (curR < r) add(++curR, 1);
            while (curL < l) remove(curL++, 0);
            while (curR > r) remove(curR--, 1);
            
            ans[id] = curAns;
        }
        return ans;
    }
};