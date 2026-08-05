#include <bits/stdc++.h>

using namespace std;

/*
================================================================================
  DSU ON TREE (SACK / HEAVY-LIGHT SACK) TEMPLATE
================================================================================
  
  * 1-indexed for Tree Vertices.
  * Solves subtree queries by keeping heavy child results in global arrays.
  * Time Complexity: O(N log N) - Faster than Small-to-Large with sets.
  * Memory Complexity: O(N).

  ------------------------------------------------------------------------------
  HOW TO USE:
  ------------------------------------------------------------------------------
  1. Fill `adj` edges and initial node values/colors in `c`.
  2. Call `pre_calc(root, 0)` to calculate subtree sizes and heavy children (`big`).
  3. Call `run_dfs(root, 0, true)` to answer all subtree queries.
  4. Query answers for subtree of node `u` will be saved in `ans[u]`.

  ------------------------------------------------------------------------------
  PROBLEMS & IDEAS :
  ------------------------------------------------------------------------------
  1. Subtree Dominant / Most Frequent Colors Sum (CF 600E - Lomsat gelral).
  2. Subtree Distinct Values Count (Alternative to Small-to-Large with O(N log N)).
  3. Count of nodes in subtree with Depth/Value fulfilling a specific condition.
  4. Offline Subtree Queries:
        - "For each node U, how many nodes in its subtree have color X?"
        - Answered directly inside `run_dfs` before removing light nodes.
  5. Subtree Path-Length / Depth-based Distribution Queries.
================================================================================
*/

const int N = 2e5 + 5;

vector<int> adj[N];
int c[N], ans[N], sz[N], big[N];
int freq[N], freq_sum[N];
int maxi_freq = 0;

void pre_calc(int u, int p)
{
    sz[u] = 1;
    big[u] = 0;
    for (int v : adj[u])
    {
        if (v == p) continue;
        pre_calc(v, u);
        sz[u] += sz[v];
        if (big[u] == 0 || sz[v] > sz[big[u]])
        {
            big[u] = v;
        }
    }
}

// Add element to global state
void add(int u)
{
    int val = c[u];
    freq_sum[freq[val]] -= val;
    freq[val]++;
    freq_sum[freq[val]] += val;
    maxi_freq = max(maxi_freq, freq[val]);
}

// Remove element from global state
void remove(int u)
{
    int val = c[u];
    freq_sum[freq[val]] -= val;
    freq[val]--;
    freq_sum[freq[val]] += val;
    // Note: maxi_freq is reset globally when keep = false in run_dfs
}

// Traverse light subtrees to add or remove their nodes
void collect(int u, int p, int delta)
{
    if (delta == 1) add(u);
    else remove(u);

    for (int v : adj[u])
    {
        if (v == p) continue;
        collect(v, u, delta);
    }
}

void run_dfs(int u, int p, bool keep)
{
    // 1. Process light children without keeping their state
    for (int v : adj[u])
    {
        if (v == p || v == big[u]) continue;
        run_dfs(v, u, false);
    }

    // 2. Process heavy child and KEEP its state
    if (big[u] != 0)
    {
        run_dfs(big[u], u, true);
    }

    // 3. Add current node and light children to the heavy child's state
    add(u);
    for (int v : adj[u])
    {
        if (v == p || v == big[u]) continue;
        collect(v, u, +1);
    }

    // 4. Save answer for current node
    ans[u] = freq_sum[maxi_freq];

    // 5. Remove light subtree state if keep == false
    if (!keep)
    {
        collect(u, p, -1);
        maxi_freq = 0;
    }
}
