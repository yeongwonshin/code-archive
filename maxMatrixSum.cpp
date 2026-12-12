#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<vector<int>> A(N, vector<int>(M));

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cin >> A[i][j];
        }
    }

    int ans = 0;
    vector<int> sum(M);

    // 부분 행렬의 시작 행
    for (int top = 0; top < N; top++) {

        // 새로운 시작 행을 선택했으므로 초기화
        fill(sum.begin(), sum.end(), 0);

        // 부분 행렬의 끝 행
        for (int bottom = top; bottom < N; bottom++) {

            int cur = 0;

            for (int j = 0; j < M; j++) {

                // top부터 bottom까지의 각 열의 누적합
                sum[j] += A[bottom][j];

                // Kadane's Algorithm
                cur = max(0, cur + sum[j]);

                ans = max(ans, cur);
            }
        }
    }

    cout << ans << '\n';

    return 0;
}