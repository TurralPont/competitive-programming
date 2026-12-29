#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

#define int long long

const int MAX_N = 2e5+67;
const int INF = 1e18;

vector<int> primes;
vector<int> mindiv;

void criba(int N){
    mindiv.assign(N+67, -1);
    for (int i=2; i<=N; ++i){
        if (mindiv[i] == -1){
            mindiv[i] = i;
            primes.push_back(i);
        }

        for (int j : primes){
            if (j > mindiv[i] || i*j > N) break;

            mindiv[i*j] = j;
        }
    }
}

vector<int> getDivs(int x){
    vector<int> res;
    while (x > 1){
        int p = mindiv[x];
        res.push_back(p);
    
        while (x % p == 0) x /= p;
    }

    return res;
}

void solve(){
    int N; cin >> N;

    vector<int> a(N), b(N);
    for (int & x : a) cin >> x;
    for (int & x : b) cin >> x;

    unordered_map<int, int> cnt;
    for (int x : a){
        for (int p : getDivs(x)){
            cnt[p]++;
            
            if (cnt[p] >= 2) {
                cout << "0\n";
                return;
            }
        }
    }

    int res=INF;
    if (cnt[2] > 0){
        for (int i=0; i<N; ++i){
            if (a[i]%2 == 1){
                res = min(res, b[i]);
            }
        }
    } else {
        int mn1=INF, mn2=INF;
        for (int i=0; i<N; ++i){
            if (b[i] <= mn1){
                mn2 = mn1;
                mn1 = b[i];
            } else if (b[i] < mn2){
                mn2 = b[i];
            }
        }

        res = min(res, mn1+mn2);
    }

    for (int i=0; i<N; ++i){
        int x = a[i]+1;

        for (int p : getDivs(x)){ // a, a+1 are coprime
            if (cnt[p]){
                res = min(res, b[i]);
            }
        }
    }

    int mn=INF, mnId;
    int mnCnt=1;
    for (int i=0; i<N; ++i){
        if (b[i] <= mn){
            mnCnt = (b[i] == mn ? mnCnt+1 : 1);
            mn = b[i];
            mnId = i;
        }
    }

    if (mnCnt > 1) {
        cout << res << '\n';
        return;
    }

    for (auto [p, c] : cnt){
        if (c == 0 || a[mnId] % p == 0) continue;
        
        res = min(res, (p - a[mnId]%p) * b[mnId]);
    }

    cout << res << '\n';
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    criba(MAX_N);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}