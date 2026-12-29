#include <iostream>
#include <vector>
#include <queue>
#include <map>

using namespace std;

#define int long long

void solve(){
    int N, M; cin >> N >> M;

    map<int, int> dist;
    queue<int> q;
    for (int i=0; i<N; ++i){
        int x; cin >> x;

        dist[x] = 0;
        q.push(x);
    }

    int res=0;
    int ppl=M+N;
    vector<int> resVec;
    while (ppl-- && !q.empty()){
        int u = q.front(); q.pop();

        res += dist[u];
        if (ppl < M) resVec.push_back(u);

        int v1=u-1, v2=u+1;

        if (!dist.count(v1)){
            dist[v1] = dist[u]+1;
            q.push(v1);
        }

        if (!dist.count(v2)){
            dist[v2] = dist[u]+1;
            q.push(v2);
        }
    }

    cout << res << '\n';
    for (int p : resVec) cout << p << ' ';
    cout << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}