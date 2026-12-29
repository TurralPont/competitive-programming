#include <iostream>
#include <string>
#include <vector>

using namespace std; 

void solve() {
  string s; cin >> s;

  vector<int> apps(26, 0);
  for (char c : s) apps[c - 'a']++;

  int N = s.size();
  string ans(N, '-');
  int l = 0, r = N - 1;

  for (int i = 0; i < 26; ++i) {
    while (apps[i] >= 2) {
      ans[l++] = (char)('a' + i);
      ans[r--] = (char)('a' + i);
      apps[i] -= 2;
    }

    if (apps[i] == 1) {
      int idx = i + 1;
      while (idx < 26 && apps[idx] == 0) ++idx;
      
      if (idx >= 26) {
        ans[l] = (char)('a' + i);
        break;
      }

      if (apps[idx] == (r - l)) {
        while (l < r) {
          ans[l++] = (char)('a' + idx);
          ans[r--] = (char)('a' + idx);
        }

        ans[l] = (char)('a' + i);
        break;
      } else {
        for (int j = idx; j < 26; ++j) {
          while (apps[j] > 0) {
            ans[l++] = (char)('a' + j);
            apps[j]--;
          }
        }

        ans[l] = (char)('a' + i);
        break;
      }
    }
  }

  cout << ans << '\n';
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
}
