#include <iostream>
#include <vector>
#include <set>
#include <ctime>

using namespace std;

const int MAX = 1e6;

vector<int> primes;
vector<int> mindiv;

void sieve(int N){
  primes.clear();
  mindiv = vector<int>(N+1, 1);

  for (int i=2; i<=N; ++i){
    if (mindiv[i] == 1){
      mindiv[i] = i;
      primes.push_back(i);
    }

    for (int j=0; j < primes.size() && primes[j] <= mindiv[i] && i * primes[j] <= N; j++){
      mindiv[i * primes[j]] = primes[j];
    }
  }
}

int main(){
  unsigned t0, t1;

  t0 = clock();

  int N; cin >> N;
  sieve(MAX);

  vector<int> done;
  double total=0;

  for (int i=0; i<N; ++i){
    int num; num = i;

    if (num == 1) {
      continue;
    }

    while(num){
      done.push_back(num);
      total++;

      num /= mindiv[num];
    }
  }
  t1 = clock();

  double time = (double(t1-t0)/CLOCKS_PER_SEC);
  cout << "Execution Time: " << time << '\n';
  cout << "Total: " << total << '\n';
}