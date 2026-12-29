#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> f(N);
  for (int & x : f) cin >> x;

  if (N == 2){
    cout << f[1] << ' ' << f[0] << '\n';
    return;
  }

  int S = (f[0] + f[N-1]) / (N-1);

  vector<int> a(N);
  vector<int> d(N-1);

  for (int i = 0; i + 1 < N; ++i)
    d[i] = f[i+1] - f[i];

    
  int prevPrefix = 0;
  for (int i = 0; i + 1 < N; ++i){
    int prefix = (d[i] + S) / 2; 
    a[i] = prefix - prevPrefix;   
    prevPrefix = prefix;
  }

  a[N-1] = S - prevPrefix;

  for (int x : a) cout << x << ' ';
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}
