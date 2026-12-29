#include <iostream>
#include <vector>

using namespace std;

#define int long long

int log2(int n) {
  if (n == 0) return 0;
  return 32 - __builtin_clz(n);
}

void solve() {
  int l, r; cin >> l >> r;
  int N = r + 1;

  vector<int> res(N, -1);
  int pot2 = log2(r);

  for (int x = r; x >= 0; --x) {
    if (res[x] != -1) continue;

    for (int t = pot2; t >= 1; --t) {
      int msk = (1LL << t) - 1;
      int y = msk ^ x;

      if (y <= r && res[y] == -1) {
        res[x] = y;
        res[y] = x;

        break;
      }
    }
  }

  for (int i = 0; i < N; i++) {
    if (res[i] == -1) res[i] = i;
  }

  int sum = 0;
  for (int i = 0; i < N; i++) {
    int b = i;
    sum += (b | res[i]);
  }

  cout << sum << '\n';
  for (int n : res) cout << n << ' ';
  cout << '\n';
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}
