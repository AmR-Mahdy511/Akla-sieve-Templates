#include "../Template.h"

/* Topic: Sqrt Decomposition (Point Update + Range Sum Query)
 * Description: Data structure that splits the array into blocks of size ~sqrt(N).
 *              Supports point updates and range queries in O(sqrt(N)) time.
 *              Uses 0-based indexing and closed ranges [l, r].
 * Complexities: Build: O(N) | Update: O(1) | Query: O(sqrt(N)) | Space: O(N)
 * Usage: 
 *   SqrtDecomposition sq(n, a); // Initialize with size 'n' and array 'a'
 *   sq.update(idx, val);        // Set element at 'idx' to 'val'
 *   sq.query(l, r);             // Get range sum in interval [l, r]
 */

class SqrtDecomposition {
private:
    int n;
    int SQ;
    vector<int> blk;
    vector<int> a;

    void build() {
        for (int i = 0; i < n; i++) {
            blk[i / SQ] += a[i]; // Change identity/operation here (e.g. sum, min, max)
        }
    }

public:
    SqrtDecomposition(int n, const vector<int>& a) {
        this->n = n;
        this->a = a;
        this->SQ = sqrt(n) + 1;
        blk.assign(SQ + 1, 0); // Assign neutral element (0 for sum, INF for min)
        build();
    }

    // Point Update: O(1)
    void update(int idx, int val)
    {
        int b_idx = idx / SQ;
        blk[b_idx] -= a[idx]; // Remove old value
        blk[b_idx] += val;    // Add new value
        a[idx] = val;
    }

    // Range Query: O(sqrt(N)) over closed interval [l, r]
    int query(int l, int r) {
        int res = 0; // Change neutral element if using Min (INF) / Max (-INF) / GCD (0)
        
        while (l <= r) {
            // If at the start of a full block and block ends before or at 'r'
            if (l % SQ == 0 && l + SQ - 1 <= r) {
                res += blk[l / SQ]; // Process entire block
                l += SQ;
            } else {
                res += a[l];        // Process single elements on boundaries
                l++;
            }
        }
        return res;
    }
};