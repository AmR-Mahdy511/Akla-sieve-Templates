#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define int long long
#define all(v) v.begin(), v.end()

/*
Time  : O(number of digits)
Space : O(number of digits)
Use   : Converts a number directly from one base to another.
        Supports bases from 2 to 36.

        Example:
        base_convert("1011", 2, 16) -> "B"
        base_convert("FF", 16, 2)    -> "11111111"
*/
string base_convert(string s, int from_base, int to_base)
{
    // Convert input to decimal.
    int decimal = 0;

    for(char c : s)
    {
        int digit;

        if(c >= '0' && c <= '9')
            digit = c - '0';
        else if(c >= 'A' && c <= 'Z')
            digit = c - 'A' + 10;
        else
            digit = c - 'a' + 10;

        decimal = decimal * from_base + digit;
    }

    // Convert decimal to target base.
    if(decimal == 0)
        return "0";

    string res;

    while(decimal)
    {
        int digit = decimal % to_base;

        if(digit < 10)
            res += char('0' + digit);
        else
            res += char('A' + digit - 10);

        decimal /= to_base;
    }

    reverse(all(res));

    return res;
}

/*
Time  : O(bits)
Space : O(bits)
Use   : Converts a non-negative integer n to its binary
        Gray code representation.
*/
int to_gray_code(int n)
{
    return n ^ (n >> 1);
}

/*
Time  : O(log n)
Space : O(1)
Use   : Converts a Gray code value back to the original number.
*/
int from_gray_code(int g)
{
    int n = 0;

    for(; g; g >>= 1)
        n ^= g;

    return n;
}
