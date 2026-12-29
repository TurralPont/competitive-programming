#include <iostream>
#include <vector>
#include <deque>
#include <math.h>

using namespace std;

void solve(){
    int N; cin >> N;
    int S = sqrt(N)+1;
    
    vector<deque<int> > blocks(S+1);
    vector<vector<int> > cnt(S+1, vector<int>(N+1, 0));
    for (int i=0; i<N; ++i){
        int x; cin >> x;

        int bl = i / S;
        blocks[bl].push_back(x);
        cnt[bl][x]++;
    }

    int lastAns=0;
    int Q; cin >> Q;
    while(Q--){
        int tp; cin >> tp;

        int lp, rp; cin >> lp >> rp; // l prima r prima
        int l = (lp + lastAns - 1) % N;
        int r = (rp + lastAns - 1) % N;

        if (l > r) swap(l,r);

        if (tp == 1){
            if (l / S == r / S){
                int bl = l/S;
                
                int rEl = blocks[bl][r % S];
                blocks[bl].erase(blocks[bl].begin() + (r%S));
                blocks[bl].insert(blocks[bl].begin() + (l%S), rEl);

                continue;
            }

            int bl1 = l/S, bl2 = r/S;
            int st = bl1;
            while (st < bl2){
                int nw = blocks[st].back();
                blocks[st].pop_back();
                cnt[st][nw]--;

                blocks[st+1].push_front(nw);
                cnt[st+1][nw]++;

                st++;
            }

            int rEl = blocks[bl2][r % S + 1];
            blocks[bl2].erase(blocks[bl2].begin() + (r%S + 1));
            cnt[bl2][rEl]--;

            blocks[bl1].insert(blocks[bl1].begin() + (l%S), rEl);
            cnt[bl1][rEl]++;

        } else if (tp == 2){
            int kp; cin >> kp;
            int K = ((kp + lastAns -1) % N) + 1;

            int res=0;
            auto it = blocks[l / S].begin() + l%S;
            while (l % S != 0 && l <= r){
                if (*it == K){
                    ++res;
                }

                ++it;
                ++l;
            }

            while (l + S - 1 <= r){
                res += cnt[l / S][K];
                l += S;
            }

            it = blocks[l/S].begin();
            while (l <= r){
                if (*it == K){
                    ++res;
                }

                ++it;
                ++l;
            }

            cout << res << '\n';
            lastAns = res;
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}