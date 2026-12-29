#include <iostream>
#include <string>
#include <vector>

using namespace std;

void solve(){
  string a; cin >> a;

  vector<int> odd, even;
  for (char c : a){
    int n = c-'0';
    if (n % 2 == 0){
      even.push_back(n);
    } else {
      odd.push_back(n);
    }
  }
  odd.push_back(10);
  even.push_back(10);

  int i=0, j=0;
  while (odd[i] != 10 || even[j] != 10) {
    if (odd[i] < even[j]){
      cout << odd[i];
      ++i;
    } else {
      cout << even[j];
      ++j;
    }
  }
  
  cout << '\n';
} 

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}