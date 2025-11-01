/**
 * PathFinder.cpp
 * - A* pathfinding algorithm implementation
 */

#include "PathFinder.h"
#include <algorithm>
#include <iostream>
#include <map>
#include <vector>

using namespace std;
vector<Point> PathFinder::findPath(const BattlefieldMap& mapBF, 
                                         const Point& start, 
                                         const Point& target){
    nodesExplored = 0;
    
    //validate start and target positions
    if(!mapBF.isTraversable(start)){
        cerr << "Error: Start position (" << start.x << "," << start.y 
                  << ") is not traversable" << endl;
        return {};
    }
    
    if(!mapBF.isTraversable(target)){
        cerr << "Error: Target position (" << target.x << "," << target.y 
                  << ") is not traversable" << endl;
        return {};
    }
    
    //if start equals target, return single-point path
    if(start == target){
        return {start};
    }
    
    //priority queue for open set (nodes to explore)
    //using min-heap based on fCost
    priority_queue<Node, vector<Node>, greater<Node>> openSet;
    
    //closed set (already explored positions)
    set<Point> closedSet;
    
    //map to track best path: position -> parent position
    map<Point, Point> cameFrom;
    
    //cost maps
    map<Point, double> gScore;//actual cost from start
    
    //initialize start node
    double hStart = start.manhattanDistance(target);
    openSet.push(Node(start, 0, hStart));
    gScore[start] = 0;

    //main A* loop
    while(!openSet.empty()){
        //get node with lowest fCost
        Node current = openSet.top();
        openSet.pop();
        
        nodesExplored++;
        
        //skip if already explored
        if(closedSet.count(current.position)){
            continue;
        }
        
        //mark as explored
        closedSet.insert(current.position);
        
        //check if we reached the target
        if(current.position == target){
            cout << "Path found! Nodes explored: " << nodesExplored << endl;
            return reconstructPath(cameFrom, target);
        }
        
        //explore neighbors
        vector<Point> neighbors = getNeighbors(mapBF, current.position);
        
        for(const Point& neighbor : neighbors){
            //skip if already explored
            if(closedSet.count(neighbor)){
                continue;
            }
            
            //calculate temporary gScore
            //movement cost is 1 for each step (uniform cost)
            double tempG = gScore[current.position] + 1.0;
            
            //check if this path to neighbor is better
            if(gScore.find(neighbor) == gScore.end() || tempG < gScore[neighbor]){
                //update best path to neighbor
                cameFrom[neighbor] = current.position;
                gScore[neighbor] = tempG;
                
                double hScore = neighbor.manhattanDistance(target);
                openSet.push(Node(neighbor, tempG, hScore));
            }
        }
    }
    
    //no path found
    cerr << "No path found from (" << start.x << "," << start.y 
              << ") to (" << target.x << "," << target.y << ")" << endl;
    cerr << "Nodes explored: " << nodesExplored << endl;
    return {};
}

vector<Point> PathFinder::getNeighbors(const BattlefieldMap& map, 
                                             const Point& current) const{ 
                                            
    vector<Point> neighbors;
    
    //4-directional movement: up, right, down, left
    const int dx[] = {0, 1, 0, -1};
    const int dy[] = {-1, 0, 1, 0};
    
    for(int i = 0; i < 4; ++i){
        Point neighbor(current.x + dx[i], current.y + dy[i]);
        
        //check if neighbor is traversable
        if(map.isTraversable(neighbor)){
            neighbors.push_back(neighbor);
        }
    }
    
    return neighbors;
}

vector<Point> PathFinder::reconstructPath(const map<Point, Point>& cameFrom,
                                                Point current) const{
    vector<Point> path;
    path.push_back(current);
    
    //trace back from target to start
    while(cameFrom.find(current) != cameFrom.end()){
        current = cameFrom.at(current);
        path.push_back(current);
    }
    
    //reverse to get start-to-target order
    reverse(path.begin(), path.end());
    
    return path;
}