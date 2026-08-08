#include <bits/stdc++.h>
using namespace std;
#define EPS 1e-9

typedef long double ld;
typedef ld T;
typedef complex<T> pt;
#define x real()
#define y imag()

/* ==== Dependencies (copied) ==== */

T cross(pt v, pt w){
    return v.x * w.y - v.y * w.x;
}

/* ==== Polygon perimeter & centroid section ==== */

/*
Time  : O(N)
Space : O(1) extra
Use   : Returns the perimeter of a polygon given its vertices in order.
*/
ld perimeterPolygon(vector<pt> p) {
    ld per = 0.0;
    for (int i = 0, n = p.size(); i < n; i++)
        per += abs(p[(i+1)%n] - p[i]);
    return per;
}

/*
Time  : O(N)
Space : O(1) extra
Use   : Returns the centroid (center of mass) of a simple polygon given its vertices in order (CW or CCW).
Need  : cross(v, w)
*/
pt centroidPolygon(vector<pt> p) {
    T A = 0, Cx = 0, Cy = 0;
    int n = p.size();
    for (int i = 0; i < n; i++) {
        pt cur = p[i], nxt = p[(i+1)%n];
        T crs = cross(cur, nxt);
        A += crs;
        Cx += (cur.x + nxt.x) * crs;
        Cy += (cur.y + nxt.y) * crs;
    }
    A *= 0.5;
    return pt(Cx / (6*A), Cy / (6*A));
}


