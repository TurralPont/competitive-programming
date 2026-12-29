#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
    int N, M; cin >> N >> M;

    vector<int> f(N+1);
    f[1] = 1;

    int sum=1;
    for (int x=2; x<=N; ++x){
        f[x] = sum;

        int end = N;
        for (int y=1; y*y <= x; ++y){
            int l = (x/(y+1))+1, r = x/y;
            int d = r-l+1;

            end = min(end, l);
            
            f[x] += d * f[y] % M;
            f[x] %= M;
        }
        
        for (int z=2; z < end; ++z){
            f[x] += f[x/z];
            f[x] %= M;
        }

        sum += f[x];
        sum %= M;
    }

    cout << f[N] % M << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}