#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define pi pair<int,int>

void solve(){
  int N; cin >> N;

  vector<pi> a;
  int prev=-1;
  int id = 0;
  for (int i=0; i<N; ++i){
    int x; cin >> x;

    if (prev == x) continue;

    a.push_back(pi(-x, id++)); 
    prev = x;
  }
  sort(a.begin(), a.end());

  N = a.size();
  
  vector<int> clones(N);
  int res = 0;
  for (int i=0; i<N; ++i){
    int ix = a[i].second;

    if (!clones[ix]){
      ++res;
    }
    
    if (ix+1 < N) clones[ix+1] = true;
    if (ix-1 >= 0) clones[ix-1] = true;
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