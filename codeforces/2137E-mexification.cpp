#include <iostream>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

#define int long long

vector<int> next(vector<int> & a, int N){
  vector<int> res(N);
  map<int,int> mp;
  for (int n : a) mp[n]++;

  int mex=0;
  while(mp[mex] > 0) ++mex;

  for (int i=0; i<N; ++i){
    res[i] = (mp[a[i]] > 1 ? mex : min(a[i], mex));
  }

  return res;
}

void solve(){
  int N, K; cin >> N >> K;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  map<vector<int>, int> time;
  time[a] = 0; 

  int nK = 0; 

  for (int i = 0; i < K; ++i){
    a = next(a, N); 

    if (time.count(a)){
      int ft = time[a];    
      int st = i + 1;
      int cycleSz = st - ft;
      if (cycleSz == 0) nK = 0;
      else nK = (K - st) % cycleSz;
      break;
    } else {
      time[a] = i + 1; 
    }
  }

  for (int i=0; i<nK; ++i){
    a = next(a, N);
  }

  int res = 0;
  for (int n : a) res += n;
  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}
