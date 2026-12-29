#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int INF = 1e9+1;

void solve(){
  int N; cin >> N;

  vector<int> a;
  a.push_back(INF);
  for (int i=0; i<N; ++i){
    int x; cin >> x;

    if (a.back() != x) a.push_back(x);
  }
  a.push_back(INF);
  N = a.size();

  int count=0;
  for (int i=1; i+1<N; ++i){
    if (a[i-1] > a[i] && a[i] < a[i+1]) ++count;
  }

  cout << (count == 1 ? "YES\n" : "NO\n");
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}