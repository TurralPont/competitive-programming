#include <iostream>
#include <vector>

using namespace std;

#define int long long

bool pos(int i, int num, vector<int> & a){
    if (num == 67) return true;
    if (i == (int)a.size()) return false;

    return pos(i+1, num, a) || pos(i+1, num*a[i], a);
}

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  cout << (pos(0, 1, a) ? "YES\n" : "NO\n");
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}