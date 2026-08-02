#include <bits/stdc++.h>
using namespace std;

int double_comp(double a, double b)
{
    if(fabsl(a - b) < 1e-9){
        return 0;
    }else{
        if(a < b) return -1;
        else return 1;
    }
}