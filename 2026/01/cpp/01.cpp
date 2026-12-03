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

int task1(vi& in) {
  map<int, int> cnt;
  each(x, in) cnt[x]++;
  vector<ii> cnt2;
  transform(iter(cnt), back_inserter(cnt2), [] (ii a) { return make_pair(a.second, a.first); });
  sort(riter(cnt2));
  int ans = 1;
  loop(3) ans *= cnt2[i].second;
  return ans;
}

int task2(vi& in) {
  map<int, int> cnt;
  each(x, in) cnt[x]++;
  vector<ii> cnt2;
  transform(iter(cnt), back_inserter(cnt2), [] (ii a) { return make_pair(a.second, a.first); });
  sort(iter(cnt2));
  int ans = 1;
  loop(3) ans *= cnt2[i].second;
  return ans;
}

int main() {
  ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
  
  vi in;
  int x;
  while (cin >> x) in.push_back(x);
  cout << "Task 1: " << task1(in) << endl; 
  cout << "Task 2: " << task2(in) << endl;
  return 0;
}

