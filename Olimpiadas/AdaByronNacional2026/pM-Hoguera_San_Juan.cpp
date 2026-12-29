#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

#define int long long
#define pi pair<int,int>

void solve(){
    int N, H; cin >> N >> H;

    vector<int> Bons(N, 0), Heat(N,0);
    for (int i=0; i<H; ++i){
        int p, c; cin >> p >> c;
        Heat[p-1]+=c;
        Bons[p-1]++;
    }

    vector<int> res(N, 0);

    vector<int> auxBons = Bons;
    int sum=0, act=0;
    for (int i=0; i<N; ++i){
        int c = Heat[i];
        sum += c - act; // c=i, c-1=i+1, c-2 ... 0=i+c
        act += auxBons[i];
        if (c+i < N) auxBons[c+i]--;
        
        res[i] += sum;
    }
    
    sum=0; act=0;
    for (int i=N-1; i>=0; --i){
        int c = Heat[i];
        sum += c - act; // c=i, c-1=i+1, c-2 ... 0=i+c
        act += Bons[i];
        if (i-c >= 0) Bons[i-c]--;
        
        res[i] += sum - c;
    }

    for (int n : res) cout << n << ' ';
    cout << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}