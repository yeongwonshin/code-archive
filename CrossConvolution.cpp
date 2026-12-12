#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K, S;
    cin >> N >> M >> K >> S;

    vector<vector<long long>> A(N + 1, vector<long long>(M + 1));
    vector<vector<long long>> row(N + 1, vector<long long>(M + 1, 0));
    vector<vector<long long>> col(N + 1, vector<long long>(M + 1, 0));

    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= M; j++) {
            cin >> A[i][j];

            row[i][j] = row[i][j - 1] + A[i][j];
            col[i][j] = col[i - 1][j] + A[i][j];
        }
    }

    int mid = K / 2;

    for (int i = 1; i + K - 1 <= N; i += S) {
        for (int j = 1; j + K - 1 <= M; j += S) {

            int r = i + mid;
            int c = j + mid;

            long long horizontal = row[r][j + K - 1] - row[r][j - 1];
            long long vertical = col[i + K - 1][c] - col[i - 1][c];

            long long ans = horizontal + vertical - A[r][c];

            if (j != 1) cout << ' ';
            cout << ans;
        }

        cout << '\n';
    }

    return 0;
}