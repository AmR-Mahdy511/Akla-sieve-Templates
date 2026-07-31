#include "../Template.h"

/*
- Topic       : Mo's Algorithm (Offline Range Queries Optimization via Block Decomposition)
- Description : Answers range queries Q on a static array in O((N + Q) * sqrt(N)) by ordering queries 
                so the [l, r] pointers travel a minimal distance.
                
- Complexities: Time: O((N + Q) * sqrt(N)) | Space: O(N + Q + Max_Value)

- Usage Checklist for Contests:
    1. Set `SQ = ceil(sqrt(N))` (~175 for N = 30000).
    2. Set `S` to max element value + 5 (or use Coordinate Compression if A[i] > 1e6).
    3. Modify `add(idx)` and `remove(idx)` functions to update global `res` according to problem:
       - Distinct count (Current template)
       - Frequency of element frequencies (e.g., Mode / Most Frequent)
       - Subarray XOR / Sum properties
    4. Pass 0-based range [l, r] to Query struct.
    5. Call `MO_process()` and print `ans[i]`.

*/

// number of unique elements in subarray [l, r]
// note that everything isn't changable 
// add , remove, consts line N, SQ is the only thing that will change

const int N = 3e4 + 5, SQ = 175, M = 2e5 + 5, S = 1e6 + 6;
int n, q, res = 0;
int vis[S];
vector<int> a;

struct Query
{
    int l, r, q_idx, blk_idx;
    Query(){}
    Query(int l, int r, int q_idx)
    {
        this->l = l;
        this->r = r;
        this->q_idx = q_idx;
        blk_idx = l / SQ;
    }

    bool operator<(const Query & Q) const 
    {
        if(blk_idx != Q.blk_idx)
        {
            return blk_idx < Q.blk_idx;    
        }
        return r < Q.r;
    } 
};

Query qu[M];
int ans[M];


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

void MO_process()
{
    sort(qu, qu + q);
    int l = 0, r = -1;
    for(int i = 0; i < q; i++)
    {
        while(l > qu[i].l) add(--l);
        while(r < qu[i].r) add(++r);

        while(l < qu[i].l) remove(l++);
        while(r > qu[i].r) remove(r--);
        ans[qu[i].q_idx] = res;
    }
    while(r >= l) remove(r--); // to avoid reset vis array in main if problem contains test cases.
}


void solve()
{
    cin >> n;
    a.resize(n);
    for(int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    cin >> q;
    for(int i = 0; i < q; i++)
    {
        int l, r; cin >> l >> r;
        l--, r--;
        qu[i] = Query(l, r, i);
    }
    MO_process();
    for(int i = 0; i < q; i++)
    {
        cout << ans[i] << nl;
    }
}

signed main()
{
    ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
    int tc = 1;
    //cin >> tc;
    while (tc--)
    {
        solve();
        if(tc) cout << nl;
    }
    return 0;
}