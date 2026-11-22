#include <iostream>
#include <string>
#include <vector>
using namespace std;

void printArr(int arr[] , int n){
    for(int i =0 ; i<n ; i++ ){
        cout << arr[i] << " " ;
    }
    cout << endl;
}

void changeArr(int arr[] , int n , int i){
    if(i==n){
        printArr(arr , n);
        return;
    }
    arr[i] = i+1;
    changeArr(arr , n , i+1);
    arr[i] -= 2 ; 
}

void printSubsets(string str , string subset){
    if(str.size() == 0){
        cout << subset << endl ;
        return;
    }
    char ch = str[0];
    printSubsets(str.substr(1 , str.size()-1) , subset + ch); // for yes
    printSubsets(str.substr(1 , str.size()-1) , subset); // for no
}





void permutations(string str , string ans){
    int n = str.size();
    if(n==0){
        cout << ans << endl;
    }

    for(int i = 0 ; i<str.size(); i++){
        char ch = str[i];
        string nextStr = str.substr(0,i)+str.substr(i+1,n-i-1);
        permutations(nextStr , ans+ch);
    }

}






void printBoard(vector <vector<char>> board){
    int n = board.size();
    for(int i = 0 ; i<n ; i++){
        vector <char> newRow;
        for(int j = 0 ; j<n ;j++){
            cout << board[i][j] << " ";
        }
        cout << endl;
        board.push_back(newRow);
    }
    cout << "____________________________" << endl;
}

bool isSafe(vector<vector<char>> board , int row , int col){
    int n = board.size();
    for(int j = 0 ; j<n ; j++){
        if(board[row][j] == 'Q'){
            return false;
        }
    }
    for(int i=0 ; i<row ; i++ ){
        if(board[i][col] == 'Q'){
            return false;
        }
    }
    for(int i=row , j = col ; i>=0 && j>=0 ; i-- ,j--){
         if(board[i][j] == 'Q'){
            return false;
        }
    }
    for(int i=row , j = col ; i>=0 && j<n ; i-- ,j++){
         if(board[i][j] == 'Q'){
            return false;
        }
    }
    return true;
}

void nQueens(vector<vector<char>> board , int row){
    int n = board.size();
    if(row == n){
        printBoard(board);
        return;
    }
    for(int j = 0 ; j<n ; j++){
        if(isSafe(board ,row ,j)){
            board[row][j] = 'Q' ;
            nQueens(board , row+1);
            board[row][j] = '.';
        }      
    }
}






int gridWays(int r , int c , int n , int m ,string ans){
    if( r==n-1 && c==m-1){
        cout << ans << endl;
        return 1;
    }
    if(r>=n || c>=m){
        return 0;
    }
    int val1 = gridWays(r , c+1 ,n , m ,ans+"R");
    int val2 = gridWays(r+1 , c , n ,m ,ans+"D");
    return val1 + val2;
}
// optimized gridWays formula = ((n-1)+(m-1))! / n! * m!






void printSodoku(int sodoku[][9]){
    for(int i = 0 ; i<9 ; i++){
        for(int j=0 ; j<9 ;j++){
            cout << sodoku[i][j] << " " ;
        }
        cout << endl;
    }
}

bool isSafe(int sodoku[9][9] ,int row , int col , int digit){

    for(int i = 0 ; i <= 8 ; i++){
        if(sodoku[i][col] == digit){
            return false;
        }
    }

    for(int j = 0 ; j<=8 ;j++){
        if(sodoku[row][j] == digit){
            return false;
        }
    }

    int startRow = (row/3) * 3;       // 0/3 * 3 = 0 , 4/3 *3 = 3
    int startCol = (col/3) * 3;

    for(int i = startRow ; i <= startRow + 2 ; i++){
        for(int j = startCol ; j<= startCol + 2 ; j++){
            if(sodoku[i][j] == digit){
                return false;
            }
        }
    }

    return true ;
}

bool sodokuSolver(int sodoku[9][9] , int row , int col){
    if(row == 9){
        printSodoku(sodoku);
        return true ;
    }
    int nextRow = row;
    int nextCol = col+1;
    if(col + 1 == 9){
            nextRow = row+1;
            nextCol = 0;
    }

    if(sodoku[row][col] != 0){
        return sodokuSolver(sodoku , nextRow , nextCol);
    }

    for(int digit = 1 ; digit<= 9 ; digit++){
        if(isSafe(sodoku , row , col , digit)){
            sodoku[row][col] = digit;
            if(sodokuSolver(sodoku , nextRow , nextCol)){
                return true;
            };
            sodoku[row][col] = 0;
        }
    }
    return false;
}

int main(){

    // int arr[5] = {0,1,2,3,4};
    // int n = 5;
    // changeArr(arr , n, 0);
    // printArr(arr , n);

    // string str = "abc";
    // string subset ="";
    // printSubsets(str ,subset);

    // string str = "abc" ;
    // string ans ="";
    // permutations(str ,ans);

    // vector < vector<char> > board ; 
    // int n = 2 ;
    // for(int i = 0 ; i<n ; i++){
    //     vector <char> newRow;
    //     for(int j = 0 ; j<n ;j++){
    //         newRow.push_back('.');
    //     }
    //     board.push_back(newRow);
    // }
    // printBoard(board);
    // nQueens(board , 0);


    // int n = 3;
    // int m = 3;
    // string ans;
    // cout << gridWays(0,0,n,m,ans);


    int sodoku[9][9] = {{0,0,8,0,0,0,0,0,0},
                        {4,9,0,1,5,7,0,0,2},
                        {0,0,3,0,0,4,1,9,0},
                        {1,8,5,0,6,0,0,2,0},
                        {0,0,0,0,2,0,0,6,0},
                        {9,6,0,4,0,5,3,0,0},
                        {0,3,0,0,7,2,0,0,4},
                        {0,4,9,0,3,0,0,5,7},
                        {8,2,7,0,0,9,0,1,3}};
    sodokuSolver(sodoku,0,0);
    return 0;
}