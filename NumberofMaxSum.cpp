#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    cin >> N;

    vector<long long> A(N);

    for (int i = 0; i < N; i++)
        cin >> A[i];

    long long maxSum = LLONG_MIN;
    long long cnt = 0;

    for (int l = 0; l < N; l++) {
        long long sum = 0;

        for (int r = l; r < N; r++) {
            sum += A[r];

            if (sum > maxSum) {
                maxSum = sum;
                cnt = 1;
            }
            else if (sum == maxSum) {
                cnt++;
            }
        }
    }

    cout << maxSum << " " << cnt << '\n';
}