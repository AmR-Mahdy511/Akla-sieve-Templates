#include <bits/stdc++.h>
#define sz(x) (int)(x.size())
using namespace std;

/*
================================================================================
  SMALL-TO-LARGE MERGING (DSU ON TREE WITH SETS / MAPS)
================================================================================
  * Time Complexity: O(N log^2 N) overall.
      - Moving elements always goes from SMALLER set to LARGER set.
      - std::swap on sets/maps takes O(1) time.
  * Memory Complexity: O(N log N) or O(N).
  ------------------------------------------------------------------------------
  HOW TO USE :
  ------------------------------------------------------------------------------
  1. Fill `adj` edges and initial node values in `a`
  2. Call `dfs(root, 0)` (usually root = 1)
  3. Answer for subtree rooted at `u` is stored in `res[u]` (or inside `st[u]`)
  ------------------------------------------------------------------------------
  PROBLEMS & IDEAS :
  ------------------------------------------------------------------------------
  1. Subtree Distinct Values / Colors Count (CSES - Distinct Colors)
  2. Subtree Mode (Most Frequent Element):
        - Replace `set` with `map<int, int>` to track frequencies
  3. Count of Elements in Subtree with Frequency >= K.
  4. Max / Min Difference between any two elements in Subtree:
        - Use `set` and query adjacent elements during insertion
  5. Subtree Path / XOR Properties per unique value
================================================================================
*/
const int N = 2e5 + 5;
vector<int> adj[N];
set<int> st[N];
vector<int> a, res;
void dfs(int u, int p)
{
    st[u].insert(a[u]);
    for (int v : adj[u])
    {
        if (v == p) continue;
        dfs(v, u);
        // O(1) pointer swap: ensures st[u] is always the larger set
        if (sz(st[v]) > sz(st[u])) swap(st[v], st[u]);
        // Merge smaller set into larger set
        for (int col : st[v])
        {
            st[u].insert(col);
        }
        st[v].clear(); // Memory cleanup
    }
    res[u] = sz(st[u]);
}