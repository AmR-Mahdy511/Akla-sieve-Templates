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

#ifdef TEST_MAIN
int main(){
    // perimeter of a 3-4-5 right triangle should be 12
    vector<pt> tri = {pt(0,0), pt(4,0), pt(0,3)};
    assert(fabs((double)perimeterPolygon(tri) - 12.0) < 1e-6);

    // centroid of the square [0,4]x[0,4] should be (2,2)
    vector<pt> square = {pt(0,0), pt(4,0), pt(4,4), pt(0,4)};
    pt cen = centroidPolygon(square);
    assert(fabs((double)cen.x - 2.0) < 1e-6 && fabs((double)cen.y - 2.0) < 1e-6);

    // centroid of a right triangle (0,0),(6,0),(0,6) should be (2,2)
    vector<pt> tri2 = {pt(0,0), pt(6,0), pt(0,6)};
    pt cen2 = centroidPolygon(tri2);
    assert(fabs((double)cen2.x - 2.0) < 1e-6 && fabs((double)cen2.y - 2.0) < 1e-6);

    cout << "perimeter_and_centroid: ALL TESTS PASSED\n";
}
#endif
