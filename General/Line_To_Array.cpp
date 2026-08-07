#include <bits/stdc++.h>
using namespace std;

vector<int> parseLineToArray(const string &line)
{
    stringstream ss(line);
    int num;
    vector<int> res;
    while (ss >> num)
    {
        res.push_back(num);
    }
    return res;
}
