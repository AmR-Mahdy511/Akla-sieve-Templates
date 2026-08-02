#include <bits/stdc++.h>
using namespace std;

/*
 * ============================================================================
 * Template: Coordinate Compression (General Workflow Guide)
 * ============================================================================
 * 
 *  WHEN TO USE COORDINATE COMPRESSION:
 * - When array values or query points are large (> 1e6) or negative, but only 
 *   their relative order/ranks matter.
 * - Maps arbitrary large values into a contiguous range [0, Unique_Count - 1].
 * 
 *  GENERAL USAGE WORKFLOW:
 * 
 * 1- Gather All Values to Compress:
 *    - Static Array: Pass the original array `a` to `comp.init(a)`.
 *    - Dynamic/Queries (Point Updates or Value Range Queries): 
 *      Collect both array elements AND any new values from queries into a single 
 *      `vector<int> all_vals`, then pass it to `comp.init(all_vals)`.
 * 
 * 2- Allocate Data Structure Size:
 *    - Size frequency arrays / Data Structures using the unique count:
 *      `int max_val = comp.size();`
 *      `vis.assign(max_val + 5, 0);` OR `FenwickTree tree(max_val + 5);`
 * 
 * 3- Transform Raw Values ↔ Compressed Values:
 *    - Compress (Value -> 0-based Rank Index):
 *      `int c_id = comp.compress(val);`  // O(log N)
 *    - Decompress (0-based Rank Index -> Original Value):
 *      `int orig_val = comp.decompress(c_id);`  // O(1)
 * 
 * 4- Data Structure Operations:
 *    - Use `c_idx` whenever accessing array indices, Fenwick Tree, or SegTree nodes.
 *    - Use `orig_val` whenever evaluating mathematical conditions or printing results.
 * ============================================================================
 */

struct CoordinateCompression
{
    vector<int> vals;

    CoordinateCompression() {}
    CoordinateCompression(const vector<int> &a) { init(a); }
    void init(const vector<int> &a)
    {
        vals = a;
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
    }
    int compress(int val) const
    {
        auto it = lower_bound(vals.begin(), vals.end(), val);
        return it - vals.begin();
    }
    int decompress(int comp_idx) const
    {
        return vals[comp_idx];
    }
    int size() const
    {
        return (int)(vals.size());
    }
};
