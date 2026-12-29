#include <iostream>
#include <vector>
#include <set>

using namespace std;

#define int long long

const int MAX = 1e7+1;

vector<int> primes;
int mindiv[MAX];

void sieve(){
  for (int i=2; i<MAX; ++i){
    if (mindiv[i] == 0) {
      mindiv[i] = i;
      primes.emplace_back(i);
    }

    for (int j=0; j<primes.size() && primes[j] <= mindiv[i] && primes[j]*i < MAX; ++j){
      mindiv[i * primes[j]] = primes[j];
    }
  }
}

int f(int n){
  int res=1;
  while (n > 1){
    int c=0;
    int p = mindiv[n];

    while(n % p == 0) n /= p, ++c;
    res *= (c % 2 == 0 ? 1 : p);
  }
  
  return res * n;
}

void solve(){
  int N, K; cin >> N >> K; // k=0

  vector<int> a(N);
  for (int i=0; i<N; ++i){
    int x; cin >> x;
    a[i] = f(x);
  }

  int res = 1;
  set<int> actualSeg;
  for (int i=0; i<N; ++i){
    int num = a[i];

    if (actualSeg.count(num)){
      ++res;
      actualSeg.clear();
    }

    actualSeg.insert(num);
  }

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  sieve();

  int T; cin >> T;
  while(T--) solve();
  return 0;
}