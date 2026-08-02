#include "../Template.h"

/*
 * Topic       : Mo's Algorithm (Offline Range Queries via Block Decomposition)
 * Description : Processes Q static range queries on an array in O((N + Q) * sqrt(N))
 *               by sorting queries using Hilberts/Parity ordering to minimize pointer movement.
 * Complexity  : Time: O((N + Q) * sqrt(N) * Cost_of_Add_Remove) | Space: O(N + Q + Max_Value)
 *
 * Contest Usage Checklist:
 *  1. Coordinate Compression: If A[i] > 1e6 or negative, compress array elements first.
 *  2. Max Value: Pass max_val (size of frequency array) to Mo's constructor if A[i] > 1e6.
 *  3. Core Logic: Adjust `add(idx)` and `remove(idx)` inside the struct based on the problem:
 *      - Distinct Elements Count (Default in template)
 *      - Element Frequency / Frequency of Frequencies (e.g., Mode/D-query variants)
 *      - Subarray Sum / Inversions / XOR properties
 *  4. Queries Setup: Pass 0-based indices [l, r] using `mo.add_query(l, r, query_id)`.
 *  5. Execution: Call `vector<int> ans = mo.process()` to obtain ordered results.
 */

struct Mo
{
    struct Query
    {
        int l, r, id, blk;
        Query() {}
        Query(int l, int r, int id, int sq) : l(l), r(r), id(id), blk(l / sq) {}
        bool operator<(const Query &other) const
        {
            if (blk != other.blk)
                return blk < other.blk;
            return (blk & 1) ? r < other.r : r > other.r;
        }
    };

    int n, sq, res;
    vector<int> a;
    vector<Query> queries;
    vector<int> vis;

    Mo(const vector<int> &arr, int max_val = 1e6 + 5)
    {
        a = arr;
        n = a.size();
        sq = max(1LL, (int)sqrt(n));
        res = 0;
        vis.assign(max_val, 0);
    }

    // add and rem will only be updated
    // this template solves number of unique elements in subarray [l, r]
    void add(int idx)
    {
        if(!vis[a[idx]]) res++;
        vis[a[idx]]++;
    }

    void remove(int idx)
    {
        vis[a[idx]]--;
        if(!vis[a[idx]]) res--;
    }

    void add_query(int l, int r, int id)
    {
        queries.push_back(Query(l, r, id, sq));
    }

    vector<int> process()
    {
        sort(queries.begin(), queries.end());
        vector<int> ans(queries.size());

        int l = 0, r = -1;
        for (const auto &q : queries)
        {
            while (l > q.l) add(--l);
            while (r < q.r) add(++r);

            while (l < q.l) remove(l++);
            while (r > q.r) remove(r--);

            ans[q.id] = res;
        }

        return ans;
    }
};
