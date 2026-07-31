#include "../Template.h"

/* Topic: Complete Segment Tree Beats
 * Description: Advanced Segment Tree supporting Range Chmin, Chmax, Add, Assign,
 *   Modulo, Bitwise AND, OR, XOR, and Point Updates efficiently.
 * Usage: SGTBeats st(n, a); 
 *        st.update_min(l, r, x); st.update_mod(l, r, x);
 *        st.update_and(l, r, x); st.update_or(l, r, x); st.update_xor(l, r, x);
 */

// 0-indexed, queries on half-open interval [l, r)
struct SGTBeats {
    const long long inf = 1e18; // Change data types to long long to prevent overflow
    int n, n0;
    vector<long long> max_v, smax_v, max_c;
    vector<long long> min_v, smin_v, min_c;
    vector<long long> sum, len, ladd, lval;
    vector<long long> same_bits, diff_bits; // Required for Bitwise Operations (AND, OR, XOR)

    SGTBeats(int n, int *a = nullptr) : n(n) {
        n0 = 1;
        while (n0 < n) n0 <<= 1;
        int sz = 4 * n0;
        max_v.resize(sz); smax_v.resize(sz); max_c.resize(sz);
        min_v.resize(sz); smin_v.resize(sz); min_c.resize(sz);
        sum.resize(sz); len.resize(sz); ladd.resize(sz); lval.resize(sz);
        same_bits.resize(sz); diff_bits.resize(sz);

        for (int i = 0; i < 2 * n0; ++i) ladd[i] = 0, lval[i] = inf;
        len[0] = n0;
        for (int i = 0; i < n0 - 1; ++i) len[2 * i + 1] = len[2 * i + 2] = (len[i] >> 1);

        for (int i = 0; i < n; ++i) {
            long long val = (a != nullptr ? a[i] : 0);
            max_v[n0 - 1 + i] = min_v[n0 - 1 + i] = sum[n0 - 1 + i] = val;
            same_bits[n0 - 1 + i] = val;
            diff_bits[n0 - 1 + i] = 0;
            smax_v[n0 - 1 + i] = -inf;
            smin_v[n0 - 1 + i] = inf;
            max_c[n0 - 1 + i] = min_c[n0 - 1 + i] = 1;
        }
        for (int i = n; i < n0; ++i) {
            max_v[n0 - 1 + i] = smax_v[n0 - 1 + i] = -inf;
            min_v[n0 - 1 + i] = smin_v[n0 - 1 + i] = inf;
            max_c[n0 - 1 + i] = min_c[n0 - 1 + i] = 0;
            same_bits[n0 - 1 + i] = diff_bits[n0 - 1 + i] = 0;
        }
        for (int i = n0 - 2; i >= 0; i--) update(i);
    }

    void update_node_max(int k, long long x) {
        sum[k] += (x - max_v[k]) * max_c[k];
        if (max_v[k] == min_v[k]) max_v[k] = min_v[k] = x;
        else if (max_v[k] == smin_v[k]) max_v[k] = smin_v[k] = x;
        else max_v[k] = x;
        if (lval[k] != inf && x < lval[k]) lval[k] = x;
    }

    void update_node_min(int k, long long x) {
        sum[k] += (x - min_v[k]) * min_c[k];
        if (max_v[k] == min_v[k]) max_v[k] = min_v[k] = x;
        else if (smax_v[k] == min_v[k]) min_v[k] = smax_v[k] = x;
        else min_v[k] = x;
        if (lval[k] != inf && lval[k] < x) lval[k] = x;
    }

    void push(int k) {
        if (n0 - 1 <= k) return;
        if (lval[k] != inf) {
            updateall(2 * k + 1, lval[k]);
            updateall(2 * k + 2, lval[k]);
            lval[k] = inf;
            return;
        }
        if (ladd[k] != 0) {
            addall(2 * k + 1, ladd[k]);
            addall(2 * k + 2, ladd[k]);
            ladd[k] = 0;
        }
        if (max_v[k] < max_v[2 * k + 1]) update_node_max(2 * k + 1, max_v[k]);
        if (min_v[2 * k + 1] < min_v[k]) update_node_min(2 * k + 1, min_v[k]);
        if (max_v[k] < max_v[2 * k + 2]) update_node_max(2 * k + 2, max_v[k]);
        if (min_v[2 * k + 2] < min_v[k]) update_node_min(2 * k + 2, min_v[k]);
    }

    void update(int k) {
        int l = 2 * k + 1, r = 2 * k + 2;
        sum[k] = sum[l] + sum[r];

        // Maintain Bitwise Information
        same_bits[k] = same_bits[l] & same_bits[r] & ~(diff_bits[l] | diff_bits[r]);
        diff_bits[k] = diff_bits[l] | diff_bits[r] | (same_bits[l] ^ same_bits[r]);

        // Maintain Max Values
        if (max_v[l] < max_v[r]) {
            max_v[k] = max_v[r];
            max_c[k] = max_c[r];
            smax_v[k] = max(max_v[l], smax_v[r]);
        } else if (max_v[l] > max_v[r]) {
            max_v[k] = max_v[l];
            max_c[k] = max_c[l];
            smax_v[k] = max(smax_v[l], max_v[r]);
        } else {
            max_v[k] = max_v[l];
            max_c[k] = max_c[l] + max_c[r];
            smax_v[k] = max(smax_v[l], smax_v[r]);
        }

        // Maintain Min Values
        if (min_v[l] < min_v[r]) {
            min_v[k] = min_v[l];
            min_c[k] = min_c[l];
            smin_v[k] = min(smin_v[l], min_v[r]);
        } else if (min_v[l] > min_v[r]) {
            min_v[k] = min_v[r];
            min_c[k] = min_c[r];
            smin_v[k] = min(min_v[l], smin_v[r]);
        } else {
            min_v[k] = min_v[l];
            min_c[k] = min_c[l] + min_c[r];
            smin_v[k] = min(smin_v[l], smin_v[r]);
        }
    }

    void addall(int k, long long x) {
        max_v[k] += x; if (smax_v[k] != -inf) smax_v[k] += x;
        min_v[k] += x; if (smin_v[k] != inf) smin_v[k] += x;
        sum[k] += len[k] * x;
        if (lval[k] != inf) lval[k] += x;
        else ladd[k] += x;
    }

    void updateall(int k, long long x) {
        max_v[k] = x; smax_v[k] = -inf;
        min_v[k] = x; smin_v[k] = inf;
        max_c[k] = min_c[k] = len[k];
        sum[k] = x * len[k];
        same_bits[k] = x; diff_bits[k] = 0;
        lval[k] = x; ladd[k] = 0;
    }

    // --- RECURSIVE IMPLEMENTATIONS ---

    void _update_min(long long x, int a, int b, int k, int l, int r) {
        if (b <= l || r <= a || max_v[k] <= x) return;
        if (a <= l && r <= b && smax_v[k] < x) {
            update_node_max(k, x);
            return;
        }
        push(k);
        int mid = (l + r) / 2;
        _update_min(x, a, b, 2 * k + 1, l, mid);
        _update_min(x, a, b, 2 * k + 2, mid, r);
        update(k);
    }

    void _update_max(long long x, int a, int b, int k, int l, int r) {
        if (b <= l || r <= a || x <= min_v[k]) return;
        if (a <= l && r <= b && x < smin_v[k]) {
            update_node_min(k, x);
            return;
        }
        push(k);
        int mid = (l + r) / 2;
        _update_max(x, a, b, 2 * k + 1, l, mid);
        _update_max(x, a, b, 2 * k + 2, mid, r);
        update(k);
    }

    void _update_mod(long long x, int a, int b, int k, int l, int r) {
        if (b <= l || r <= a || max_v[k] < x) return;
        if (l + 1 == r) {
            updateall(k, max_v[k] % x);
            return;
        }
        push(k);
        int mid = (l + r) / 2;
        _update_mod(x, a, b, 2 * k + 1, l, mid);
        _update_mod(x, a, b, 2 * k + 2, mid, r);
        update(k);
    }

    void _update_and(long long x, int a, int b, int k, int l, int r) {
        if (b <= l || r <= a || (same_bits[k] & ~x) == 0 && (diff_bits[k] & ~x) == 0) return;
        // Tag Condition: If all bits that x turns off (0s) are uniform across node k
        if (a <= l && r <= b && ((~x & diff_bits[k]) == 0)) {
            long long diff = same_bits[k] & ~x;
            addall(k, -diff);
            return;
        }
        push(k);
        int mid = (l + r) / 2;
        _update_and(x, a, b, 2 * k + 1, l, mid);
        _update_and(x, a, b, 2 * k + 2, mid, r);
        update(k);
    }

    void _update_or(long long x, int a, int b, int k, int l, int r) {
        if (b <= l || r <= a || (x & ~same_bits[k]) == 0 && (x & diff_bits[k]) == 0) return;
        // Tag Condition: If all bits that x turns on (1s) are uniform across node k
        if (a <= l && r <= b && ((x & diff_bits[k]) == 0)) {
            long long diff = x & ~same_bits[k];
            addall(k, diff);
            return;
        }
        push(k);
        int mid = (l + r) / 2;
        _update_or(x, a, b, 2 * k + 1, l, mid);
        _update_or(x, a, b, 2 * k + 2, mid, r);
        update(k);
    }

    void _update_xor(long long x, int a, int b, int k, int l, int r) {
        if (b <= l || r <= a || x == 0) return;
        if (l + 1 == r) {
            updateall(k, max_v[k] ^ x);
            return;
        }
        // Tag Condition: Active bits in x are uniform across range
        if (a <= l && r <= b && ((x & diff_bits[k]) == 0)) {
            long long same_on = same_bits[k] & x;
            long long same_off = ~same_bits[k] & x;
            addall(k, same_off - same_on);
            return;
        }
        push(k);
        int mid = (l + r) / 2;
        _update_xor(x, a, b, 2 * k + 1, l, mid);
        _update_xor(x, a, b, 2 * k + 2, mid, r);
        update(k);
    }

    void _add_val(long long x, int a, int b, int k, int l, int r) {
        if (b <= l || r <= a) return;
        if (a <= l && r <= b) { addall(k, x); return; }
        push(k);
        int mid = (l + r) / 2;
        _add_val(x, a, b, 2 * k + 1, l, mid);
        _add_val(x, a, b, 2 * k + 2, mid, r);
        update(k);
    }

    void _update_val(long long x, int a, int b, int k, int l, int r) {
        if (b <= l || r <= a) return;
        if (a <= l && r <= b) { updateall(k, x); return; }
        push(k);
        int mid = (l + r) / 2;
        _update_val(x, a, b, 2 * k + 1, l, mid);
        _update_val(x, a, b, 2 * k + 2, mid, r);
        update(k);
    }

    long long _query_max(int a, int b, int k, int l, int r) {
        if (b <= l || r <= a) return -inf;
        if (a <= l && r <= b) return max_v[k];
        push(k);
        int mid = (l + r) / 2;
        return max(_query_max(a, b, 2 * k + 1, l, mid), _query_max(a, b, 2 * k + 2, mid, r));
    }

    long long _query_min(int a, int b, int k, int l, int r) {
        if (b <= l || r <= a) return inf;
        if (a <= l && r <= b) return min_v[k];
        push(k);
        int mid = (l + r) / 2;
        return min(_query_min(a, b, 2 * k + 1, l, mid), _query_min(a, b, 2 * k + 2, mid, r));
    }

    long long _query_sum(int a, int b, int k, int l, int r) {
        if (b <= l || r <= a) return 0;
        if (a <= l && r <= b) return sum[k];
        push(k);
        int mid = (l + r) / 2;
        return _query_sum(a, b, 2 * k + 1, l, mid) + _query_sum(a, b, 2 * k + 2, mid, r);
    }

    // Range Bitwise AND Query: returns A[a] & A[a+1] & ... & A[b-1]
    long long _query_and(int a, int b, int k, int l, int r) {
        if (b <= l || r <= a) return -1LL; // All bits 1 (bitwise identity for AND)
        if (a <= l && r <= b) return same_bits[k];
        push(k);
        int mid = (l + r) / 2;
        return _query_and(a, b, 2 * k + 1, l, mid) & _query_and(a, b, 2 * k + 2, mid, r);
    }

    // Range Bitwise OR Query: returns A[a] | A[a+1] | ... | A[b-1]
    long long _query_or(int a, int b, int k, int l, int r) {
        if (b <= l || r <= a) return 0LL; // Bitwise identity for OR
        if (a <= l && r <= b) return same_bits[k] | diff_bits[k];
        push(k);
        int mid = (l + r) / 2;
        return _query_or(a, b, 2 * k + 1, l, mid) | _query_or(a, b, 2 * k + 2, mid, r);
    }

    // Range Bitwise XOR Query: returns A[a] ^ A[a+1] ^ ... ^ A[b-1]
    // Note: XOR query works directly when range length l..r is tracked or via leaf recursion
    long long _query_xor(int a, int b, int k, int l, int r) {
        if (b <= l || r <= a) return 0LL; // Bitwise identity for XOR
        if (l + 1 == r) return max_v[k];
        push(k);
        int mid = (l + r) / 2;
        return _query_xor(a, b, 2 * k + 1, l, mid) ^ _query_xor(a, b, 2 * k + 2, mid, r);
    }

    // --- PUBLIC INTERFACE ---

    void update_min(int a, int b, long long x) { _update_min(x, a, b, 0, 0, n0); }
    void update_max(int a, int b, long long x) { _update_max(x, a, b, 0, 0, n0); }
    void update_mod(int a, int b, long long x) { _update_mod(x, a, b, 0, 0, n0); }
    void update_and(int a, int b, long long x) { _update_and(x, a, b, 0, 0, n0); }
    void update_or(int a, int b, long long x)  { _update_or(x, a, b, 0, 0, n0); }
    void update_xor(int a, int b, long long x) { _update_xor(x, a, b, 0, 0, n0); }
    void add_val(int a, int b, long long x)    { _add_val(x, a, b, 0, 0, n0); }
    void update_val(int a, int b, long long x) { _update_val(x, a, b, 0, 0, n0); }
    void update_point(int idx, long long x)    { _update_val(x, idx, idx + 1, 0, 0, n0); }

    long long query_max(int a, int b) { return _query_max(a, b, 0, 0, n0); }
    long long query_min(int a, int b) { return _query_min(a, b, 0, 0, n0); }
    long long query_sum(int a, int b) { return _query_sum(a, b, 0, 0, n0); }
    long long query_and(int a, int b) { return _query_and(a, b, 0, 0, n0); }
    long long query_or(int a, int b)  { return _query_or(a, b, 0, 0, n0); }
    long long query_xor(int a, int b) { return _query_xor(a, b, 0, 0, n0); }
};