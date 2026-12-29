#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

// Amogus trick >>>

#define int long long
#define pi pair<int,int>

const int MOD = 1e9+7;
const int MAX_A = 1e5+1;

vector<int> mindiv;
void criba(){
    vector<int> primes;
    mindiv.assign(MAX_A, -1);
    
    for (int i=2; i<MAX_A; ++i){
        if (mindiv[i] == -1){
            mindiv[i] = i;
            primes.push_back(i);
        }

        for (int j=0; j < (int)primes.size() && primes[j]*i < MAX_A && primes[j] <= mindiv[i]; ++j){
            mindiv[i * primes[j]] = primes[j];
        }
    }
}

int pot(int a, int b){
    if (b == 0) return 1;

    int x = pot(a, b/2);
    if (b % 2 == 0){
        return x*x % MOD;
    } else {
        return x*x %MOD *a %MOD;
    }
}

struct DSU {
    int numComps;
    vector<int> p;

    DSU(int sz) : numComps(sz), p(sz, -1) {}

    int find(int i){
        return (p[i] < 0 ? i : p[i] = find(p[i]));
    }

    bool related(int i, int j){
        return find(i) == find(j);
    }

    void merge(int i, int j){
        int x = find(i), y = find(j);

        if (x == y) return;

        if (p[x] < p[y]) swap(x,y);

        --numComps;
        p[y] += p[x];
        p[x] = y;
    }
};

bool update(int x, int i, int N, unordered_map<int,pi> & primeUp, unordered_map<int,pi> & primeDown, DSU & UFDS){
    while (x > 1){
        int p = mindiv[x];
        while (x % p == 0){
            x /= p;
        }

        if (primeUp.count(p)){
            if (primeUp[p].second != -1){
                return false;
            }

            int j = primeUp[p].first;
            if (j != i){
                UFDS.merge(i, j+N);
                UFDS.merge(i+N, j);
            } 

            primeUp[p].second = i;
        } else {
            primeUp[p] = pi(i, -1);
        }

        if (primeDown.count(p)){
            if (primeDown[p].second != -1){
                return false;
            }

            int j = primeDown[p].first;
            if (j != i){
                UFDS.merge(i, j);
                UFDS.merge(i+N, j+N);
            } 
        }
    }

    return true;
}

void solve(){
    int N; cin >> N;

    vector<pi> a(N);
    for (pi & x : a) cin >> x.first >> x.second;

    DSU UFDS(2*N);
    unordered_map<int,pi> primeUp, primeDown;
    for (int i=0; i<N; ++i){
        auto [x,y] = a[i];

        int res = true;
        res &= update(x, i, N, primeUp, primeDown, UFDS);
        res &= update(y, i, N, primeDown, primeUp, UFDS);

        if (!res){
            cout << "0\n";
            return;
        }
    }

    for (int i=0; i<N; ++i){
        if (UFDS.related(i, i+N)){
            cout << "0\n";
            return;
        }
    }

    cout << pot(2, UFDS.numComps / 2) << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    criba();

    int T; cin >> T;
    while (T--) solve();
    return 0;
}