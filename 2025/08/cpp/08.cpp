#include <bits/stdc++.h>

using namespace std;

typedef long long      ll;
typedef vector<int>    vi;
typedef vector<bool>   vb;
typedef pair<int, int> ii;

const int INF = 0x3f3f3f3f;
const ll  INFLL = 0x3f3f3f3f3f3f3f3fll;

#define each(x, s)  for (auto& x : s)
#define loop(x)     for (int i = 0;i < x;i++)
#define vloop(v, x) for (int v = 0;v < x;v++)
#define iter(a)     a.begin(), a.end()
#define riter(a)    a.rbegin(), a.rend()
#define endl        "\n"

struct point {
  ll x, y, z;
  point(ll x, ll y, ll z) : x(x), y(y), z(z) {}
  point(string s) {
    int p1 = s.find(',');
    int p2 = s.find(',', p1 + 1);
    x = stoi(s.substr(0, p1));
    y = stoi(s.substr(p1 + 1, p2 - p1 - 1));
    z = stoi(s.substr(p2 + 1));
  }

  ll operator*(point& p) {
    return x * p.x + y * p.y + z * p.z;
  }

  point operator-(point& p) {
    return point(x - p.x, y - p.y, z - p.z);
  }
};

struct dsu {
  vi id, sz;

  dsu(int n) : id(n), sz(n, 1) {
    loop(n) id[i] = i;
  }

  int find(int x) {
    return x == id[x] ? x : id[x] = find(id[x]);
  }

  bool join(int a, int b) {
    a = find(a);
    b = find(b);
    if (a == b) return false;
    if (sz[a] > sz[b]) swap(a, b);
    id[a] = id[b];
    sz[b] += sz[a];
    return true;
  }
};

ll dist2(point& p, point& q) {
  point del = q - p;
  return del * del;
}

int task1(vector<point> ps) {
  int n = ps.size();
  dsu uf(n);
  vector<tuple<ll, ll, ll>> ds;
  loop(n) vloop(j, i) {
    ds.emplace_back(dist2(ps[i], ps[j]), j, i);
  }
  sort(iter(ds));
  int cnt = 1000;
  for (auto& [d, i, j] : ds) {
    if (!cnt--) break;
    uf.join(i, j);
  }
  vb vis(n);
  vi szs;
  loop(n) {
    int u = uf.find(i);
    if (vis[u]) continue;
    szs.push_back(uf.sz[u]);
    vis[u] = true;
  }
  sort(riter(szs));
  ll ans = 1;
  loop(3) {
    ans *= szs[i];
  }
  return ans;
}

ll task2(vector<point> ps) {
  int n = ps.size();
  dsu uf(n);
  vector<tuple<ll, ll, ll>> ds;
  loop(n) vloop(j, i) {
    ds.emplace_back(dist2(ps[i], ps[j]), j, i);
  }
  sort(iter(ds));
  int gs = n;
  for (auto& [d, i, j] : ds) {
    gs -= uf.join(i, j);
    if (gs == 1) {
      return ps[i].x * ps[j].x;
    }
  }
  return -1;
}

int main() {
  ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
  
  string s;
  vector<point> ps;
  while (cin >> s) ps.emplace_back(s);
  cout << "Task 1: " << task1(ps) << endl;
  cout << "Task 2: " << task2(ps) << endl;
  return 0;
}

