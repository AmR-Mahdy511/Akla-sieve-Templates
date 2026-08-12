#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define int long long

/*
Time  : O(1)
Space : O(1)
Use   : XOR of all numbers from 1 to n.
*/
int xor_up_to(int n)
{
    if(n < 0) return 0;

    if(n % 4 == 0) return n;
    if(n % 4 == 1) return 1;
    if(n % 4 == 2) return n + 1;

    return 0;
}

/*
Time  : O(1)
Space : O(1)
Use   : XOR of all numbers in [l, r].
*/
int xor_range(int l, int r)
{
    return xor_up_to(r) ^ xor_up_to(l - 1);
}

/*
Time  : O(log(max(l,r)))
Space : O(1)
Use   : AND of all numbers in [l, r].
        (Only the common prefix bits of l and r survive.)
*/
int and_range(int l, int r)
{
    int shift = 0;

    while(l != r)
    {
        l >>= 1;
        r >>= 1;
        shift++;
    }

    return l << shift;
}

/*
Time  : O(log(max(l,r)))
Space : O(1)
Use   : OR of all numbers in [l, r].
        (Any bit that can change within the range gets set.)
*/
int or_range(int l, int r)
{
    if(l == r) return l;

    int msb_diff = 63 - __builtin_clzll(l ^ r);

    return l | ((1LL << (msb_diff + 1)) - 1);
}
