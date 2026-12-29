#include <iostream>
#include <vector>
#include <string>
#include <queue>

using namespace std;

const char col[3] = {'r', 'g', 'b'};

void construct(){
    int N, M; cin >> N >> M;

    vector<vector<int> > G(N+1);
    for (int i=0; i<M; ++i){
        int u, v; cin >> u >> v;

        G[u].push_back(v);
        G[v].push_back(u);
    }

    vector<int> dist(N+1, -1);
    dist[1] = 0;
    queue<int> q;
    q.push(1);

    while (!q.empty()){
        int u = q.front(); q.pop();

        for (int v : G[u]){
            if (dist[v] == -1){
                dist[v] = dist[u]+1;
                q.push(v);
            }
        }
    }

    for (int i=1; i<=N; ++i){
        cout << col[dist[i] % 3];
    }
    cout << '\n';
}

// r -> g -> b -> r ....

void answer(){
    int Q; cin >> Q;

    while (Q--) {
        int d; cin >> d;

        int r=-1, g=-1, b=-1;
        for (int i=1; i<=d; ++i){
            char    c; cin >> c;

            if (c == 'r'){
                r = i;
            } else if (c == 'g'){
                g = i;
            } else if (c == 'b'){
                b = i;
            }
        }

        if (r == -1){
            cout << (b != -1 ? b : g) << '\n';
        } else if (g == -1){
            cout << (r != -1 ? r : b) << '\n';
        } else if (b == -1){
            cout << (g != -1 ? g : r) << '\n';
        } else {
            cout << "ERROR\n";
        }
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    string type; cin >> type;

    int T; cin >> T;
    while(T--) {
        if (type == "first"){
            construct();
        } else {
            answer();
        }
    }
    return 0;
}