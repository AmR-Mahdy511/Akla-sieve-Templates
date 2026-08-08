#include <bits/stdc++.h>
using namespace std;
#define EPS 1e-9

typedef long double ld;
typedef ld T;
typedef complex<T> pt;
#define x real()
#define y imag()

/* ==== Dependencies (copied) ==== */

T sq(pt p){
    return p.x * p.x + p.y * p.y;
}

T cross(pt v, pt w){
    return v.x * w.y - v.y * w.x;
}

T orient(pt a, pt b, pt c){
    return cross(b - a, c - a);
}

/* ==== Convex Hull section ==== */

/*
Time  : O(N log N)  (dominated by the polar-angle sort)
Space : O(N)
Use   : Builds the convex hull (CCW order) of a set of points using Graham's scan.
Need  : cross(v, w), sq(p), orient(a, b, c)
*/
vector<pt> convexHull(vector<pt> pts)
{
    int n = pts.size();
    if (n < 2) return pts;
    // first we need (x,y) y is lowest (if y1 == y2 ==> take lowest x)
    int idx = 0;
    for (int i = 1; i < n; i++) {
        if ((pts[i].y < pts[idx].y) or (pts[i].y == pts[idx].y and pts[i].x < pts[idx].x)) {
            idx = i;
        }
    }
    swap(pts[0], pts[idx]);
    pt st = pts[0];
    // Sort by polar angle with respect to pivot
    sort(pts.begin() + 1, pts.end(), [&](pt a, pt b) {
        T cr = cross(a - st, b - st);
        if (fabs(cr) > EPS)
            return cr > 0; // a comes before b if CCW turn
        return sq(a - st) < sq(b - st); // closer point first if collinear
    });
    // Graham's
    vector<pt> ans;
    for (auto &p : pts) {
        while (ans.size() >= 2 and orient(ans[ans.size() - 2], ans[ans.size() - 1], p) <= 0) ans.pop_back();
        ans.push_back(p);
    }
    return ans;
}

/*
Time  : O(N)  (rotating calipers, hull already built)
Space : O(1) extra
Use   : Returns the squared diameter (max squared distance between two points) of a convex hull.
Need  : sq(p), cross(v, w), convexHull(pts) must be called beforehand to produce 'hull'
*/
T diameterSq(vector<pt>& hull) {
    int n = hull.size();
    if (n == 1) return 0;
    if (n == 2) return sq(hull[1] - hull[0]);
    T Max = 0;
    int j = 1;
    for (int i = 0; i < n; i++) {
        pt A = hull[i], B = hull[(i+1) % n];
        while (cross(B - A, hull[(j+1) % n] - hull[j]) > 0) j = (j + 1) % n;
        Max = max(Max, sq(hull[j] - hull[i]));
        Max = max(Max, sq(hull[j] - hull[(i+1)%n]));
    }
    return Max;
}


