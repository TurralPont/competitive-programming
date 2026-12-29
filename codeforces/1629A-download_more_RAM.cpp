#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define pi pair<int,int>

void solve(){
  int N, K; cin >> N >> K;
  
  vector<pi> a(N);
  for (pi & x : a) cin >> x.first;
  for (pi & x : a) cin >> x.second;
  sort(a.begin(), a.end());

  for (int i=0; i<N; ++i){
    if (a[i].first > K) break;

    K += a[i].second;
  }

  cout << K << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}