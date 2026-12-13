/*
[문제] Maximum Submatrix Sum (최대 부분 행렬 합)

N × M 크기의 정수 행렬 A가 주어진다.

행렬에서 연속된 행과 연속된 열을 선택하여
직사각형 형태의 부분 행렬을 구성할 수 있다.

가능한 모든 부분 행렬 중 원소의 합이 최대인
부분 행렬의 합을 구하라.

단, 빈 부분 행렬도 선택할 수 있으며,
빈 부분 행렬의 합은 0이다.

[입력]
첫째 줄에 N, M이 주어진다.
이후 N개의 줄에 M개의 정수가 주어진다.

[제한 조건]
1 <= N <= M <= 100,000
1 <= N * M <= 100,000
-10,000 <= A[i][j] <= 10,000

[출력]
부분 행렬의 최대 합을 출력한다.

[예제 입력]
4 5
1 2 -1 -4 -20
-8 -3 4 2 1
3 8 10 1 3
-4 -1 1 7 -6

[예제 출력]
29

[최대 합을 갖는 부분 행렬]
-3  4  2
 8 10  1
-1  1  7*/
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