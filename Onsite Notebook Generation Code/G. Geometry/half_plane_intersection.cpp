struct HP {                                  // half-plane: left side of directed line p->p+d is INSIDE
  P p, d; ld ang;
  HP() {}
  HP(P a, P b) : p(a), d(b - a) { ang = atan2l(d.y, d.x); }
  bool out(P q) const { return sgn(d.cross(q - p)) < 0; }
};
P hp_inter(const HP &a, const HP &b) { ld t = (b.p - a.p).cross(b.d) / a.d.cross(b.d); return a.p + a.d * t; }
vector<P> hpi(vector<HP> H) {                // add a big bounding box first so the result is bounded. returns ccw polygon ({} if empty)
  sort(all(H), [](const HP &a, const HP &b) { return a.ang < b.ang; });
  deque<HP> dq; int len = 0;
  for (auto &h : H) {
    while (len > 1 && h.out(hp_inter(dq[len-1], dq[len-2]))) dq.pop_back(), len--;
    while (len > 1 && h.out(hp_inter(dq[0], dq[1]))) dq.pop_front(), len--;
    if (len > 0 && sgn(h.d.cross(dq[len-1].d)) == 0) {
      if (h.d.dot(dq[len-1].d) < 0) return {};          // opposite directions
      if (h.out(dq[len-1].p)) dq.pop_back(), len--; else continue;   // keep the more restrictive
    }
    dq.pb(h); len++;
  }
  while (len > 2 && dq[0].out(hp_inter(dq[len-1], dq[len-2]))) dq.pop_back(), len--;
  while (len > 2 && dq[len-1].out(hp_inter(dq[0], dq[1]))) dq.pop_front(), len--;
  if (len < 3) return {};
  vector<P> r; for (int i = 0; i < len; i++) r.pb(hp_inter(dq[i], dq[(i+1)%len]));
  return r;
}
