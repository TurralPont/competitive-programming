#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;
  string s; cin >> s;
  
  vector<int> lengths;
  char prev = s[0];
  if (prev == '0') lengths.push_back(0);
  
  int actual = 1;
  for (int i=1; i<N; ++i){
    char act = s[i];

    if (act == prev){
      actual++;
    } else {
      lengths.push_back(actual);
      actual = 1;
    }

    prev = act;
  }
  lengths.push_back(actual);

  vector<int> res(N);
  int M = lengths.size();
  int ix=0;
  for (int i=0; i<M; ++i){
    if (i % 2 != 0 && lengths[i] == 1){
      cout << "NO\n";
      return;
    }

    if (i % 2 == 0){
      for (int j=0; j<lengths[i]; ++j){
        res[ix+j] = ix+j+1;
      }
      ix += lengths[i];
    } else {
      for (int j=0; j<lengths[i]; ++j){
        res[ix+j] = ix+lengths[i]-j;
      }
      ix += lengths[i];
    }
  }

  cout << "YES\n";
  for (int n : res) cout << n << ' ';
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}