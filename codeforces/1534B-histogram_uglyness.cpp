#include <iostream>
#include <vector>

using namespace std;

void solve(){
  int N; cin >> N;

  vector<int> a(N+2); 
  a[0] = 0; a[N+1] = 0; 
  for (int i=1; i<=N; ++i){
    cin >> a[i];
  }

  long long ans = 0;
  for (int i=1; i<=N; ++i){
    long long paredes = max(0, a[i] - a[i-1]) + max(0, a[i] - a[i+1]);

    ans += paredes - max(0, a[i] - max(a[i-1], a[i+1]));
  }

  cout << ans << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}