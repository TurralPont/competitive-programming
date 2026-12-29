#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Trie {
    vector<vector<int> > G;
    vector<int> dp;
    int N;

    Trie() {
        N = 1;
        dp.assign(1,0);

        G.assign(1, vector<int>(26, -1));
    }

    void insert(string & s){
        int v=0;
        for (char & c : s){
            int x = c-'a';

            if (G[v][x] == -1){
                G.push_back(vector<int>(26,-1));
                dp.push_back(0);
                G[v][x] = N;
                v = N++;
            } else {
                v = G[v][x];
            }
            
            dp[v]++;
        }
    }

    int get(string & s){
        int v=0;
        for (char & c : s){
            int x = c-'a';

            if (G[v][x] == -1){
                return 0;
            }

            v = G[v][x];
        }

        return dp[v];
    }
};


void solve(){
    int N, Q; cin >> N >> Q;

    Trie Todo;
    for (int i=0; i<N; ++i){
        string s; cin >> s;
        Todo.insert(s);
    }

    while (Q--){
        string s; cin >> s;
        cout << Todo.get(s) << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}