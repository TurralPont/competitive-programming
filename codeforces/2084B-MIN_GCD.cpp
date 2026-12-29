#include <iostream>
#include <vector>

using namespace std;

#define int long long

int gcd(int a, int b){
  if (b == 0) return a;

  return gcd(b, a%b);
}

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  int minPos = 0, minEl = a[0];
  for (int i=1; i<N; ++i) {
    if (a[i] < minEl){
      minPos = i;
      minEl = a[i];
    }
  }

  int g=0;
  for (int i=0; i<N; ++i){
    if (i == minPos) continue;

    if (a[i] % minEl == 0) g = gcd(a[i], g);
  }
  
  cout << (g == minEl ? "Yes\n" : "No\n");
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}