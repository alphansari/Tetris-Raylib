#pragma once
#include "grid.h"
#include "blocks.cpp"

class Game
{
public:
    Game();
    ~Game();

    void Draw();
    void InputHandler();
    void MoveDown();


    bool gameOver;

    int score;

    Music easyMusic;
    Music mediumMusic;
    Music hardMusic;

private:
    void MoveLeft();
    void MoveRight();
    
    Block GetRandomBlock();
    
    std::vector<Block> GetAllBlocks();
    
    bool BlockOffLimits();
    bool BlockFits();
    bool IsBlockHeld = false; 

    void BlockHolder();
    void RotateBlock();
    void LockBlock();
    void Reset();
    void UpdateScore(int linesCleared, int moveDownPoints);
    void UseHeldBlock();

    
    Grid grid;
    
    std::vector<Block> blocks;
    
    Block currentBlock;
    Block nextBlock;
    Block heldBlock;
    Block tempBlock;
    Block emptyBlock;

    
};