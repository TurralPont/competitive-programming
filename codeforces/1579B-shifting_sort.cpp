#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define pi pair<int,int>

void shift(int l, int r, vector<int> & vec){
  int aux = vec[r];
  for (int i=r; i>l; --i) vec[i] = vec[i-1];
  vec[l] = aux;
}

void solve(){
  int N; cin >> N;
  vector<int> og(N), srt(N);
  for (int i=0; i<N; ++i){
    int x; cin >> x;
    og[i] = srt[x] = x;
  }
  sort(srt.begin(), srt.end());

  vector<pi> moves;
  for (int i=0; i<N; ++i){
    if (og[i] == srt[i]) continue;
    int pos = min_element(og.begin()+i, og.end()) - og.begin();
    moves.push_back(pi(i+1, pos+1));

    shift(i, pos, og);
  }

  cout << moves.size() << '\n';
  for (pi par : moves){
    cout << par.first << ' ' << par.second << ' ' << par.second - par.first << '\n';
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}