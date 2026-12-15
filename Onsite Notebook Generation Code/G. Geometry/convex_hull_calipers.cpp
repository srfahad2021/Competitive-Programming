vector<P> hull(vector<P> p) {                // monotone chain, ccw, no collinear points; needs 01
  sort(all(p)); p.erase(unique(all(p)), p.end()); int n = p.size(); if (n < 3) return p;
  vector<P> h(2 * n); int k = 0;
  for (int i = 0; i < n; i++) { while (k >= 2 && sgn((h[k-1] - h[k-2]).cross(p[i] - h[k-2])) <= 0) k--; h[k++] = p[i]; }
  for (int i = n - 2, t = k + 1; i >= 0; i--) { while (k >= t && sgn((h[k-1] - h[k-2]).cross(p[i] - h[k-2])) <= 0) k--; h[k++] = p[i]; }
  h.resize(k - 1); return h;                 // to keep collinear boundary points use "< 0" instead of "<= 0"
}
ld diameter(const vector<P> &h) {            // rotating calipers: farthest pair on a ccw convex hull
  int n = h.size(); if (n == 1) return 0; if (n == 2) return (h[0] - h[1]).abs();
  ld best = 0;
  for (int i = 0, j = 1; i < n; i++) {
    while (sgn((h[(i+1)%n] - h[i]).cross(h[(j+1)%n] - h[j])) > 0) j = (j + 1) % n;
    best = max({best, (h[i] - h[j]).abs(), (h[(i+1)%n] - h[j]).abs()});
  }
  return best;
}
// point in convex polygon O(log n): binary search the fan from h[0] (cross signs). min-width: same caliper loop with distance to edge.
