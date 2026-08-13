#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

// ============================================================================
// XOR TEMPLATE — INDEX
// ============================================================================
// Two tools, two different question types:
//   SUBSET xor (choose any subset, xor them)      -> xorBasis (SECTION 1/2)
//   PAIR xor (two actual values, e.g. arr[i]^arr[j], prefix[i]^prefix[j])
//                                                   -> BinaryTrie (SECTION 5/9/10)
// Using the wrong one gives wrong answers silently. "Max/Min Subarray Xor"
// and "Max Xor Path in Tree" LOOK like subset problems but are pair
// problems -> trie, not basis.
//
// lg = bit width in use. 1e9 -> lg=30 enough. 1e18 -> lg>=60 (62 = default
// here). Too-small lg silently drops high bits -> wrong answers, no error.
//
// SECTION 1 — xorBasis : subset-xor queries
// init()               O(lg)      reset basis
// insert(x)            O(lg)      add x, true if rank increased
// canForm(x)           O(lg)      can some subset xor to x?
// reduce(x)             O(lg)      remainder of x after cancelling basis
// minimize(x)           O(lg)      min value from x xor any subset of basis
// maximize(x)           O(lg)      max value from x xor any subset of basis
// reduceBasis()          O(lg^2)    puts basis in reduced form (needed by kth)
// kth(k)                 O(lg)      k-th smallest distinct subset-xor (1-indexed, auto-reduces)
// kthLargest(k)          O(lg)      k-th largest distinct subset-xor
// countDistinctXors()    O(1)       2^rank
// isEmpty() / rank()     O(1)       rank==0? / current rank
// getBasisElements()     O(lg)      raw basis vectors
// merge(other)           O(lg^2)    absorb another basis
// applyAND(x)            O(lg^2)    AND whole span with x, rebuild
// isIndependent(x)       O(lg)      would x raise rank? (no mutation)
//
// SECTION 2 — xorBasisWithSource : subset-xor + WHICH indices formed it
// insert(x, index)      O(lg^2) worst    tag x with its index
// reconstruct(x, ok)     O(lg^2) worst    indices xor-ing to x (ok=false if impossible)
//
// SECTION 3 — counting/existence
// countSubsetsWithXor(arr, target)   O(N*lg)    # subsets xor-ing to target (2^(N-rank) or 0)
// areLinearlyIndependent(arr)        O(N*lg)    no element formable from the rest?
//
// SECTION 4 — minSubarrayXor(arr)     O(N log N)   min xor over any contiguous subarray
//
// SECTION 5 — BinaryTrie : pair-xor queries between real values
// init()               O(1)      reset
// insert(x)            O(lg)      insert actual number
// maxXorWith(x)         O(lg)      max xor between x and any inserted number
// minXorWith(x)         O(lg)      min xor between x and any inserted number
// (countLessThan removed here — was broken, always returned 0; use SECTION 10)
//
// SECTION 6 — maxXorPair(arr)              O(N*lg)      max xor, two distinct elements
// SECTION 7 — minXorPair(arr)              O(N log N)   min xor, two distinct elements
// SECTION 8 — maxSubarrayXor(arr)          O(N*lg)      max xor over any contiguous subarray
// SECTION 9 — maxXorPathInTree(root,n,adj) O(N*lg)      max xor along any tree path
// dfsTreeXorIterative(root, adj)           O(N)         iterative DFS, fills treeRootXor[] (no recursion)
//
// SECTION 10 — CountedBinaryTrie : pair-xor WITH counting
// insert(x)                     O(lg)      insert x, bump counters along path
// countLessThan(x, K)           O(lg)      # inserted y with x^y < K
// countPairsXorLessThanK(arr,K) O(N*lg)    # pairs (i<j) with arr[i]^arr[j] < K
// ============================================================================

// lg = number of bits. 1e9 -> lg=30 is enough. 1e18 -> use lg>=60 (62 here for safety).
// If lg is too small, high bits get silently dropped -> wrong answers with no error.
const int lg = 62;

// ============================================================================
// SECTION 1 : XOR BASIS — subset XOR queries (can subset reach X? max/min/kth subset xor)
// ============================================================================
struct xorBasis {
    int size;
    array < ll, lg > basis;
    bool isReduced; // tracks if reduceBasis() is up to date (auto-fixed inside kth)

    void init() { size = 0; isReduced = false; basis.fill(0); } // O(lg)

    // O(lg) — insert x, returns true if rank increased
    bool insert(ll x) {
        isReduced = false;
        for (int bit = lg - 1; bit >= 0; --bit) {
            if (!((x >> bit) & 1)) continue;
            if (!basis[bit]) { basis[bit] = x; ++size; return true; }
            x ^= basis[bit];
        }
        return false;
    }

    // O(lg) — can some subset XOR to x?
    bool canForm(ll x) {
        for (int bit = lg - 1; bit >= 0; --bit)
            if (basis[bit] && ((x >> bit) & 1)) x ^= basis[bit];
        return x == 0;
    }

    // O(lg) — remainder of x after cancelling everything basis can represent
    ll reduce(ll x) {
        for (int bit = lg - 1; bit >= 0; --bit)
            if (basis[bit] && ((x >> bit) & 1)) x ^= basis[bit];
        return x;
    }

    // O(lg) — min value reachable by XOR-ing x with any subset of basis
    ll minimize(ll x) {
        for (int bit = lg - 1; bit >= 0; --bit)
            if (basis[bit]) x = min(x, x ^ basis[bit]);
        return x;
    }

    // O(lg) — max value reachable by XOR-ing x with any subset of basis
    ll maximize(ll x) {
        for (int bit = lg - 1; bit >= 0; --bit)
            if (basis[bit]) x = max(x, x ^ basis[bit]);
        return x;
    }

    // O(lg^2) — puts basis in reduced echelon form, needed before kth()
    void reduceBasis() {
        for (int i = lg - 1; i >= 0; --i) {
            if (!basis[i]) continue;
            for (int j = i - 1; j >= 0; --j)
                if ((basis[i] >> j) & 1) basis[i] ^= basis[j];
        }
        isReduced = true;
    }

    // O(lg) — k-th smallest distinct subset-xor value, k is 1-indexed (k=1 -> 0). -1 if invalid.
    ll kth(ll k) {
        if (!isReduced) reduceBasis();
        if (size >= 63) return -1;
        ll total = (1LL << size);
        if (k < 1 || k > total) return -1;

        vector < ll > v;
        for (int bit = 0; bit < lg; ++bit)
            if (basis[bit]) v.push_back(basis[bit]);

        ll ans = 0;
        for (int i = (int)v.size() - 1; i >= 0; --i) {
            ll cnt = (1LL << i);
            if (cnt < k) { k -= cnt; ans ^= v[i]; }
        }
        return ans;
    }

    // O(lg) — k-th largest distinct subset-xor value
    ll kthLargest(ll k) {
        if (!isReduced) reduceBasis();
        if (size >= 63) return -1;
        ll total = (1LL << size);
        if (k < 1 || k > total) return -1;
        return kth(total - k + 1);
    }

    ll countDistinctXors() { return size >= 63 ? -1 : (1LL << size); } // O(1) -> 2^rank
    bool isEmpty() { return size == 0; }
    int rank() { return size; }

    // O(lg) — returns basis elements themselves (not original numbers)
    vector < ll > getBasisElements() {
        vector < ll > res;
        for (int bit = lg - 1; bit >= 0; --bit)
            if (basis[bit]) res.push_back(basis[bit]);
        return res;
    }

    // O(lg^2) — absorb another basis into this one
    void merge(const xorBasis& other) {
        for (int bit = lg - 1; bit >= 0; --bit)
            if (other.basis[bit]) insert(other.basis[bit]);
    }

    // O(lg^2) — AND every representable value with x, then rebuild basis (valid since AND is linear over GF(2))
    void applyAND(ll x) {
        vector < ll > v;
        for (int bit = lg - 1; bit >= 0; --bit) {
            if (basis[bit]) {
                ll y = basis[bit] & x;
                if (y) v.push_back(y);
            }
        }
        init();
        for (ll y : v) insert(y);
    }

    // O(lg) — would x increase the rank if inserted? (no mutation)
    bool isIndependent(ll x) {
        for (int bit = lg - 1; bit >= 0; --bit) {
            if (!((x >> bit) & 1)) continue;
            if (!basis[bit]) return true;
            x ^= basis[bit];
        }
        return false;
    }
};


// ============================================================================
// SECTION 2 : XOR BASIS WITH SOURCE — subset XOR + which original indices formed it
// ============================================================================
struct xorBasisWithSource {
    int size;
    array < ll, lg > basis;
    array < vector < int >, lg > source;

    void init() {
        size = 0;
        for (int i = 0; i < lg; ++i) { basis[i] = 0; source[i].clear(); }
    }

    // O(lg^2) worst case — insert x tagged with its index
    void insert(ll x, int index) {
        vector < int > cur = {index};
        for (int bit = lg - 1; bit >= 0; --bit) {
            if (!((x >> bit) & 1)) continue;
            if (!basis[bit]) { basis[bit] = x; source[bit] = cur; ++size; return; }
            x ^= basis[bit];
            vector < int > merged;
            set_symmetric_difference(cur.begin(), cur.end(), source[bit].begin(), source[bit].end(), back_inserter(merged));
            cur = merged;
        }
    }

    // O(lg^2) worst case — indices that XOR to x exactly (ok=false if impossible)
    vector < int > reconstruct(ll x, bool& ok) {
        vector < int > used;
        for (int bit = lg - 1; bit >= 0; --bit) {
            if (basis[bit] && ((x >> bit) & 1)) {
                x ^= basis[bit];
                vector < int > merged;
                set_symmetric_difference(used.begin(), used.end(), source[bit].begin(), source[bit].end(), back_inserter(merged));
                used = merged;
            }
        }
        ok = (x == 0);
        return used;
    }
};


// ============================================================================
// SECTION 3 : COUNTING / EXISTENCE
// ============================================================================

// O(N*lg) — number of subsets of arr that XOR to target (2^(N-rank) or 0). No modulo applied.
ll countSubsetsWithXor(const vector < ll >& arr, ll target) {
    xorBasis xb; xb.init();
    for (ll x : arr) xb.insert(x);
    if (!xb.canForm(target)) return 0;
    int n = (int)arr.size();
    if (n - xb.size >= 63) return -1;
    return 1LL << (n - xb.size);
}

// O(N*lg) — are all elements linearly independent (no redundancy)?
bool areLinearlyIndependent(const vector < ll >& arr) {
    xorBasis xb; xb.init();
    for (ll x : arr) xb.insert(x);
    return xb.size == (int)arr.size();
}


// ============================================================================
// SECTION 4 : MIN XOR SUBARRAY
// ============================================================================

// O(N log N) — min XOR over any contiguous subarray, via sorted prefix XORs. Returns 0 if arr empty.
ll minSubarrayXor(const vector < ll >& arr) {
    int n = (int)arr.size();
    if (n == 0) return 0;

    vector < ll > prefix(n + 1);
    for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] ^ arr[i];

    sort(prefix.begin(), prefix.end());

    ll ans = LLONG_MAX;
    for (int i = 0; i < n; ++i) ans = min(ans, prefix[i] ^ prefix[i + 1]);
    return ans;
}


// ============================================================================
// SECTION 5 : BINARY TRIE — pair XOR between actual values (arr[i]^arr[j], prefix[i]^prefix[j])
// ============================================================================
struct BinaryTrie {
    struct Node {
        int child[2];
        Node() { child[0] = child[1] = -1; }
    };

    vector < Node > nodes;

    void init() { nodes.clear(); nodes.emplace_back(); }

    // O(lg) — insert an actual number
    void insert(ll x) {
        int cur = 0;
        for (int bit = lg - 1; bit >= 0; --bit) {
            int b = (x >> bit) & 1;
            if (nodes[cur].child[b] == -1) { nodes[cur].child[b] = (int)nodes.size(); nodes.emplace_back(); }
            cur = nodes[cur].child[b];
        }
    }

    // O(lg) — max XOR with x among inserted numbers
    ll maxXorWith(ll x) {
        int cur = 0;
        ll ans = 0;
        for (int bit = lg - 1; bit >= 0; --bit) {
            int b = (x >> bit) & 1;
            int want = b ^ 1;
            if (nodes[cur].child[want] != -1) { ans |= (1LL << bit); cur = nodes[cur].child[want]; }
            else cur = nodes[cur].child[b];
        }
        return ans;
    }

    // O(lg) — min XOR with x among inserted numbers
    ll minXorWith(ll x) {
        int cur = 0;
        ll ans = 0;
        for (int bit = lg - 1; bit >= 0; --bit) {
            int b = (x >> bit) & 1;
            if (nodes[cur].child[b] != -1) cur = nodes[cur].child[b];
            else { ans |= (1LL << bit); cur = nodes[cur].child[b ^ 1]; }
        }
        return ans;
    }

    // countLessThan removed — it was broken (empty if-branch, always returned 0).
    // Use CountedBinaryTrie::countLessThan below instead.
};


// ============================================================================
// SECTION 6 : MAXIMUM XOR PAIR — O(N*lg)
// ============================================================================
ll maxXorPair(const vector < ll >& arr) {
    if (arr.size() < 2) return 0;
    BinaryTrie trie; trie.init();
    trie.insert(arr[0]);
    ll ans = 0;
    for (int i = 1; i < (int)arr.size(); ++i) { ans = max(ans, trie.maxXorWith(arr[i])); trie.insert(arr[i]); }
    return ans;
}


// ============================================================================
// SECTION 7 : MINIMUM XOR PAIR — O(N log N), sort + adjacent compare
// ============================================================================
ll minXorPair(vector < ll > arr) {
    if (arr.size() < 2) return 0;
    sort(arr.begin(), arr.end());
    ll ans = LLONG_MAX;
    for (int i = 0; i + 1 < (int)arr.size(); ++i) ans = min(ans, arr[i] ^ arr[i + 1]);
    return ans;
}


// ============================================================================
// SECTION 8 : MAXIMUM XOR SUBARRAY — O(N*lg). Pair problem (prefix[i]^prefix[j]) -> use trie, not basis.
// ============================================================================
ll maxSubarrayXor(const vector < ll >& arr) {
    BinaryTrie trie; trie.init();
    trie.insert(0);
    ll prefix = 0, ans = 0;
    for (ll x : arr) {
        prefix ^= x;
        ans = max(ans, trie.maxXorWith(prefix));
        trie.insert(prefix);
    }
    return ans;
}


// ============================================================================
// SECTION 9 : MAXIMUM XOR PATH IN TREE — O(N*lg). rootXor[u]^rootXor[v] -> pair problem -> trie.
// Iterative DFS (fix: was recursive before, could stack-overflow on deep trees).
// ============================================================================
vector < ll > treeRootXor;

void dfsTreeXorIterative(int root, const vector < vector < pair < int, ll > > >& adj) {
    int n = (int)adj.size();
    treeRootXor.assign(n, 0);
    vector < int > parent(n, -1);
    vector < int > stk;
    stk.push_back(root);
    parent[root] = root;

    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        for (auto& [v, w] : adj[u]) {
            if (v == parent[u] && u != root) continue;
            if (v == u) continue;
            if (parent[v] != -1 && v != root) continue;
            if (v != root) { parent[v] = u; treeRootXor[v] = treeRootXor[u] ^ w; stk.push_back(v); }
        }
    }
}

ll maxXorPathInTree(int root, int n, const vector < vector < pair < int, ll > > >& adj) {
    dfsTreeXorIterative(root, adj);
    BinaryTrie trie; trie.init();
    ll ans = 0;
    trie.insert(treeRootXor[root]);
    for (int v = 0; v < n; ++v) {
        if (v == root) continue;
        ans = max(ans, trie.maxXorWith(treeRootXor[v]));
        trie.insert(treeRootXor[v]);
    }
    return ans;
}


// ============================================================================
// SECTION 10 : COUNTED BINARY TRIE — pair XOR queries with counting
// ============================================================================
struct CountedBinaryTrie {
    struct Node {
        int child[2];
        int cnt;
        Node() { child[0] = child[1] = -1; cnt = 0; }
    };

    vector < Node > nodes;

    void init() { nodes.clear(); nodes.emplace_back(); }

    // O(lg) — insert x, incrementing counters along the path
    void insert(ll x) {
        int cur = 0;
        nodes[cur].cnt++;
        for (int bit = lg - 1; bit >= 0; --bit) {
            int b = (x >> bit) & 1;
            if (nodes[cur].child[b] == -1) { nodes[cur].child[b] = (int)nodes.size(); nodes.emplace_back(); }
            cur = nodes[cur].child[b];
            nodes[cur].cnt++;
        }
    }

    // O(lg) — how many inserted y satisfy x ^ y < K
    ll countLessThan(ll x, ll K) {
        ll ans = 0;
        int cur = 0;
        for (int bit = lg - 1; bit >= 0 && cur != -1; --bit) {
            int xb = (x >> bit) & 1;
            int kb = (K >> bit) & 1;
            if (kb == 1) {
                int same = nodes[cur].child[xb];
                if (same != -1) ans += nodes[same].cnt;
                cur = nodes[cur].child[xb ^ 1];
            } else {
                cur = nodes[cur].child[xb];
            }
        }
        return ans;
    }
};

// O(N*lg) — number of pairs (i<j) with arr[i]^arr[j] < K
ll countPairsXorLessThanK(const vector < ll >& arr, ll K) {
    CountedBinaryTrie trie; trie.init();
    ll ans = 0;
    for (ll x : arr) { ans += trie.countLessThan(x, K); trie.insert(x); }
    return ans;
}


