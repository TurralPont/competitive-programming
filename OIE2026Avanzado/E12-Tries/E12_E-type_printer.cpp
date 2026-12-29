#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Trie {
    int N, M;
    vector<bool> word;
    vector<vector<int> > G;

    Trie() : N(1), word(1, false), G(1, vector<int>(26,-1)) {}

    void insert(string & s){
        int v=0;
        
        for (char & c : s){
            int x = c-'a';

            if (G[v][x] == -1){
                G.push_back(vector<int>(26,-1));
                G[v][x] = N;
                word.push_back(false);
                v = N++;
            } else {
                v = G[v][x];
            }
        } 
        word[v] = true;
    }

    void getRes(int v, int ix, string & end){
        if (word[v]){
            cout << "P\n";
        }

        if (ix >= (int)end.size()) return;

        int p = (ix == -1 ? -1 : end[ix] - 'a');
        for (int i=0; i<26; ++i){
            if (i == p || G[v][i] == -1) continue;

            cout << (char)(i+'a') << '\n';
            getRes(G[v][i], -1, end);
            cout << "-\n";
        }

        if (p != -1){
            cout << end[ix] << '\n';
            getRes(G[v][p], ix+1, end);
        }
    }

    void getRes(string & end){
        getRes(0, 0, end);
    }
};

void solve(){
    int N; cin >> N;

    Trie Words;
    string longest;
    for (int i=0; i<N; ++i){
        string s; cin >> s;

        if (s.size() > longest.size()){
            longest = s;
        }

        Words.insert(s);
    }

    cout << 2*(Words.N - 1) - (int)(longest.size()) + N << '\n';
    Words.getRes(longest);
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}