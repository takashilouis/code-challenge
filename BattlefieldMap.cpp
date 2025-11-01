/**
 * BattlefieldMap.cpp
 * - Implementation of battlefield map loading and manipulation
 */

#include "BattlefieldMap.h"
#include <fstream>
#include <iostream>
#include <cmath>

using namespace std;
bool BattlefieldMap::loadFromFile(const string& filename){
    try{
        //read JSON file
        ifstream file(filename);
        if(!file.is_open()){
            cerr << "Error: Cannot open file " << filename << endl;
            return false;
        }
        
        json mapData;
        file >> mapData;
        file.close();
        
        //parse canvas dimensions
        int canvasWidth = mapData["canvas"]["width"];
        int canvasHeight = mapData["canvas"]["height"];
        
        //parse tileset info
        tileWidth = mapData["tilesets"][0]["tilewidth"];
        tileHeight = mapData["tilesets"][0]["tileheight"];
        
        //calculate grid dimensions
        width = canvasWidth / tileWidth;
        height = canvasHeight / tileHeight;
        
        //parse layer data
        vector<double> flatData = mapData["layers"][0]["data"].get<vector<double>>();
        
        //validate data size
        if(flatData.size() != static_cast<size_t>(width * height)){
            cerr << "Error: Data size mismatch. Expected " 
                      << (width * height) << " tiles, got " 
                      << flatData.size() << endl;
            return false;
        }
        
        //convert flat array to 2D grid
        grid.resize(height);
        for(int y=0;y<height;++y){
            grid[y].resize(width);
            for(int x=0;x<width;++x){
                grid[y][x] = flatData[y * width + x];
            }
        }
        
        cout << "Map loaded successfully: " << width << "x" << height 
                  << " (" << flatData.size() << " tiles)" << endl;
        
        return true;
        
    }catch(const exception& e){
        cerr << "Error loading map: " << e.what() << endl;
        return false;
    }
}

bool BattlefieldMap::isInBounds(const Point& p) const{
    return p.x >= 0 && p.x < width && p.y >= 0 && p.y < height;
}

bool BattlefieldMap::isTraversable(const Point& p) const{
    if(!isInBounds(p)){
        return false;
    }
    
    double tile = grid[p.y][p.x];
    
    //obstacles (elevated terrain) are value 3
    //all other values are traversable
    return tile != 3.0;
}

double BattlefieldMap::getTile(const Point& p) const{
    if(!isInBounds(p)){
        return 3.0;//return obstacle value for out-of-bounds
    }
    return grid[p.y][p.x];
}

void BattlefieldMap::setTile(const Point& p, double value){
    if(isInBounds(p)){
        grid[p.y][p.x] = value;
    }
}

vector<Point> BattlefieldMap::findTilesByValue(double value) const{
    vector<Point> results;
    
    for(int y=0;y < height;++y){
        for(int x=0;x < width;++x){
            //use epsilon comparison for floating point values
            if(abs(grid[y][x] - value) < 0.001){
                results.push_back(Point(x, y));
            }
        }
    }
    
    return results;
}

Point BattlefieldMap::findFirstTileExceeding(double threshold) const{
    for(int y=0;y < height;++y){
        for(int x=0;x < width;++x){
            if(grid[y][x] > threshold){
                return Point(x, y);
            }
        }
    }
    
    //return invalid point if not found
    return Point(-1, -1);
}