#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define pi pair<int,int>

void solve(){
  int N, M1, M2; cin >> N >> M1 >> M2;

  vector<pi> Quetas(N, pi(0,0));
  for (pi & par : Quetas) cin >> par.first;
  for (pi & par : Quetas) cin >> par.second;
  sort(Quetas.begin(), Quetas.end());

  int forwards=0, res=0;
  for (pi par : Quetas) {
    int d = par.second;

    if (d == 1){
      if (forwards > 0) 
        --forwards;
      else 
        ++res;
    } else {
      ++forwards;
    }
  }
  res += forwards;

  cout << res << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}