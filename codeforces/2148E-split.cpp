#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  int N, K; cin >> N >> K;

  vector<int> a(N), f(N+1,0);
  for (int i=0; i<N; ++i){
    int x; cin >> x;
    a[i] = x;
    f[x]++;
  }

  for (int n : f){
    if (n==0) continue;
    if (n % K != 0) {
      cout << "0\n";
      return;
    }
  }

  int res=0;
  int l=0, r=0;
  int pl=-1, pr=-1;
  vector<int> nF(N+1, 0);
  while(r < N){
    int act = a[r];

    if (f[act] / K == nF[act]){
      int len = r-l;
      res += (len+1)*(len)/2; // combinacion con repeticion CR(N, 2) = C(N + 2 - 1, 2) = N(N+1)/2

      len = pr-l+1;
      if (len > 0) res -= (len+1)*(len)/2;
      
      pl = l; pr = r-1;
      while(l < N && a[l] != act){
        nF[a[l]]--;
        ++l;
      }
      ++l;
      nF[act]--;
    }

    nF[act]++;
    ++r;
  }

  int len = r-l;
  res += (len+1)*(len)/2;
  len = pr-l+1;
  if (len > 0) res -= (len+1)*(len)/2;

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}