#include <iostream>
#include <string>

using namespace std;

bool isGreater(int n){
  cout << "? " << n << endl;

  string ans; cin >> ans;
  return ans == ">";
}

bool solve(){
  int l, r; cin >> l >> r;
  if (l==0 && r == 0) return false;

  int mid;
  while(l < r){
    mid = (l+r) / 2;

    if (isGreater(mid)){
      l = mid+1;
    } else {
      r = mid;
    }
  }
  cout << "Respuesta: " << r << endl;
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}