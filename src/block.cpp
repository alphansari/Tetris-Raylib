#include "block.h"

Block::Block()
{
    cellSize = 30;
    rotationState = 0;
    colors = GetCellColors();
    rowBalancer = 0;
    columnBalancer = 0;
}

void Block::Draw(int BalancerX, int BalancerY)
{
    std::vector<Position> tiles = GetCellPositions();

    for (Position item : tiles)
    {
        DrawRectangle(item.column * cellSize + BalancerX, item.row * cellSize + BalancerY, cellSize - 1, cellSize - 1, colors[id]);
    }
}

void Block::Move(int rows, int columns){ 
    rowBalancer += rows;
    columnBalancer += columns;
}

std::vector<Position> Block::GetCellPositions()
{
    std::vector<Position> tiles = cells[rotationState];
    std::vector<Position> movedTiles;
    
    for (Position item : tiles)
    {
        Position newPos = Position(item.row + rowBalancer, item.column + columnBalancer);
        movedTiles.push_back(newPos);
    }
    return movedTiles;
}

void Block::Rotate()
{
    rotationState++;
    
    if (rotationState == (int)cells.size())
    {
        rotationState = 0;
    }
}

void Block::UndoRotation()
{
    rotationState--;
    
    if (rotationState == -1)
    {
        rotationState = cells.size() - 1;
    }
}