#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int MOD = 1e9+7;
const int MAX = 1e5+67;

vector<int> primes;
void sieve(){
    vector<bool> isPrime(MAX+1,true);
    
    for (int i=2; i<MAX; ++i){
        if (isPrime[i]){
            primes.push_back(i);
            for (int j=2*i; j<MAX; j+=i){
                isPrime[j] = false;
            }
        }
    }
}

// k < p < N-k+1
// k < p < 2k
// 2k < N-k+1 <==> 3k < n+1 ==> n < n+1 <==> 0 < 1 <==> T

void solve(){
    int N; cin >> N;

    int K = N/3 - 1;
    int l = K, r = N-K+1; // N - N + K - 1 +1 = K

    int p=-1;
    for (int pc : primes){ // prime candidate
        if (l < pc && pc < r) { // r not necessary tho
            p = pc;
            break;
        }
    }

    cout << p;
    for (int i=1; (p-i > 0) || (p+i <= N); ++i){
        if (p-i > 0){
            cout << ' ' << p-i;
        }
        if (p+i <= N){
            cout << ' ' << p+i;
        }
    }
    cout << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    sieve();

    int T; cin >> T;
    while (T--) solve();
    return 0;
}