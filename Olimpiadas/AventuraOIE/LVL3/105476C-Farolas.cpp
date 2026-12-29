#include <iostream>
#include <vector>
#include <algorithm>

using namespace std; 

#define pi pair<int,int>

void solve(){
  int N, M; cin >> N >> M;

  vector<int> puntos(N);
  for (int & x : puntos) cin >> x;
  sort(puntos.begin(), puntos.end());

  vector<pi> farolas(M);
  for (int i=0; i<M; ++i){
    int p, r; cin >> p >> r;
    farolas[i] = pi(p-r, r);
  }
  sort(farolas.begin(), farolas.end());

  int res = 0, maxLight=-1;
  int j=0;
  for (int i=0; i<N; ++i){
    if(maxLight >= puntos[i]) continue;
    ++res;

    while(j < M && farolas[j].first <= puntos[i]){
      maxLight = max(maxLight, farolas[j].first + farolas[j].second * 2);
      ++j;
    }

    if (maxLight < puntos[i]){
      cout << "imposible\n";
      return;
    }
  }

  cout << res << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}