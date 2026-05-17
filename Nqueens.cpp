#include<iostream>
using namespace std;

int n;
int board[10][10];

bool is_safe(int row,int col){
    // Check column
    for (int i=0;i<row;i++){
        if(board[i][col]==1){
            return false;
        }
    }

    // Check left diagonal
    for (int i=row, j=col; i>=0 && j>=0; i--, j--){
        if(board[i][j]==1){
            return false;
        }
    }

    // Check right diagonal
    for (int i=row, j=col; i>=0 && j<n; i--, j++){
        if(board[i][j]==1){
            return false;
        }
    }

    return true;
}

bool placequeen(int row){
    if (row==n){
        return true;
    }

    for (int col=0;col<n;col++){
        if (is_safe(row,col)){
            board[row][col]=1;

            if(placequeen(row+1)){
                return true;
            }

            board[row][col]=0;   // backtrack
        }
    }

    return false;
}

int main()
{
    cout<<"Enter the size of board: ";
    cin>>n;

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            board[i][j]=0;
        }
    }

    if (placequeen(0)){
        for (int i=0;i<n;i++){
            for (int j=0;j<n;j++){
                cout<<board[i][j]<<" ";
            }
            cout<<endl;
        }
    }
    else{
        cout<<"Solution not exist.";
    }
}
