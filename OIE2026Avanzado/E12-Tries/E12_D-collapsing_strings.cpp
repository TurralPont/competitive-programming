#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define int long long

struct Trie {
    int N, numWords, sumLengths;
    vector<int> numSons;
    vector<vector<int> > G;

    Trie() : N(1), numWords(0), sumLengths(0), numSons(1, 0), G(1, vector<int>(26,-1)) {}

    void insert(string & s){
        ++numWords;
        sumLengths += (int)s.size();

        int v=0;
        for (char & c : s){
            int x = c-'a';

            if (G[v][x] == -1){
                numSons.push_back(0);
                G.push_back(vector<int>(26,-1));
                G[v][x] = N;
                v = N++;
            } else {
                v = G[v][x];
            }

            numSons[v]++;
        }
    }

    int get(string & s){
        int M = s.size();
        int res = sumLengths + numWords * M; // suppose there is no collision at all 

        int v=0;
        for (int i=M-1; i>=0; --i){
            int x = s[i] - 'a';

            if (G[v][x]==-1){
                break;
            }
            v = G[v][x];

            res -= 2*numSons[v]; // how many words have that prefix (we delete one more letter)
        }

        return res;
    }
};

void solve(){
    int N; cin >> N;

    vector<string> a(N);
    Trie Words;

    for (int i=0; i<N; ++i){
        string s; cin >> s;
        a[i] = s;

        Words.insert(s);
    }

    int res=0;
    for (int i=0; i<N; ++i){
        res += Words.get(a[i]);
    }
    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}