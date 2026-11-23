#include <iostream>
#include <string>
#include <vector>
#include <bits/stdc++.h>
using namespace std;

void solve(int row , int col ,vector<vector<int>>& maze , vector<vector<int>> & visited , string path , vector<string> & ans , int n){

    // Base Case
    if(row == n-1 && col == n-1){
        ans.push_back(path);
        return;
    }

    int dr[] = {1,0,0,-1};
    int dc[] = {0,-1,1,0};
    char dir[] = {'D' ,'L' , 'R' ,'U'};

    for (int i = 0 ; i<4 ;i++){
        int nr = row + dr[i];
        int nc = col + dc[i];
    

        if(nr >= 0 && nr< n && nc >= 0 && nc < n && maze[nr][nc] == 1 && visited[nr][nc] == 0){

            visited[nr][nc] = 1 ;
            solve(nr , nc , maze , visited , path + dir[i] , ans ,n);
            visited[nr][nc] = 0 ; //backtrack
        }
    }
}

vector<string> findPaths(vector<vector<int>>& maze, int n) {
    vector<string> ans;

    if (maze[0][0] == 0 || maze[n-1][n-1] == 0)
        return ans;

    vector<vector<int>> visited(n, vector<int>(n, 0));

    visited[0][0] = 1;

    solve(0, 0, maze, visited, "", ans, n);

    return ans;
}



int N;
int board[20][20];

// 8 possible knight moves
int dx[] = {2, 1, -1, -2, -2, -1, 1, 2};
int dy[] = {1, 2, 2, 1, -1, -2, -2, -1};

bool isSafe(int x, int y)
{
    return (x >= 0 && x < N &&
            y >= 0 && y < N &&
            board[x][y] == -1);
}

bool solveKnightTour(int x, int y, int move)
{
    // All squares visited
    if (move == N * N)
        return true;

    for (int k = 0; k < 8; k++)
    {
        int nx = x + dx[k];
        int ny = y + dy[k];

        if (isSafe(nx, ny))
        {
            board[nx][ny] = move;

            if (solveKnightTour(nx, ny, move + 1))
                return true;

            // Backtracking
            board[nx][ny] = -1;
        }
    }

    return false;
}



int main() {
    // vector<vector<int>> maze = {
    //     {1, 0, 0, 0},
    //     {1, 1, 0, 1},
    //     {0, 1, 1, 1},
    //     {0, 0, 0, 1}
    // };

    // int n = maze.size();

    // vector<string> ans = findPaths(maze, n);

    // for (string path : ans) {
    //     cout << path << endl;
    // }



    cin >> N;

    // Initialize board
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            board[i][j] = -1;

    // Knight starts at first cell
    board[0][0] = 0;

    if (solveKnightTour(0, 0, 1))
    {
        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
                cout << board[i][j] << " ";
            cout << endl;
        }
    }
    else
    {
        cout << "No solution exists";
    }


    return 0;
}