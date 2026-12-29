#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define int long long

struct Trie {
    int N;
    vector<vector<int> > G;
    vector<int> dp, dpEnd;

    Trie() : N(1), G(1, vector<int>(26,-1)), dp(1, 0), dpEnd(1, 0) {}

    void insert(string & s){
        int v=0;
        
        for (char & c : s){
            dp[v]++;

            int x = c-'a';

            if (G[v][x] == -1){
                G.push_back(vector<int>(26,-1));
                dp.push_back(0);
                dpEnd.push_back(0);
                G[v][x] = N;
                v = N++;
            } else {
                v = G[v][x];
            }
        }   

        dpEnd[v]++;     
    }

    int getRes(int v, int d){
        int res = d * (dpEnd[v] * (dpEnd[v]-1) / 2 + dpEnd[v] * dp[v]);
        int nxt = dp[v];

        for (int u : G[v]){
            if (u != -1){
                res += getRes(u, d+1);
                nxt -= (dp[u]+dpEnd[u]);
                res += d * (dp[u]+dpEnd[u]) * nxt;
            }   
        }

        return res;
    }

    int getRes(){
        return getRes(0, 0);
    }
};

void solve(){
    int N; cin >> N;

    Trie Words;
    for (int i=0; i<N; ++i){
        string s; cin >> s;

        Words.insert(s);
    }

    cout << Words.getRes() << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}