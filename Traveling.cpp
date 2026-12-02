/*Travelling
There are 
N
N countries numbered from 
1
1 to 
N
N, and there are roads connecting some of these countries. A student is planning a round trip starting from one of these countries, visiting all 
N
N countries exactly once, and then returning to the starting country.

However, the effort (or cost) required to pass through the immigration checkpoints between countries varies, and the cost is not symmetric (i.e., the cost from country 
A
A to country 
B
B may differ from the cost from country 
B
B to country 
A
A). The student wants to minimize the total effort (or cost) required for this round trip.

Write a program to calculate the minimum cost of completing the round trip.

*/
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int travelling(int N, const vector<vector<int>> &cost_graph) {
    const long long INF = 1LL<<60;
    int FULL = (1<<N)-1;
    vector<vector<long long>> dp(1<<N, vector<long long>(N, INF));
    dp[1][0]=0;
    for(int mask=1;mask<=FULL;mask++){
        for(int i =0;i<N;i++){
            if(dp[mask][i]==INF) continue;
            for(int j=0;j<N;j++){
                if(mask&(1<<j))continue;
                int nextMask = mask|(1<<j);
                dp[nextMask][j]=min(dp[nextMask][j], dp[mask][i]+cost_graph[i][j]);
            }
        }
    }
    long long answer = INF;
    for(int i =0;i<N;i++){
        answer=min(answer, dp[FULL][i]+cost_graph[i][0]);
    }
    return answer;
}


int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<vector<int>> cost_graph(N, vector<int>(N));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> cost_graph[i][j];
        }
    }

    int ans = travelling(N, cost_graph);
    cout << ans << '\n';

    return 0;
}