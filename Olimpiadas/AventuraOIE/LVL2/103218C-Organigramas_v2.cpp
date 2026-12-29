#include <iostream>
#include <vector>

using namespace std;

#define vi vector<int>
#define vii vector<vi>

int func(int i, vii & h){

  if (h[i].empty()){
    return 1;
  } else if (h[i].size() == 1){
    return func(h[i][0], h)+1;
  } else {
    return 2*min(func(h[i][0], h), func(h[i][1], h)) + 1;
  }
}

void solve(){
  int N; cin >> N;
  vector<vector<int> > hijos(N, vector<int>());

  for (int i=1; i<N; ++i){
    int p, h; cin >> p >> h;
    hijos[p].push_back(h);
  }

  cout << func(0, hijos) << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
}