#include <iostream>
#include <vector>
#include <string>

using namespace std;

void solve(){
  int N; cin >> N;
  string s; cin >> s;

  vector<int> zeros, ones; // sets who need a x num now 
  // could've done it with a matrix 2xindf but who cares
  int k=0;
  vector<int> res(N);

  for (int i=0; i<N; ++i){
    char c = s[i];

    if (c == '0'){
      if (zeros.empty()){
        ones.push_back(++k);
        res[i] = k;
      } else {
        int sb = zeros.back(); zeros.pop_back();
        res[i] = sb;
        ones.push_back(sb);
      }
    } else {
      if (ones.empty()){
        zeros.push_back(++k);
        res[i] = k;
      } else {
        int sb = ones.back(); ones.pop_back();
        res[i] = sb;
        zeros.push_back(sb);
      }
    }
  }

  cout << k << '\n';
  for (int n : res) cout << n << ' ';
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}