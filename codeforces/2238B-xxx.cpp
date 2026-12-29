#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

const int MAX = 2e5+67;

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

        for (int j=0; j < (int)primes.size() && primes[j] <= mindiv[i] && i * primes[j] <= N; j++){
        mindiv[i * primes[j]] = primes[j];
        }
    }
}

void solve(){
    int N; cin >> N;
    
    int res = 0;
    for (int b = 1; b <= N; ++b){
        int k = N / b;
        res += k * k;
    }

    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    sieve(MAX);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}   