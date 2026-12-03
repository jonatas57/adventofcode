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

int task1(string s) {
  int pos = 0, ans = 0;
  string cs = "roygbv";
  each(c, s) {
    int d = cs.find(c);
    if (d > pos) {
      ans += d - pos;
    }
    else {
      ans += d - pos + 6;
    }
    pos = d;
  }
  return ans;
}

int task2(string s) {
  string ord = "rvbgyo";
  sort(iter(s), [&] (char c, char d) {
    return ord.find(c) < ord.find(d);
  });
  return task1(s);
}

int main() {
  ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL);
  
  string input;
  cin >> input;
  cout << "Task 1: " << task1(input) << endl;
  cout << "Task 2: " << task2(input) << endl;
  return 0;
}

