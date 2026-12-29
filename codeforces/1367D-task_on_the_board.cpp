#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int NUM_CHARS = 'z'-'a'+1;

void solve(){
    vector<int> cnt(NUM_CHARS, 0);
    string chars; cin >> chars;
    for (char c : chars) cnt[c-'a']++;

    int M; cin >> M;
    vector<int> b(M);
    for (int & x : b) cin >> x;

    vector<int> lvl(M, -1), c(M, 0);
    vector<int> lvlCnt;
    int rest=M;
    int k=0;
    while (rest > 0){
        int actCnt=0;
        for (int i=0; i<M; ++i){
            if (lvl[i]==-1 && c[i] == b[i]){
                lvl[i] = k;
                --rest;
                ++actCnt;
            }
        }
        lvlCnt.push_back(actCnt);

        int cntLeft = 0, sumPosLeft = 0;
        for (int i = 0; i < M; ++i) {
            if (lvl[i] == k) {
                cntLeft++;
                sumPosLeft += i;
            } else if (lvl[i] == -1) {
                c[i] += cntLeft * i - sumPosLeft;
            }
        }

        int cntRight = 0, sumPosRight = 0;
        for (int i = M-1; i >= 0; --i) {
            if (lvl[i] == k) {
                cntRight++;
                sumPosRight += i;
            } else if (lvl[i] == -1) {
                c[i] += sumPosRight - cntRight * i;
            }
        }

        ++k;
    }
    
    vector<char> charForLvl(k);
    int j=NUM_CHARS-1;
    for (int i=0; i<k; ++i){
        while (j >= 0 && cnt[j] < lvlCnt[i]){
            --j;
        }

        charForLvl[i] = (char)('a' + j);
        cnt[j] -= lvlCnt[i];
        --j;
    }

    for (int i=0; i<M; ++i){
        cout << charForLvl[lvl[i]];
    }
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}