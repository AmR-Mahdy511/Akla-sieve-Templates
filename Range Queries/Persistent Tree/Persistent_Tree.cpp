#include "../Template.h"

/*
================================================================================
  PERSISTENT SEGMENT TREE (PST) TEMPLATE
================================================================================
  
  * 1-indexed for element positions / frequency ranges.
  * 0-indexed for version management (root pointers).
  * Supports Versioning, Range Queries, Dynamic Updates, and Persistent Operations.
  
  * Time Complexity:
      - Build: O(N log(MAXV))
      - Update: O(log(MAXV)) per update (Creates O(log(MAXV)) new nodes)
      - Query / K-th / Count: O(log(MAXV)) per query
  * Memory Complexity: O(N + Q log(MAXV)) nodes.

  ------------------------------------------------------------------------------
  HOW TO USE
  ------------------------------------------------------------------------------
  1. Initialization:
        PST pst(N, min_val, max_val);
     - `N`: Number of elements.
     - `min_val`, `max_val`: Range of VALUES or INDICES tracked by the PST.
     - Example for range [1, N]: PST pst(n, 1, n);

  2. Building initial version (Version 0):
        vector<int> nums(n); // Array values or frequencies
        pst.build(nums);

  3. Updating & Creating New Versions:
     - Add a new version with an updated value at `idx`:
         pst.update(idx, val); // Pushes new root version to `roots`
     - Modify an existing version directly:
         pst.update_version(idx, val, version_id);

  4. Queries on Specific Versions:
     - Range Sum Query on version V:
         int total_sum = pst.query(l, r, version_id);
         
     - K-th Smallest Element in range of versions [L, R]:
         int val = pst.kth(l, r, k); // 1-indexed range of versions
         
     - Count of elements > K in range of versions [L, R]:
         int count = pst.count_greater(l, r, k);

  ------------------------------------------------------------------------------
  COMMON PROBLEMS:
  ------------------------------------------------------------------------------
  1. Range K-th Smallest Element in Static Array (Persistent Frequency Tree).
  2. Queries on Past Versions (Rollback / Time Travel queries).
  3. Range Distinct Elements / Offline & Online Queries.
  4. Trees & Graphs: Path Queries using PST (Root-to-Node PST + LCA).
  5. 2D Range Counting & Subsegment Analysis with point updates.
================================================================================
*/

class PST
{
private:
    struct Node
    {
        int val;
        Node *left, *right;

        Node(int val = 0)
        {
            this->val = val;
            left = right = nullptr;
        }

        Node(Node *node, Node *l = nullptr, Node *r = nullptr)
        {
            val = node ? node->val : 0;
            left = l ? l : (node ? node->left : nullptr);
            right = r ? r : (node ? node->right : nullptr);
        }
    };

    vector<Node *> roots;
    int n;
    int Lx, Rx;

    // Recursively builds the base Segment Tree
    Node *build(const vector<int> &nums, int lx, int rx)
    {
        if (lx == rx)
            return new Node(nums[lx - 1]);

        int mid = lx + (rx - lx) / 2;

        Node *L = build(nums, lx, mid);
        Node *R = build(nums, mid + 1, rx);

        return new Node(merge(L, R), L, R);
    }

    // Combines left and right child results
    Node *merge(Node *l, Node *r)
    {
        Node *node = new Node();
        node->val = (l ? l->val : 0) + (r ? r->val : 0);
        return node;
    }

    // Creates new paths along the updated index while preserving old nodes
    Node *update(Node *root, int idx, int val, int lx, int rx)
    {
        if (idx < lx || idx > rx)
            return root;

        if (lx == rx)
            return new Node((root ? root->val : 0) + val);

        int mid = lx + (rx - lx) / 2;
        Node *L = update(root ? root->left : nullptr, idx, val, lx, mid);
        Node *R = update(root ? root->right : nullptr, idx, val, mid + 1, rx);

        return new Node(merge(L, R), L, R);
    }

    // Standard Range Query on a single PST version
    Node *query(Node *root, int l, int r, int lx, int rx)
    {
        if (!root || r < lx || l > rx)
            return new Node();

        if (lx >= l && rx <= r)
            return root;

        int mid = lx + (rx - lx) / 2;
        Node *L = query(root->left, l, r, lx, mid);
        Node *R = query(root->right, l, r, mid + 1, rx);

        return merge(L, R);
    }

    // Counts number of elements strictly greater than k across versions [l, r]
    int count_greater(Node *l, Node *r, int k, int lx, int rx)
    {
        if (!r) return 0;
        int l_val = l ? l->val : 0;
        int r_val = r ? r->val : 0;

        if (k < lx)
            return r_val - l_val;

        if (k >= rx)
            return 0;

        int mid = lx + (rx - lx) / 2;

        return count_greater(l ? l->left : nullptr, r ? r->left : nullptr, k, lx, mid) +
               count_greater(l ? l->right : nullptr, r ? r->right : nullptr, k, mid + 1, rx);
    }

    // Finds the value/index of the k-th smallest element between versions l-1 and r
    int kth(Node *l, Node *r, int k, int lx, int rx)
    {
        if (lx == rx)
            return lx;

        int mid = lx + (rx - lx) / 2;
        int left_r_val = (r && r->left) ? r->left->val : 0;
        int left_l_val = (l && l->left) ? l->left->val : 0;
        int count = left_r_val - left_l_val; // Elements in left subtree between versions

        if (count >= k)
            return kth(l ? l->left : nullptr, r ? r->left : nullptr, k, lx, mid);
        else
            return kth(l ? l->right : nullptr, r ? r->right : nullptr, k - count, mid + 1, rx);
    }

public:
    PST(int n = 0, int lx = -1e9, int rx = 1e9) : n(n), Lx(lx), Rx(rx) {}

     // use build if the nums represents the frequency of the elements
    // and the elements are in the range [1, n]
    void build(const vector<int> &nums) 
    { 
        roots.push_back(build(nums, Lx, Rx)); 
    }

    void update(int idx, int val) 
    { 
        Node *prev = roots.empty() ? nullptr : roots.back();
        roots.push_back(update(prev, idx, val, Lx, Rx)); 
    }
    
    void update_version(int idx, int val, int version) 
    { 
        roots[version] = update(roots[version], idx, val, Lx, Rx); 
    }

    // roots is 0-based (use k - 1 not k)
    int query(const int l, const int r, const int version) 
    { 
        return query(roots[version], l, r, Lx, Rx)->val; 
    }

     // clones a version and pushes it into PST
    void clone(const int version) 
    { 
        roots.push_back(roots[version]); 
    }

    // count the number of elements greater than k in the range [l, r]
    int count_greater(int l, int r, int k) 
    { 
        return count_greater(roots[l - 1], roots[r], k, Lx, Rx); 
    }

    // find index of the k-th smallest element in the range [l, r]
    int kth(int l, int r, int k) 
    { 
        return kth(roots[l - 1], roots[r], k, Lx, Rx); 
    }
};