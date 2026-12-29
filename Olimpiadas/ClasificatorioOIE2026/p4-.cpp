#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

#define int long long

const int MAX=1e6+1;

vector<int> mindiv;
vector<int> primes;
// https://aprende.olimpiada-informatica.org/algoritmia-criba-gries-misra
void sieve(int N) {
    mindiv = vector<int>(N+1, 0);
    primes = vector<int>();
    for(int i=2; i <= N; ++i) {
        if(mindiv[i] == 0) {
            mindiv[i] = i;
            primes.push_back(i);
        }
        for(int j=0; j < (int)primes.size() and primes[j] <= mindiv[i] and primes[j]*i <= N; ++j) {
            mindiv[i*primes[j]] = primes[j];
        }
    }
}

int gcd(int a, int b){
    if (b == 0) return a;

    return gcd(b, a%b);
}

void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    unordered_map<int,int> mxForPrime;
    for (int i=0; i<N; ++i){
        int x = a[i];

        while (x > 1){
            int div = mindiv[x];
            while (x % div == 0){
                x /= div;
            }

            if (mxForPrime[div] > a[i]){
                cout << "NO\n";
                return;
            }
            mxForPrime[div] = a[i];
        }
    }

    cout << "SI\n";
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    sieve(MAX+1);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}