#include <iostream>

using namespace std;

#define int long long

int getApps(int f, int d){
  int res = 0;
  while(f > 0){
    res += f / d;
    f /= d;
  }
  return res;
}

bool isPrime(int n){
  if (n == 2) return true;
  if (n <= 1 || n%2 == 0) return false;

  for (int i = 3; i*i <= n; ++i){
    if (n % i == 0) return false;
  }

  return true;
}

bool solve(){
  int F, D; cin >> F >> D;
  if (!cin) return false;
  int aux = D;

  if (D == 1){
    cout << aux << " divide a " << F << "!\n";
    return true;
  }

  if (F <= 1){
    cout << aux << " no divide a " << F << "!\n";
    return true;
  }

  for (int i=2; i*i<=D; ++i){
    int times = 0;
    if (D % i == 0 && isPrime(i)){
      while(D % i == 0){
        D /= i;
        times++;
      }
    }
    

    if (getApps(F, i) < times){
      cout << aux << " no divide a " << F << "!\n";
      return true;
    }
  }

  if (D > 1 && getApps(F, D) < 1) {
    cout << aux << " no divide a " << F << "!\n";
    return true;
  }

  cout << aux << " divide a " << F << "!\n";
  return true;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}