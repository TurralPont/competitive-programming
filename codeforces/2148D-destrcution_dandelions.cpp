#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> odd; int sumEven=0;
  for (int i=0; i<N; ++i){
    int a; cin >> a;

    if (a%2 == 0){
      sumEven+=a;
    } else {
      odd.push_back(a);
    }
  }

  if (odd.empty()){
    cout << "0\n";
    return;
  }

  int mid = odd.size()/2 + odd.size()%2;

  int res = sumEven;
  sort(odd.rbegin(), odd.rend());
  for (int i=0; i<mid; ++i){
    res += odd[i];
  }

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}