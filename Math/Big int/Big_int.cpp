#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define int long long
#define ull unsigned long long
#define ld long double
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
const int Mod = 1e9 + 7 , Max = 1e7 + 5;

struct BigInt {
    const int BASE = 1000000000;
    vector<int> v;

    BigInt() {}
    BigInt(long long val) { *this = val; }
    BigInt(const string &s) { *this = s; }

    bool zero() const { return v.empty(); }

    BigInt& operator = (long long val) {
        v.clear();
        while (val) { v.push_back(val % BASE); val /= BASE; }
        return *this;
    }
    BigInt& operator = (const string &s) {
        *this = 0LL;
        for (char ch : s) *this = *this * 10 + (ch - '0');
        return *this;
    }

    bool operator < (const BigInt &a) const {
        if (v.size() != a.v.size()) return v.size() < a.v.size();
        for (int i = (int)v.size() - 1; i >= 0; i--)
            if (v[i] != a.v[i]) return v[i] < a.v[i];
        return false;
    }
    bool operator > (const BigInt &a) const { return a < *this; }
    bool operator == (const BigInt &a) const { return !(*this < a) && !(a < *this); }

    BigInt operator + (const BigInt &a) const {
        BigInt res = *this;
        int i = 0, carry = 0;
        while (i < (int)a.v.size() || carry) {
            if (i < (int)a.v.size()) carry += a.v[i];
            if (i == (int)res.v.size()) res.v.push_back(0);
            res.v[i] += carry;
            carry = res.v[i] / BASE;
            res.v[i] %= BASE;
            i++;
        }
        return res;
    }
    BigInt& operator += (const BigInt &a) { *this = *this + a; return *this; }

    BigInt operator * (const BigInt &a) const {
        BigInt res;
        if (zero() || a.zero()) return res;
        res.v.assign(v.size() + a.v.size(), 0);
        for (int i = 0; i < (int)v.size(); i++) {
            long long carry = 0;
            for (int j = 0; carry || j < (int)a.v.size(); j++) {
                long long cur = res.v[i + j] + carry + 1LL * v[i] * (j < (int)a.v.size() ? a.v[j] : 0);
                res.v[i + j] = cur % BASE;
                carry = cur / BASE;
            }
        }
        while (!res.v.empty() && res.v.back() == 0) res.v.pop_back();
        return res;
    }
    BigInt& operator *= (const BigInt &a) { *this = *this * a; return *this; }

    BigInt operator / (long long a) const {
        BigInt res = *this;
        long long carry = 0;
        for (int i = (int)res.v.size() - 1; i >= 0; i--) {
            long long cur = res.v[i] + carry * BASE;
            res.v[i] = cur / a;
            carry = cur % a;
        }
        while (!res.v.empty() && res.v.back() == 0) res.v.pop_back();
        return res;
    }

    long long operator % (long long a) const {
        long long res = 0;
        for (int i = (int)v.size() - 1; i >= 0; i--)
            res = (res * BASE + v[i]) % a;
        return res;
    }

    friend ostream& operator << (ostream &out, const BigInt &a) {
        out << (a.zero() ? 0 : a.v.back());
        for (int i = (int)a.v.size() - 2; i >= 0; i--)
            out << setfill('0') << setw(9) << a.v[i];
        return out;
    }
    friend istream& operator >> (istream &in, BigInt &a) {
        string s; in >> s; a = s;
        return in;
    }
};
/*
  BigInt a, b;
  cin >> a >> b;
  cout << a + b << "\n";
  cout << a * b << "\n";
  cout << (a < b) << "\n";
  cout << (a % 1000000007LL) << "\n";
*/