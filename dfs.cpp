#include <iostream>
#include <vector>
#include <climits>
using namespace std;

bool isSafe(vector<vector<int>>& maze, vector<vector<bool>>& visited, int r, int c) {
    return r >= 0 && r < maze.size() &&
           c >= 0 && c < maze[0].size() &&
           maze[r][c] == 1 &&
           !visited[r][c];
}

void shortpath(vector<vector<int>> &maze, vector<vector<bool>> &visited,
               int i, int j, int x, int y, int &min_distance, int distance,
               vector<pair<int,int>> &currentPath,
               vector<pair<int,int>> &shortestPath) {

    if (i == x && j == y) {
        if (distance < min_distance) {
            min_distance = distance;
            shortestPath = currentPath; 
        }
        return;
    }

    visited[i][j] = true;
    currentPath.push_back({i,j});

    if(isSafe(maze, visited, i+1, j))
        shortpath(maze, visited, i+1, j, x, y, min_distance, distance+1, currentPath, shortestPath);
    if(isSafe(maze, visited, i-1, j))
        shortpath(maze, visited, i-1, j, x, y, min_distance, distance+1, currentPath, shortestPath);
    if(isSafe(maze, visited, i, j-1))
        shortpath(maze, visited, i, j-1, x, y, min_distance, distance+1, currentPath, shortestPath);
    if(isSafe(maze, visited, i, j+1))
        shortpath(maze, visited, i, j+1, x, y, min_distance, distance+1, currentPath, shortestPath);

    visited[i][j] = false;
    currentPath.pop_back();
}
vector<pair<int,int>> shortPath(vector<vector<int>> &maze, pair<int,int> &src, pair<int,int> &dest) {
    if(maze.size()==0 || maze[src.first][src.second]==0 || maze[dest.first][dest.second]==0)
        return {};

    int row = maze.size(), col = maze[0].size();
    vector<vector<bool>> visited(row, vector<bool>(col,false));

    int min_distance = INT_MAX;
    vector<pair<int,int>> currentPath, shortestPath;

    shortpath(maze, visited, src.first, src.second, dest.first, dest.second, min_distance, 0, currentPath, shortestPath);
    return shortestPath;
}
void printMazeWithPath(vector<vector<int>> &maze, vector<pair<int,int>> &path, pair<int,int> src, pair<int,int> dest) {
    vector<vector<char>> display(maze.size(), vector<char>(maze[0].size()));
    for(int i=0;i<maze.size();i++){
        for(int j=0;j<maze[0].size();j++){
            display[i][j] = (maze[i][j]==1)? '.' : '#';
        }
    }

    for(auto &cell : path){
        display[cell.first][cell.second] = '*';
    }
    display[src.first][src.second] = 'S';
    display[dest.first][dest.second] = 'E';

    for(int i=0;i<display.size();i++){
        for(int j=0;j<display[0].size();j++){
            cout << display[i][j] << " ";
        }
        cout << endl;
    }
}

int main(){
    vector<vector<int>> maze = {
    {1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,0,1},
    {0,0,0,0,0,0,0,1,0,1},
    {1,1,1,1,1,1,0,1,0,1},
    {1,0,0,0,0,1,0,1,0,1},
    {1,0,1,1,0,1,0,1,0,1},
    {1,0,1,0,0,1,0,1,0,1},
    {1,1,1,1,1,1,1,1,1,1}

    };

    pair<int,int> src = {0,0};
    pair<int,int> dest = {8,9}; 

    vector<pair<int,int>> path = shortPath(maze, src, dest);

    if(path.empty()){
        cout << "No path found!" << endl;
    } else {
        cout << "Shortest path length: " << path.size() << endl;
        printMazeWithPath(maze, path, src, dest);
    }

    return 0;
}

