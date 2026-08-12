#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define int long long

/*
Time  : O(n * 2^n)
Space : O(1) extra
Use   : f[mask] becomes the sum of f[sub]
        over all submasks sub of mask (Sum over Subsets DP).
*/
void sum_over_subsets(vector<int>& f, int n)
{
    for(int bit = 0; bit < n; bit++)
    {
        for(int mask = 0; mask < (1LL << n); mask++)
        {
            if(mask & (1LL << bit))
                f[mask] += f[mask ^ (1LL << bit)];
        }
    }
}
