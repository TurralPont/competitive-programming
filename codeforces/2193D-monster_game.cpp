#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

int getPoints(int x, int N, vector<int> & a, vector<int> & preSumB){
    int l = lower_bound(a.begin(), a.end(), x) - a.begin();
    int numSwords = N - l;

    int levels = upper_bound(preSumB.begin(), preSumB.end(), numSwords) - preSumB.begin() - 1;
    if(levels < 0) levels = 0;

    return levels * x;
}

void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    vector<int> b(N);
    for (int & x : b) cin >> x;

    sort(a.begin(), a.end());

    vector<int> preSumB(N+1);
    preSumB[0] = 0;
    for (int i=1; i<=N; ++i){
        preSumB[i] = preSumB[i-1] + b[i-1];
    }

    int ans = 0;

    for(int i=0;i<N;i++){
        if(i && a[i] == a[i-1]) continue; 
        ans = max(ans, getPoints(a[i], N, a, preSumB));
    }

    cout << ans << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}
