/*
[문제] 알파벳 중복의 예외

R × C 크기의 보드가 주어진다.

각 칸에는 A부터 O까지의 알파벳 중 하나가 존재한다.

말은 (0, 0)에서 출발하여 상하좌우로 이동한다.

다음 조건을 만족해야 한다.

1. 동일한 칸을 두 번 방문할 수 없다.
2. 원칙적으로 같은 알파벳을 두 번 사용할 수 없다.
3. 단, 전체 경로에서 한 종류의 알파벳에 한하여
   두 번까지 사용할 수 있다.
4. 어떤 알파벳도 세 번 이상 사용할 수 없다.

조건을 만족하며 방문할 수 있는 최대 칸 수를 구하라.

[입력]
R C
R개의 보드 문자열

[제한 조건]
1 <= R, C <= 6
알파벳은 A ~ O만 등장한다.

[예제 입력]
2 3
ABA
CDE

[예제 출력]
6

[예제 설명]
A -> B -> A -> E -> D -> C

알파벳 A만 두 번 사용하였다.

[시간복잡도]
최대 탐색 깊이를 D라 하면 O(3^D)
D <= 16

[핵심]
칸의 방문 정보와 알파벳별 사용 횟수,
중복 허용 기회를 사용했는지에 관한 정보를 관리한다.
*/

#include <bits/stdc++.h>
using namespace std;

int R, C;
string board[7];

// 동일한 칸을 다시 방문하는 것을 방지
bool visited[7][7];

// 각 알파벳이 현재 경로에서 사용된 횟수
int used[15];

int answer = 0;
int upperBound;

int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

void dfs(int x, int y, int depth, bool duplicated) {
    answer = max(answer, depth);

    // 이론적으로 가능한 최대 길이를 달성했다면 종료
    if (answer == upperBound)
        return;

    for (int d = 0; d < 4; d++) {
        int nx = x + dx[d];
        int ny = y + dy[d];

        if (nx < 0 || nx >= R || ny < 0 || ny >= C)
            continue;

        if (visited[nx][ny])
            continue;

        int alpha = board[nx][ny] - 'A';

        // 어떤 알파벳도 3번 이상 사용할 수 없다.
        if (used[alpha] == 2)
            continue;

        // 중복 허용 기회를 이미 사용했다면
        // 다른 알파벳을 중복해서 사용할 수 없다.
        if (used[alpha] == 1 && duplicated)
            continue;

        // 이미 사용한 알파벳이면 중복 허용 기회를 소모한다.
        bool nextDuplicated =
            duplicated || (used[alpha] == 1);

        // 상태 변경
        visited[nx][ny] = true;
        used[alpha]++;

        dfs(nx, ny, depth + 1, nextDuplicated);

        // 백트래킹: 상태 복원
        visited[nx][ny] = false;
        used[alpha]--;

        if (answer == upperBound)
            return;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> R >> C;

    bool exist[15] = {};

    for (int i = 0; i < R; i++) {
        cin >> board[i];

        for (char c : board[i])
            exist[c - 'A'] = true;
    }

    int distinct = 0;

    for (int i = 0; i < 15; i++) {
        if (exist[i])
            distinct++;
    }

    // 서로 다른 알파벳 종류 수 + 중복 허용 1회
    upperBound = min(R * C, distinct + 1);

    visited[0][0] = true;
    used[board[0][0] - 'A'] = 1;

    dfs(0, 0, 1, false);

    cout << answer << '\n';

    return 0;
}