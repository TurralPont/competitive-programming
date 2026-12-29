#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <stack>
#include <set>
#include <queue>

using namespace std;

#define int long long
#define pi pair<int,int>

const int modI[4] = {-1, 0, +1, 0};
const int modJ[4] = {0, +1, 0, -1};

void dfs(int x, int y, vector<string> & Floor, vector<vector<int>> & Biy, int & fiId, int & crId){
    if (Biy[x][y] != -1 || Floor[x][y] == '#') return;

    stack<pi> rec;
    rec.push({x,y});
    char c = Floor[x][y];

    Biy[x][y] =  (c == '.' ? fiId : crId);

    while (!rec.empty()){
        auto [i,j] = rec.top(); rec.pop();

        for (int k=0; k<4; ++k){
            int ni = i+modI[k], nj = j+modJ[k];
            char nc = Floor[ni][nj];

            if (nc == '#' || nc != c || Biy[ni][nj] != -1) continue;

            Biy[ni][nj] = (c == '.' ? fiId : crId);
            rec.push({ni,nj});
        }
    }

    if (c == '.'){
        ++fiId;
    } else {
        ++crId;
    }
}

pi coord(){
    int x, y; cin >> x >> y;
    --x; --y;
    swap(x,y); // x the row and y the column

    return {x,y};
}

void solve(){
    int N, M; cin >> N >> M; // F, C
    swap(N,M);

    vector<string> Floor(N);
    for (string & s : Floor) cin >> s;

    int fiId=0, crId=0;
    vector<vector<int> > Biy(N, vector<int>(M, -1));
    for (int i=0; i<N; ++i){
        for (int j=0; j<M; ++j){
            if (Floor[i][j] == '#' || Biy[i][j] != -1) continue;

            dfs(i, j, Floor, Biy, fiId, crId);
        }
    }

    vector<vector<int> > G(fiId);
    set<pi> edgeG;
    for (int i=0; i<N; ++i){
        for (int j=0; j<M; ++j){
            if (Floor[i][j] != '.') continue;
            
            int u = Biy[i][j];

            for (int k=0; k<4; ++k){
                int ni = i+modI[k], nj = j+modJ[k];

                if (Floor[ni][nj] != '*') continue;

                int v = Biy[ni][nj];

                if (edgeG.count({u,v})) continue;

                G[u].push_back(v);
                edgeG.insert({u,v});
            }
        }
    }

    vector<vector<int> > H(crId);
    vector<vector<bool> > edgeH(crId, vector<bool>(crId, false));
    for (vector<int> & nodes : G){
        int K = nodes.size();
        for (int i=0; i<K; ++i){
            for (int j=i+1; j<K; ++j){
                int u = nodes[i], v = nodes[j];

                if (edgeH[u][v]) continue;

                H[u].push_back(v);
                H[v].push_back(u);

                edgeH[u][v] = true;
                edgeH[v][u] = true;
            }
        }
    }

    int Q; cin >> Q;
    while (Q--){
        auto [x1, y1] = coord();
        auto [x2, y2] = coord();

        int O = Biy[x1][y1], D = Biy[x2][y2];
        vector<int> dist(crId, -1);
        queue<int> q;

        if (O == D){
            cout << "0\n";
            continue;
        }

        int res = -1;
        for (int r : G[O]){
            q.push(r);
            dist[r] = 1;

            if (edgeG.count({D, r})){
                res = 1;
                break;
            }
        }

        while (!q.empty() && res == -1){
            int u = q.front(); q.pop();

            for (int v : H[u]){
                if (dist[v] != -1) continue;

                dist[v] = dist[u]+1;
                q.push(v);

                if (edgeG.count({D, v})){
                    res = dist[v];
                    break;
                }
            }
        }

        cout << res << '\n';
    }
    cout << "---\n";
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}