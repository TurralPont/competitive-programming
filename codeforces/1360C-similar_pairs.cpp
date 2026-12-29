#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> even, odd, a(N);
  for (int i=0; i<N; ++i){
    int x; cin >> x;
    a[i] = x;

    if (x%2 == 0){
      even.push_back(x);
    } else {
      odd.push_back(x);
    }
  }
  
  bool resEv = even.size() % 2;
  bool resOdd = odd.size() % 2;
  
  if (resEv != resOdd){
    cout << "NO\n";
    return;
  }
  if (!resEv){
    cout << "YES\n";
    return;
  }

  sort(a.begin(), a.end());
  for (int i=1; i<N; ++i){
    if (a[i-1] + 1 == a[i]){
      cout << "YES\n";
      return;
    }
  }

  cout << "NO\n";
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}