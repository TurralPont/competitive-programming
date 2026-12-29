#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int INF = 3e18;

void solve(){
  int N; cin >> N;

  vector<int> a(N); 
  for (int & x : a) cin >> x;

  vector<int> dpPrefix(N), dpSuffix(N);
  dpPrefix[0] = 0; dpSuffix[N-1] = 0;
  
  for (int i=1; i<N; ++i){
    dpPrefix[i] = max(dpPrefix[i-1]+1, a[i-1]+1);
  }
  for (int i=N-2; i>=0; --i){
    dpSuffix[i] = max(dpSuffix[i+1]+1, a[i+1]+1);
  }

  int res=INF;
  for (int i=0; i<N; ++i){
    int op1 = a[i];
    int op2 = dpPrefix[i]+(N-i-1);
    int op3 = dpSuffix[i] + i;

    int ans = max(op1, max(op2, op3));

    res = min(res, ans);
  }

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}