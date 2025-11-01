//Point.h
//simple 2D point structure for pathfinding

#ifndef POINT_H
#define POINT_H

#include <cmath>

//represents a 2D coordinate on the battlefield grid
struct Point {
    int x;//X coordinate (column)
    int y;//Y coordinate (row)
    
    Point(): x(0), y(0) {}
    Point(int x_coord, int y_coord): x(x_coord), y(y_coord) {}

    //equality operator for point comparison
    bool operator==(const Point& other) const{
        return x == other.x && y == other.y;
    }

    //inequality operator
    bool operator!=(const Point& other) const{
        return !(*this == other);
    }
    
    //less-than operator for use in map & set
    bool operator<(const Point& other) const{
        if (y != other.y) return y < other.y;
        return x < other.x;
    }
    
    //calculate Manhattan distance to target point
    //return MANHATTAN distance (|x1-x2| + |y1-y2|)
    //Manhattan distance is used as the heuristic for A* instead of Euclidean distance
    //because battle unit can only move horizontally or vertically.
    int manhattanDistance(const Point& targetPoint) const{
        return abs(x - targetPoint.x) + abs(y - targetPoint.y);
    }
};

#endif