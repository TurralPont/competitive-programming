#include <iostream>
#include <vector>

using namespace std;

#define int long long

int gcd(int a, int b){
  if (b==0) return a;
  
  return gcd(b, a%b);
}

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  int prev = -1;
  bool possible = true;
  for (int i=0; i<N; ++i){
    int n = a[i] / 10, m = a[i] % 10;

    if (n < prev || m < n){
      if (a[i] >= prev){
        prev = a[i];
        continue;
      }

      possible = false;
      break;
    }

    prev = m;
  }

  cout << (possible ? "YES\n" : "NO\n");
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}