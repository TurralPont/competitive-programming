#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define int long long

int pot(int a, int b, int MOD){
    if (b == 0) return 1;

    int x = pot(a, b/2, MOD);
    if (b % 2 == 0){
        return x*x %MOD;
    } else {
        return x*x %MOD * a %MOD;
    }
}

vector<int> advance(int p, int N, vector<int> & a){
    vector<int> res(N);
    for (int i=0; i<N; ++i){
        int l = ((i-p) % N + N) %N;
        int r = ((i+p) % N + N) %N;

        res[i] = (a[l] ^ a[r]);
    }
    
    return res;
}

void solve(){
    int N, K; cin >> N >> K;
    string num; cin >> num;

    vector<int> a(N);

    for(int i=0; i<N; ++i){
        a[i] = num[i]-'0';
    }
    
    for (int j=0; j<63; ++j){
        if (K & (1LL << j)){
            a = advance((1LL << j), N, a);
        }
        
    }

    for (int n : a) cout << n;
    cout << '\n';
}

signed main(){
    int T; cin >> T;
    while(T--) solve();
    return 0;
}