#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

#define int long long

vector<int> getPrimes(int N){
  vector<int> prime;
  vector<bool> isPrime(N, true);

  for (int i=2; i<N; ++i){
    if (isPrime[i]){
      prime.push_back(i);

      for (int j = i+i; j<N; j+=i){
        isPrime[j] = false;
      }
    }
  }

  return prime;
}

bool solve(){
  int L, R; cin >> L >> R;
  if (!cin) return false;

  vector<bool> primes(R-L+1, true);

  if (L==1) primes[0] = false;

  vector<int> lPrim = getPrimes((int)sqrt(R) + 1);
  for (int i=0; i< (int)lPrim.size(); ++i){
    int num = lPrim[i];

    int start = max(num * num, ((L + num - 1) / num) * num);
    for (int j=start; j <= R; j+=num){
      primes[j-L] = false;
    }
  } 


  int mx = -1, mn = 1e18;
  int a, b, c, d;

  int prev = R+1; 

  for (int i = L; i<=R; i++){
    if (primes[i-L]) {
      prev = i;
      break;
    }
  }

  for (int i= prev + 1; i <= R; ++i){
    if (!primes[i-L]) continue;

    int dif = i - prev;

    if (dif > mx){
      mx = dif;
      c = prev;
      d = i;
    }

    if (dif < mn){
      mn = dif;
      a = prev;
      b = i;
    }

    prev = i;
  }

  if (mx == -1 || mn == 1e18){
    cout << "No hay\n";
    return true;
  }

  cout << a << ' ' << b << ' ' << c << ' ' << d << '\n';
  return true;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}