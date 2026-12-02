/*Travelling
문제
1번부터 N번까지 번호가 매겨진 N개의 국가가 있다. 국가 사이에는 이동할 수 있는 도로가 존재한다.

한 학생이 어느 한 국가에서 출발하여 모든 국가를 정확히 한 번씩 방문한 뒤, 다시 출발한 국가로 돌아오는 여행을 계획하고 있다.

그러나 국가 사이를 이동할 때 출입국 심사에 필요한 비용이 서로 다르다. 또한 이동 비용은 대칭적이지 않다. 즉, 국가 A에서 국가 B로 이동하는 비용과 국가 B에서 국가 A로 이동하는 비용은 서로 다를 수 있다.

학생은 모든 국가를 방문하고 출발 국가로 돌아오는 데 필요한 총비용을 최소화하고자 한다.

국가의 수 N과 각 국가 사이의 이동 비용이 주어졌을 때, 모든 국가를 정확히 한 번씩 방문하고 출발 국가로 돌아오는 데 필요한 최소 비용을 구하는 프로그램을 작성하시오.
입력
첫 번째 줄에 국가의 수 N이 주어진다.

두 번째 줄부터 N개의 줄에 걸쳐 각 국가 사이의 이동 비용을 나타내는 N×N 행렬이 주어진다.

행렬의 i번째 행, j번째 열에 있는 정수는 i번 국가에서 j번 국가로 이동하는 비용을 의미한다.
출력
모든 국가를 정확히 한 번씩 방문한 뒤 출발 국가로 돌아오는 데 필요한 최소 비용을 출력한다.
*/
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
//비트마스킹 + DP
//완전탐색으로 해결하려면 너무 많이 시간소요. 따라서 비트마스킹 DP사용
int travelling(int N, const vector<vector<int>> &cost_graph) {
    const long long INF = 1LL<<60;//아직 도달치 못했음을 나타냄.
    int FULL = (1<<N)-1;//모든 국가 방문한 상태.
    vector<vector<long long>> dp(1<<N, vector<long long>(N, INF));
   //dp[mask][i]: mask에 해당하는 국가는 모두 방문했고, 현재 i+1번 국가일 때의 최소 누적 비용
    dp[1][0]=0;//i=0: 현재 위치는 1번 국가
    for(int mask=1;mask<=FULL;mask++){
        for(int i =0;i<N;i++){
            if(dp[mask][i]==INF) continue;
    //dp[1][2]: 1번 국가만 방문했는데, 현재 3번 국가에 있다-->말이 안되므로 INF가 그대로 저장
    //dp[6][2]: 1번 국가에서 출발한 건데, mask상에는 1이 선택되지 않음. 따라서 해당 상태는 도달 불가.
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