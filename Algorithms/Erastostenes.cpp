#include <iostream>
#include <vector>
#include <set>
#include <ctime>
#include <cmath> 

using namespace std;

const int MAX = 1e5;

vector<bool> isPrime;
vector<int> primes;

int criba(int n) {
    isPrime = vector<bool>(n, true);
    primes = vector<int>();
    isPrime[0] = isPrime[1] = false;
    for (int i=2; i<n; ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
            for (int h=2; h*i<n; ++h) isPrime[i*h] = 0;
        }
    }

    return primes.size();
}

int main(){
  unsigned t0, t1;

  t0 = clock();


  int N; cin >> N;
  double app = N / log(N);
  int res = criba(N);
  cout << res << ' ' << app << ' ' << abs(res-app) << ' ' << log10(abs(res-app))  << '\n';

  t1 = clock();


  double time = (double(t1-t0)/CLOCKS_PER_SEC);
  cout << "Execution Time: " << time << '\n';
}