#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

bool solve(){
  int num; cin >> num;
  if (num == 0) return false;

  int l= (int)1 << (int)(63 - __builtin_clzll(num)), r = (int)1 << (int)__builtin_ctzll(num);
  while(l > r){
    if ((bool)(num & l) != (bool)(num & r)){
      cout << "NO\n";
      return true;
    }
    l >>= (int)1; r <<= (int)1;
  }

  cout << "SI\n";
  return true;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}