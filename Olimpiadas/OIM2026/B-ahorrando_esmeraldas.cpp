#include <iostream>
#include <vector>
#include <string>
#include <map>

using namespace std;

#define int long long
#define pi pair<int,int>

const int INF = 3e18;

int getId(string & rec, map<string,int> & recId, int & N, vector<vector<vector<pi> > > & G, vector<int> & prices){
    int id;
    if (!recId.count(rec)){
        id = N;
        G.push_back(vector<vector<pi> >());
        prices.push_back(INF);
        recId[rec] = N++;
    } else {
        id = recId[rec];
    }

    return id;
}

int dfs(int i, vector<vector<vector<pi> > > & G, vector<int> & dp, vector<int> & prices){
    if (dp[i] != -1) return dp[i];

    int op1 = prices[i];
    if (G[i].empty()) return dp[i] = op1;

    int op2=INF;
    for (vector<pi> receta : G[i]){
        int ans=0;
        for (auto [j, w] : receta){
            ans += w * dfs(j, G, dp, prices);
        }
        op2 = min(op2, ans);
    }

    return dp[i] = min(op1, op2);
}

bool solve(){
    int N=0;
    map<string,int> recId;
    vector<int> prices;

    int T; cin >> T;
    if (T == -1) return false;

    for (int i=0; i<T; ++i){
        string rec; cin >> rec;
        int price; cin >> price;

        recId[rec] = N++;
        prices.push_back(price);
    }

    vector<vector<vector<pi> > > G(N);

    int R; cin >> R;
    for (int i=0; i<R; ++i){
        string rec; cin >> rec;
        int u = getId(rec, recId, N, G, prices);

        int SR; cin >> SR;
        vector<pi> receta(SR);
        for (int j=0; j<SR; ++j){
            int w; cin >> w;
            string sonRec; cin >> sonRec;
            int v = getId(sonRec, recId, N, G, prices);

            receta[j] = pi(v,w);
        }
        G[u].push_back(receta);
    }

    vector<int> dp(N, -1);

    int res=0;
    int M; cin >> M;
    while (M--){
        int units; cin >> units;
        string rec; cin >> rec;
        int id = recId[rec];

        res += units * dfs(id, G, dp, prices);
    }

    cout << res << '\n';
    return true;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while (solve());
    return 0;
}