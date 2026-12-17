#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N;
    cin >> N;

    vector<vector<int>> A(N, vector<int>(N));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            cin >> A[i][j];

    vector<int> height(N, 0);
    //각 열마다 현재 행까지 위로 같은 색이 몇 칸 연속인지 저정
    
    int answer = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == 0 || A[i][j] != A[i-1][j])
                height[j] = 1;
      //첫행이면 1, 윗칸과 색이 다르면 끊겨서 첨 시작하는 게 되니까 1
            else
                height[j]++;
        }

        
        //바로 위 for문에서는 세로를 탐색했다면 아래에선 가로 탐색
        int j = 0;
        while (j < N) {
            int l = j;//같은 색 구간 시작점
            
            while (j < N && A[i][j] == A[i][l]) j++;
            int r = j - 1;//같은 색 구간 끝나는 지점

            stack<int> st;
     //스택은 height가 오름차순이 되도록 유지(아래의 for문과 while문이 그 로직)
    //스택의 탑에 있는 높이보다 작은 게 나오면 그 탑의 높이를 팝 시킴.

            for (int k = l; k <= r + 1; k++) {
         //마지막에 0을 넣어(스택에서 강제로 pop시키기 위함) 바닥까지 계산에 넣기 위해
                int curH = (k <= r ? height[k] : 0);//k=r+1이면 0(바닥)
                while (!st.empty() && height[st.top()] > curH) {
                    int h = height[st.top()];
                    st.pop();
                    int left = st.empty() ? l : st.top() + 1;
           //왼쪽에 나보다 작은 막대가 없으면 l
       
                    int width = k - left;
                    answer = max(answer, h * width);
    //오름차순 스택에서 계속 팝시키면서 h*width를 각각 구하고 max값 구하는 거   
                }
                st.push(k);
            }
        }/*처음엔 왜 모든 행을 검토해서 height를 최종 결정지은 후에 스택 이용한 넓이
        계산을 하지 않나 했는데, 같은 연속된 색이더라도 각 열마다 높이의 바닥이 되는
        행이 각기 다르기에 각 i에 대해 스택 계산을 해주는 거*/
    }

    cout << answer << "\n";
}
g