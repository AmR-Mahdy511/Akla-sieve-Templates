#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define int long long

/*
Time  : O(1)
Space : O(1)
Use   : Sets bit 'bit' in n to 1.
*/
int set_bit(int n, int bit)
{
    return n | (1LL << bit);
}

/*
Time  : O(1)
Space : O(1)
Use   : Checks whether bit 'bit' is set in n.
*/
bool is_set(int n, int bit)
{
    return (n >> bit) & 1LL;
}

/*
Time  : O(1)
Space : O(1)
Use   : Flips bit 'bit' in n.
*/
int flip_bit(int n, int bit)
{
    return n ^ (1LL << bit);
}

/*
Time  : O(1)
Space : O(1)
Use   : Clears bit 'bit' in n.
*/
int clear_bit(int n, int bit)
{
    return n & ~(1LL << bit);
}

/*
Time  : O(1)
Space : O(1)
Use   : Keeps only the lowest set bit.
        Example: 12 (1100) -> 4 (0100).
*/
int isolate_lowest_set_bit(int n)
{
    return n & -n;
}

/*
Time  : O(1)
Space : O(1)
Use   : Removes the lowest set bit.
        Example: 12 (1100) -> 8 (1000).
*/
int clear_lowest_set_bit(int n)
{
    return n & (n - 1);
}

/*
Time  : O(1)
Space : O(1)
Use   : Checks whether n is a power of two.
*/
bool is_power_of_two(int n)
{
    return n > 0 && !(n & (n - 1));
}

/*
Time  : O(1)
Space : O(1)
Use   : Returns the number of set bits in n.
*/
int count_set_bits(int n)
{
    return __builtin_popcountll(n);
}

/*
Time  : O(1)
Space : O(1)
Use   : Returns the value of the most significant set bit.
        Example: 13 (1101) -> 8 (1000).
*/
int msb(int n)
{
    if(n == 0) return 0;
    return 1LL << (63 - __builtin_clzll(n));
}

/*
Time  : O(1)
Space : O(1)
Use   : Returns the smallest power of two >= n.
        Example: 5 -> 8, 8 -> 8.
*/
int next_power_of_two(int n)
{
    if(n <= 1) return 1;
    return 1LL << (64 - __builtin_clzll(n - 1));
}

/*
Time  : O(1)
Space : O(1)
Use   : Swaps two bits (positions i and j) in n.
*/
int swap_bits(int n, int i, int j)
{
    if(is_set(n, i) != is_set(n, j))
    {
        n = flip_bit(n, i);
        n = flip_bit(n, j);
    }

    return n;
}

/*
Time  : O(1)
Space : O(1)
Use   : Reverses the lowest 'bits' bits of n.
        Example: reverse_bits(0b1011, 4) -> 0b1101.
*/
int reverse_bits(int n, int bits)
{
    int res = 0;

    for(int i = 0; i < bits; i++)
    {
        if(is_set(n, i))
            res |= (1LL << (bits - 1 - i));
    }

    return res;
}
