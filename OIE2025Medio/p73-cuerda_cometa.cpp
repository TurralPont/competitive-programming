#include <iostream>
#include <vector>

using namespace std;

#define int long long
#define pi pair<int,int>

const int INF = 3e18;

bool solve(){
  int N, L; cin >> N >> L;
  if (!cin) return false;

  vector<pi> cordel(N);
  for (int i=0; i<N; ++i){
    int l, c; cin >> l >> c;
    cordel[i] = pi(l,c);
  }

  vector<int> dp1(L+1, 0), dp2(L+1,INF), dp3(L+1,INF);
  dp1[0] = 1; dp2[0] = 0; dp3[0] = 0;
  for (int i=0; i<N; ++i){
    for (int j=L; j>=0; --j){
      int nL = j - cordel[i].first;
      
      if (nL >= 0){
        dp1[j] += dp1[nL];
        dp2[j] = min(dp2[j], dp2[nL]+1);
        dp3[j] = min(dp3[j], dp3[nL]+cordel[i].second);
      } 
    }
  }

  if (dp1[L] > 0){
    cout << "SI " << dp1[L] << ' ' << dp2[L] << ' ' << dp3[L] << '\n';
  } else {
    cout << "NO\n";
  }
  return true;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}