#include <iostream>
#include <vector>

using namespace std;

#define ll long long

ll MAX_NUM = 6e12;

ll getZeros(ll n){
  ll zeros = 0, d = n/5;
  while(d){
    zeros+=d;
    d/=5;
  }
  
  return zeros;
}

bool solve(){
  ll D, Z; cin >> D >> Z;
  if (D==0) return false;

  ll l = 0, r = MAX_NUM;

  ll mid, res=-1;
  while(l <= r){
    mid = (l+r) / 2;
    ll zeros = getZeros(D*mid);
    
    if (zeros < Z){
      l = mid+1;
    } else if (zeros > Z){
      r = mid-1;
    } else {
      res = mid;
      break;
    }
  }

  if (res <= 0){
    cout << "NINGUNO\n";
    return true;
  }

  while(getZeros((res-1) * D) == Z && res > 1){
    res--;
  }

  cout << res*D << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}