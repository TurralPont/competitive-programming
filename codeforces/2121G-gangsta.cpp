#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define int long long

// max(n0, n1) = max(n0-n1, 0) + n1

struct fenwick_tree{
    int N;
    vector<int> BIT;

    fenwick_tree(int sz) : N(sz+1), BIT(sz+1, 0) {};

    void insert(int pos){
        while (pos <= N){
            BIT[pos]++;
            pos = (pos | (pos+1));
        }
    }

    int get(int pos){
        int res=0;
        while (pos >= 0){
            res += BIT[pos];

            pos = (pos & (pos+1)) - 1;
        }
        return res;
    }
};

void solve(){
    int N; cin >> N;
    string s; cin >> s;

    vector<int> pref(N+1); pref[0] = 0;
    for (int i=1; i<=N; ++i){
        pref[i] = pref[i-1] + (s[i-1] == '0' ? +1 : -1);
    } 

    int res=0;
    for (int i=0; i<N; ++i){
        if (s[i] == '1'){
            res += (i+1) * (N-i); // how many intervals count this '1'?
        }
    }

    int M = 2*N+1;
    fenwick_tree Lower(M); // -N -N+1 ... 0 ..... N-1 N
    for (int i=0; i<=N; ++i){
        int p = pref[i];
        res += p * Lower.get(p+N);

        Lower.insert(p+N);
    }

    fenwick_tree Upper(M);
    for (int i=N; i >=0; --i){
        int p = pref[i];
        res -= p * Upper.get(M - (p+N) -1);

        Upper.insert(M - (p+N) -1);
    }

    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}