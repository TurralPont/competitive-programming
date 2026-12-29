#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Trie {
    vector<vector<int> > G;
    int N;

    Trie() {
        N = 1;
        G.assign(1, vector<int>(2, -1));
    }

    void insert(int & s){
        int v=0;
        for (int j=31; j>=0; --j){
            int x = ((s & (1LL << j)) > 0);

            if (G[v][x] == -1){
                G.push_back(vector<int>(2,-1));
                G[v][x] = N;
                v = N++;
            } else {
                v = G[v][x];
            }
        }
    }

    int get(int & s){
        int v=0;
        int res=0;

        for (int j=31; j>=0; --j){
            int x = ((s & (1LL << j)) > 0) ^ 1;
            
            res = (res << 1);

            if (G[v][x] == -1){
                v = G[v][x^1];
            } else {
                ++res;
                v = G[v][x];
            }

        }
        
        return res;
    }
};


void solve(){
    int N; cin >> N;

    Trie Prefixes;
    int res=0, sum=0;
    for (int i=0; i<N; ++i){
        Prefixes.insert(sum);

        int x; cin >> x;
        sum ^= x;
        
        int best = Prefixes.get(sum);
        res = max(res, best);
    }

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}