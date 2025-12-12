#include<iostream>
#include<vector>
using namespace std;

bool isSafe(vector<vector<int>>& maze, vector<vector<bool>>& visited , int r,int c){
    return ( r>=0 && r<maze.size()&& c>=0 && c<maze[0].size()&& maze[r][c]==1 &&
             !visited[r][c]);
}
// for vector<vector<int>> &maze to let the code use the same maze over and over again not a copy
// for vector<vector<bool>> & visited to show the path that have already been visited to prevent visit __throw_exception_again
// int r and c are the current row and column
// for  r>=0 && r<maze.size() to prevent going to the top or below the maze
// for c>=0 && c<maze[0].size() to prevent going to the left or right of the maze
// for maze[r][c]==1 to check if there is a path
// for !visited[r][c] not yet visited

void shortpath(vector<vector<int>> &maze, vector<vector<bool>> &visited,int i, int j, int x, int y,int &min_distance, int distance){
    //  int i and j current position (row and column)
    //  int x and y destination position ( start and end)
    //  min_distance minimum distance (shortest path)
    //  distance how long the current path is

    if (i==x && j==y){    
        min_distance = min(distance, min_distance);
        return;
    }
    // check if you current position is the target
    // update the shorter path
    // Then stop exploring
    
    visited[i][j]=true; 
    
    // Prevent dfs explore again since it is already explore all of the path

    // move down
    if(isSafe(maze, visited, i+1, j)){
        shortpath(maze, visited, i+1, j, x, y, min_distance, distance+1);
    }

    // move up
    if(isSafe(maze, visited, i-1, j)){
        shortpath(maze, visited, i-1, j, x, y,min_distance,distance+1);
    }

    // move left
    if(isSafe(maze, visited,i,j-1)){
        shortpath(maze, visited,i ,j-1,x ,y,min_distance,distance+1);
    }

    // move right
     if(isSafe(maze, visited,i,j+1)){
        shortpath(maze, visited,i ,j+1,x ,y,min_distance,distance+1);
    }
    visited[i][j]=false;
    // after finishing explore it unmarks all the path otherwise it will think the path is visited permanantly
    // backtracking so we can reuse the path again in order to find another ones
}
int shortPathLength(vector<vector<int>> &maze, pair<int,int> &src, pair<int,int> &dest) {
    
    // if the maze is empty, the start or destination is a wall or block return -1
    if(maze.size()==0 || maze[src.first][src.second]==0 || maze[dest.first][dest.second]==0){
        return -1;
    }
    
    // number of rows and columns
    int row = maze.size(); 
    int col = maze[0].size();
    vector<vector<bool>> visited;
    visited.resize(row, vector<bool>(col));

    // DFS will try all paths and update this with the shortest distance found
    int distance = INT_MAX;

    // src.first, src.second are the starting point
    // dest.first, dest.second are the ending point
    // dist minimum distance found so far
    // 0 current path length (start with 0)

    shortpath(maze, visited, src.first, src.second, dest.first, dest.second, distance, 0);
    if (distance != INT_MAX){
        return distance;
    }
    return -1;
}
int main(){
       vector<vector<int>> maze =
    {{1, 0, 1, 1, 1, 1, 0, 1, 1, 1 },
                  {1, 0, 1, 0, 1, 1, 1, 0, 1, 1 },
                  {1, 1, 1, 0, 1, 1, 0, 1, 0, 1 },
                  {0, 0, 0, 0, 1, 0, 0, 0, 0, 1 },
                  {1, 1, 1, 0, 1, 1, 1, 0, 1, 0 },
                  {1, 0, 1, 1, 1, 1, 0, 1, 0, 0 },
                  {1, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
                  {1, 0, 1, 1, 1, 1, 0, 1, 1, 1 },
                  {1, 1, 0, 0, 0, 0, 1, 0, 0, 1 }};
 
    pair<int, int> src = make_pair(0, 0);
    pair<int, int> dest = make_pair(3, 4);
    int dist = shortPathLength(maze, src, dest);
    cout << dist;

  
    return 0;

}


