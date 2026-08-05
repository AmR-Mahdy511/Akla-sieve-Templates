#include <bits/stdc++.h>
using namespace std;

int main() {
    // -------------------------------------------------------------
    // TYPE CONVERSIONS & STRING UTILITIES
    // -------------------------------------------------------------

    // Goal: Converts numerical values (int, long long, float, double, etc.) into a string.
    // Time Complexity: O(Number of Digits)
    int number = 1337;
    string str_number = to_string(number);
    cout << "to_string: " << str_number + " is now a string";

    // Goal: Converts a string containing numeric digits into an integer (stoi for int, stoll for long long).
    // Time Complexity: O(Length of String)
    string str_int = "42";
    int num = stoi(str_int);
    cout << "stoi: " << num + 10;

    // Goal: Converts a string into a floating-point number (stof for float, stod for double).
    // Time Complexity: O(Length of String)
    string str_double = "3.14159";
    double pi = stod(str_double);
    cout << "stod: " << pi * 2.0;

    // Goal: Stream-based conversion between types, string parsing, or tokenizing space-separated strings.
    // Time Complexity: O(Length of String)
    string text = "100 200 300";
    stringstream ss(text);
    int a, b, c;
    ss >> a >> b >> c;
    cout << "stringstream sum: " << (a + b + c);

    // Goal: Converts a C-style string (const char*) to an integer.
    // Time Complexity: O(Length of String)
    const char* cstr = "999";
    int c_num = atoi(cstr);
    cout << "atoi: " << c_num;

    // Goal: Converts a single digit character ('0'-'9') directly to its integer value using ASCII arithmetic.
    // Time Complexity: O(1)
    char digit_char = '7';
    int digit_int = digit_char - '0';
    cout << "char to int: " << digit_int * 3;

    // Goal: Converts a single integer digit (0-9) to its corresponding char character using ASCII arithmetic.
    // Time Complexity: O(1)
    int val = 5;
    char val_char = val + '0';
    cout << "int to char: " << val_char;

    // -------------------------------------------------------------
    // SEARCHING & BOUNDARIES (Requires sorted ranges for binary operations)
    // -------------------------------------------------------------

    vector<int> sorted_v = {10, 20, 30, 30, 30, 40, 50};

    // Goal: Checks if a value exists in a sorted container; returns true or false.
    // Time Complexity: O(log N)
    bool exists = binary_search(sorted_v.begin(), sorted_v.end(), 30);
    cout << "binary_search (30 exists): " << boolalpha << exists;

    // Goal: Returns an iterator to the first element that is greater than or equal to (>=) the given value.
    // Time Complexity: O(log N)
    auto lb_it = lower_bound(sorted_v.begin(), sorted_v.end(), 30);
    cout << "lower_bound (>= 30): Index " << (lb_it - sorted_v.begin()) << ", Value " << *lb_it;

    // Goal: Returns an iterator to the first element that is strictly greater than (>) the given value.
    // Time Complexity: O(log N)
    auto ub_it = upper_bound(sorted_v.begin(), sorted_v.end(), 30);
    cout << "upper_bound (> 30): Index " << (ub_it - sorted_v.begin()) << ", Value " << *ub_it;

    // Goal: Performs a linear search for the first occurrence of a target value in any container.
    // Time Complexity: O(N)
    auto find_it = find(sorted_v.begin(), sorted_v.end(), 40);
    if (find_it != sorted_v.end()) {
        cout << "find (40 found): Index " << (find_it - sorted_v.begin());
    }

    // Goal: Searches for the first occurrence of a sub-sequence (pattern) within a range.
    // Time Complexity: O(N * M) where N is sequence length and M is pattern length
    vector<int> pattern = {30, 30};
    auto search_it = search(sorted_v.begin(), sorted_v.end(), pattern.begin(), pattern.end());
    if (search_it != sorted_v.end()) {
        cout << "search (pattern {30, 30} found at Index): " << (search_it - sorted_v.begin());
    }

    // -------------------------------------------------------------
    // SORTING & REARRANGING
    // -------------------------------------------------------------

    vector<int> unsorted_v = {5, 2, 9, 1, 5, 6};

    // Goal: Sorts elements in ascending order.
    // Time Complexity: O(N log N)
    sort(unsorted_v.begin(), unsorted_v.end());
    cout << "sort (ascending): ";
    for (int x : unsorted_v) cout << x << " ";

    // Goal: Sorts elements in descending order using greater<T>() comparator.
    // Time Complexity: O(N log N)
    sort(unsorted_v.begin(), unsorted_v.end(), greater<int>());
    cout << "sort (descending): ";
    for (int x : unsorted_v) cout << x << " ";

    // Goal: Reverses the order of elements in a range.
    // Time Complexity: O(N)
    reverse(unsorted_v.begin(), unsorted_v.end());
    cout << "reverse: ";
    for (int x : unsorted_v) cout << x << " ";

    // Goal: Rotates elements left so that the element at 'middle' becomes the new first element.
    // Time Complexity: O(N)
    rotate(unsorted_v.begin(), unsorted_v.begin() + 2, unsorted_v.end());
    cout << "rotate (middle at idx 2): ";
    for (int x : unsorted_v) cout << x << " ";

    // -------------------------------------------------------------
    // MODIFYING & CLEANING
    // -------------------------------------------------------------

    vector<int> dup_v = {1, 2, 2, 3, 3, 3, 4, 1};

    // Goal: Removes CONSECUTIVE duplicates and returns new logical end iterator; used with erase() to resize.
    // Time Complexity: O(N) (requires prior O(N log N) sort to remove ALL duplicates)
    sort(dup_v.begin(), dup_v.end());
    dup_v.erase(unique(dup_v.begin(), dup_v.end()), dup_v.end());
    cout << "unique + erase: ";
    for (int x : dup_v) cout << x << " ";

    // Goal: Fills a range with a specified value.
    // Time Complexity: O(N)
    vector<int> fill_v(5);
    fill(fill_v.begin(), fill_v.end(), -1);
    cout << "fill (-1): ";
    for (int x : fill_v) cout << x << " ";

    // Goal: Inserts elements or ranges at a specific position by shifting existing elements.
    // Time Complexity: O(N) for vector due to element shifts
    fill_v.insert(fill_v.begin() + 2, 99);
    cout << "insert (99 at idx 2): ";
    for (int x : fill_v) cout << x << " ";

    // -------------------------------------------------------------
    // PERMUTATIONS
    // -------------------------------------------------------------

    vector<int> perm = {1, 2, 3};

    // Goal: Transforms range to the lexicographically next greater permutation; returns false at last permutation.
    // Time Complexity: O(N) per step; O(N * N!) to generate all permutations
    cout << "next_permutation sequence:" << endl;
    do {
        cout << "  ";
        for (int x : perm) cout << x << " ";
        cout << endl;
    } while (next_permutation(perm.begin(), perm.end()));

    // -------------------------------------------------------------
    // MIN / MAX OPERATIONS
    // -------------------------------------------------------------

    int x = 15, y = 42, z = 7;

    // Goal: Returns the minimum/maximum of two values or an initializer list.
    // Time Complexity: O(1) for two values, O(N) for initializer list
    cout << "min(x, y): " << min(x, y) << endl;
    cout << "max({x, y, z}): " << max({x, y, z});

    vector<int> arr = {14, 2, 88, 45, 2};

    // Goal: Returns an iterator pointing to the smallest element in a range.
    // Time Complexity: O(N)
    auto min_it = min_element(arr.begin(), arr.end());
    cout << "min_element: Value " << *min_it << " at Index " << (min_it - arr.begin());

    // Goal: Returns an iterator pointing to the largest element in a range.
    // Time Complexity: O(N)
    auto max_it = max_element(arr.begin(), arr.end());
    cout << "max_element: Value " << *max_it << " at Index " << (max_it - arr.begin());

    // Goal: Returns a pair of iterators (min, max) in a single pass.
    // Time Complexity: O(N)
    auto p = minmax_element(arr.begin(), arr.end());
    cout << "minmax_element: Min " << *p.first << ", Max " << *p.second;

    // -------------------------------------------------------------
    // NUMERIC ALGORITHMS (<numeric>)
    // -------------------------------------------------------------

    vector<int> nums = {10, 20, 30, 40};

    // Goal: Computes the sum of elements in a range plus an initial value (use 0LL for long long sum).
    // Time Complexity: O(N)
    long long total_sum = accumulate(nums.begin(), nums.end(), 0LL);
    cout << "accumulate sum: " << total_sum;

    // Goal: Computes Greatest Common Divisor (gcd) and Least Common Multiple (lcm) between two numbers.
    // Time Complexity: O(log(min(A, B)))
    cout << "gcd(12, 18): " << gcd(12, 18) << endl;
    cout << "lcm(12, 18): " << lcm(12, 18);

    // Goal: Fills a range with sequentially increasing values starting from start_val.
    // Time Complexity: O(N)
    vector<int> seq(5);
    iota(seq.begin(), seq.end(), 1); // Fills with 1, 2, 3, 4, 5
    cout << "iota (start 1): ";
    for (int n : seq) cout << n << " ";

    // -------------------------------------------------------------
    // COUNTING & CONDITIONS
    // -------------------------------------------------------------

    vector<int> data = {1, 2, 2, 3, 4, 2, 5};

    // Goal: Counts the number of elements in a range equal to a given value.
    // Time Complexity: O(N)
    int twos = count(data.begin(), data.end(), 2);
    cout << "count (occurrences of 2): " << twos;

    // Goal: Counts elements that satisfy a custom predicate condition (lambda expression).
    // Time Complexity: O(N)
    int evens = count_if(data.begin(), data.end(), [](int val) { return val % 2 == 0; });
    cout << "count_if (even numbers): " << evens;

    // Goal: Checks if ALL elements in a range satisfy a condition.
    // Time Complexity: O(N) worst-case
    bool all_pos = all_of(data.begin(), data.end(), [](int val) { return val > 0; });
    cout << "all_of (> 0): " << boolalpha << all_pos;

    // Goal: Checks if AT LEAST ONE element in a range satisfies a condition.
    // Time Complexity: O(N) worst-case
    bool any_gt_four = any_of(data.begin(), data.end(), [](int val) { return val > 4; });
    cout << "any_of (> 4): " << boolalpha << any_gt_four;

    return 0;
}