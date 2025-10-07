#pragma once
#include <vector>
#include <map>
#include "position.h"
#include "colors.h"

class Block
{
public:
    Block();
    
    void Draw(int BalancerX, int BalancerY);
    void Move(int rows, int columns);

    std::vector<Position> GetCellPositions();
    
    void Rotate();
    void UndoRotation();
    
    int rowBalancer;
    int columnBalancer;
    int id;
    
    std::map<int, std::vector<Position>> cells;

private:
    int cellSize;
    int rotationState;
    
    std::vector<Color> colors;
    

};