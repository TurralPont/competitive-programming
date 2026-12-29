#include <iostream>
#include <vector>
using namespace std;

struct BIT {
  int n;
  vector<int> tree;

  BIT(int size) : n(size), tree(size + 2, 0) {}

  void add(int i, int v) {
    while(i <= n){
      tree[i] += v;
      i += i & -i;
    }
  } 

  int sum(int i) {
    int res = 0;
    while(i > 0){
      res += tree[i];
      i -= i & -i;
    }

    return res;
  }

  int find_kth(int k) {
    int l = 1, r = n;
    while (l < r) {
      int m = (l + r) / 2;
      if (sum(m) < k)
        l = m + 1;
      else
        r = m;
    }
    return l;
  }
};

void solve() {
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  BIT bit(N);
  for (int i = 1; i <= N; ++i) bit.add(i, 1);

  for (int i = 0; i < N; ++i) {
    int k = a[i] + 1;
    int pos = bit.find_kth(k);
    cout << pos << (i + 1 == N ? '\n' : ' ');
    bit.add(pos, -1);
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(0);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}