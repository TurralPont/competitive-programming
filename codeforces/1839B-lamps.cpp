#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long
#define pi pair<int,int>

bool comp(pi a, pi b){
  if (a.first == b.first) return a.second > b.second;

  return a.first < b.first;
}

void solve(){
  int N; cin >> N;
  vector<pi> lamparas(N);
  vector<int> lampA(N+1, 0);

  for (int i = 0; i<N; ++i){
    int a, b; cin >> a >> b;
    lamparas[i] = pi(a,b);
  }

  sort(lamparas.begin(), lamparas.end(), comp);

  int maxEncendidas=0, actualEncendidas=0;
  int puntos=0;

  for (int i=0; i<N; ++i){
    int a = lamparas[i].first, b = lamparas[i].second;

    if (a <= maxEncendidas) continue;

    puntos += b;
    actualEncendidas++;

    lampA[a]++;

    maxEncendidas = max(actualEncendidas, maxEncendidas);
    actualEncendidas -= lampA[actualEncendidas] + (lampA[actualEncendidas] = 0);
  }

  cout << puntos << '\n';
}

signed main(){
  int T; cin >> T;
  while(T--) solve();
  return 0;
}