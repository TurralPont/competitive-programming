#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long
#define pi pair<int,int>

void solve(){
  int N, K; cin >> N >> K;

  string s; cin >> s;

  if (K % 2 == 0){
    sort(s.begin(), s.end());
    cout << s << '\n';
    return;
  }

  vector<char> odd, even;
  for (int i=0; i<N; ++i){
    if (i % 2 == 0){
      even.push_back(s[i]);
    } else {
      odd.push_back(s[i]);
    }
  }
  sort(odd.begin(), odd.end());
  sort(even.begin(), even.end());
  
  vector<char> res;
  for (int i=0; i<N/2; ++i){
    res.push_back(even[i]);
    res.push_back(odd[i]);
  }
  if (N % 2 == 1) res.push_back(even.back());

  for (char n : res) cout << n;
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}