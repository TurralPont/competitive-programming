#include <iostream>
#include <vector>

using namespace std;

#define int long long

int pot(int b, int e){
  if (e == 0) return 1;

  int x = pot(b, e/2);
  if (e % 2 == 0){
    return x*x;
  } else{
    return x*x*b;
  }
}

void solve(){
  int N, K; cin >> N >> K;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  vector<int> result;

  for (int i=0; K >= 0 && i<N-1; ++i){
    int mx = pot(10, a[i+1]-a[i])-1; // K - num < 0 -> K < num
    int num = min(mx, K+1);
    result.push_back(num);
    K-=num;
  }
  if (K >= 0) result.push_back(K+1);

  for (int i=result.size()-1; i>=0; --i) cout << result[i];
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}