#include <iostream>
#include <vector>
#include <algorithm>
#include <set>

using namespace std;

int log2_floor(int num){
    return __builtin_clz(1) - __builtin_clz(num);
}

void solve(){
    int N; cin >> N;

    vector<int> a(N-1);
    for (int & x : a) cin >> x;

    vector<int> c(N); c[0] = 0;
    for (int i=1; i<N; ++i){
        c[i] = c[i-1] ^ a[i-1];
    }

    int M = log2_floor(2*N) + 1;
    vector<int> cnt(M+1, 0);
    for (int i=0; i<=N-1; ++i){
        for (int j=0; j<=M; ++j){
            if ((i & (1<<j))){
                cnt[j]++;
            }
        }
    }

    int k=0;
    for (int j=0; j<=M; ++j){
        int act=0;
        for (int i=0; i<N; ++i){
            if (c[i] & (1 << j)){
                act++;
            }
        }

        if (act != cnt[j]){
            k |= (1 << j);
        }
    }

    for (int n : c) cout << (n ^ k) << ' ';
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}