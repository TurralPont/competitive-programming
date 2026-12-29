#include <iostream>

using namespace std;

#define int long long

bool solve(){
  int K; cin >> K;
  if (!cin) return false;

  // ((divisores de K^2)  +  1) / 2 = ans
  int res = 1;

  int ct2 = 0;
  while(K % 2 == 0){
    ++ct2;
    K /= 2;
  }
  if (ct2) res *= 2*ct2 + 1;

  for (int i=3; i*i<=K; i+=2){
    if (K % i == 0){
      int count = 0;
      while(K % i == 0){
        ++count;
        K /= i;
      }
      
      res *= 2*count + 1;
    }
  }

  if (K > 1){
    res *= 3;
  }

  cout << (res+1)/2 << '\n';
  return true;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}