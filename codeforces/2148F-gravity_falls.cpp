#include <iostream>
#include <vector>
#include <algorithm>

using namespace std; // bad TLE

#define int long long

void minVec(vector<int> & a, vector<int> & b, int ix){
  if (a.empty()) a = b;

  for (int i=ix; i<a.size() && b.size(); ++i){
    if (a[i] < b[i]){
      return;
    } else if (b[i] < a[i]){
      a = b;
      return;
    }
  }

  if (a.size() > b.size()) a = b;
}

void solve(){
  int N; cin >> N;

  int maxK=0;

  vector<vector<int> > a(N);
  for (vector<int> & v : a){
    int K; cin >> K;
    maxK = max(maxK, K);

    v = vector<int>(K);
    for (int & x : v) cin >> x;
  }

  vector<int> res;
  int i=0;

  while(i<maxK){
    vector<int> mn;
    for (int j=0; j<N; ++j){
      if (a[j].size() <= i) continue;

      minVec(mn, a[j], i);
    }

    for (int j=i; j<mn.size(); ++j){
      res.push_back(mn[j]);
    }
    i = mn.size();
  }

  for (int n : res) cout << n << ' ';
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}