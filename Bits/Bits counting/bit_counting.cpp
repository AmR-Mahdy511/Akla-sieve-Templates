#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define int long long

/*
Time  : O(1)
Space : O(1)
Use   : Counts how many numbers in [0, n] have bit 'bit' set.
*/
int count_set_bit_at_pos(int n, int bit)
{
    if(n < 0) return 0;

    int block = 1LL << (bit + 1);
    int half = 1LL << bit;

    int cnt = ((n + 1) / block) * half;
    int rem = (n + 1) % block;

    cnt += max(0LL, rem - half);

    return cnt;
}

/*
Time  : O(1)
Space : O(1)
Use   : Counts how many numbers in [l, r] have bit 'bit' set.
*/
int count_set_bit_at_pos_range(int l, int r, int bit)
{
    return count_set_bit_at_pos(r, bit)
         - count_set_bit_at_pos(l - 1, bit);
}

/*
Time  : O(bits)
Space : O(1)
Use   : Sum of popcount(i) for all i in [0, n].
        Useful in digit/bit DP style problems.
*/
int sum_of_popcounts_up_to(int n)
{
    int total = 0;

    for(int bit = 0; (1LL << bit) <= n; bit++)
        total += count_set_bit_at_pos(n, bit);

    return total;
}
