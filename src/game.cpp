#include "game.h"
#include <random>
#include <raylib.h>

Game::Game()
{
    grid = Grid();
    blocks = GetAllBlocks();

    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
    heldBlock;
    emptyBlock;
    //IsBlockHeld = false;



    gameOver = false;
    
    score = 0;
    
    InitAudioDevice();
    easyMusic = LoadMusicStream("Sounds/Easy.mp3");
    mediumMusic = LoadMusicStream("Sounds/Medium.mp3");
    hardMusic = LoadMusicStream("Sounds/Hard.mp3");

    PlayMusicStream(easyMusic);
    PlayMusicStream(mediumMusic);
    PlayMusicStream(hardMusic);
}

Game::~Game()
{
    UnloadMusicStream(easyMusic);
    UnloadMusicStream(mediumMusic);
    UnloadMusicStream(hardMusic);

    CloseAudioDevice();
}

Block Game::GetRandomBlock()
{
    if (blocks.empty())
    {
        blocks = GetAllBlocks();
    }
    
    int randomIndex = rand() % blocks.size();
    Block block = blocks[randomIndex];
    blocks.erase(blocks.begin() + randomIndex);
    
    return block;
}

std::vector<Block> Game::GetAllBlocks()
{
    return {TypeI(), TypeJ(), TypeL(), TypeSquare(), TypeS(), TypeT(), TypeZ()};
}

void Game::Draw()
{
    grid.Draw();
    currentBlock.Draw(11, 11);
    
    switch (nextBlock.id)
    {
    case 3:
        nextBlock.Draw(255, 290);
        break;
    case 4:
        nextBlock.Draw(255, 280);
        break;
    default:
        nextBlock.Draw(270, 270);
        break;
    }

    switch (heldBlock.id)
    {
    case 3:
        heldBlock.Draw(305, 490);
        break;
    case 4:
        heldBlock.Draw(305, 480);
        break;
    default:
        heldBlock.Draw(320, 470);
        break;
    }
}

void Game::InputHandler()
{
    int keyPressed = GetKeyPressed();
    
    if (gameOver && keyPressed != 0)
    {
        gameOver = false;
        Reset();
    }
    switch (keyPressed)
    {
    case KEY_LEFT:
        MoveLeft();
        break;
    case KEY_RIGHT:
        MoveRight();
        break;
    case KEY_DOWN:
        MoveDown();
        UpdateScore(0, 1);
        break;
    case KEY_UP:
        RotateBlock();
        break;
    case KEY_LEFT_SHIFT:
        BlockHolder();
        break;
    case KEY_U:
        UseHeldBlock();
        break;
    }
}

void Game::MoveLeft()
{
    if (!gameOver)
    {
        currentBlock.Move(0, -1);
        if (BlockOffLimits() || BlockFits() == false)
        {
            currentBlock.Move(0, 1);
        }
    }
}

void Game::MoveRight()
{
    if (!gameOver)
    {
        currentBlock.Move(0, 1);
        if (BlockOffLimits() || BlockFits() == false)
        {
            currentBlock.Move(0, -1);
        }
    }
}

void Game::MoveDown()
{
    if (!gameOver)
    {
        currentBlock.Move(1, 0);
        if (BlockOffLimits() || BlockFits() == false)
        {
            currentBlock.Move(-1, 0);
            LockBlock();
        }
    }
}

bool Game::BlockOffLimits()
{
    std::vector<Position> tiles = currentBlock.GetCellPositions();
    
    for (Position item : tiles)
    {
        if (grid.IsCellOutside(item.row, item.column))
        {
            return true;
        }
    }

    return false;
}


void Game::BlockHolder()
{
    if (!IsBlockHeld)
    {   
        currentBlock.rowBalancer = 0;
        currentBlock.columnBalancer = 0;
        heldBlock = currentBlock;
        currentBlock = nextBlock;
        nextBlock = GetRandomBlock();
        IsBlockHeld = true;
    }
}

void Game::UseHeldBlock()
{
    if(IsBlockHeld)
    {   
        heldBlock.rowBalancer = currentBlock.rowBalancer;
        heldBlock.columnBalancer = currentBlock.columnBalancer;
        currentBlock.rowBalancer = 0;
        currentBlock.columnBalancer = 0;
        tempBlock = currentBlock;
        currentBlock = heldBlock;
        heldBlock = tempBlock;
        //heldBlock = emptyBlock;
        //IsBlockHeld = false;
    }

}

void Game::RotateBlock()
{
    if (!gameOver)
    {
        currentBlock.Rotate();
    
        if (BlockOffLimits() || BlockFits() == false)
        {
            currentBlock.UndoRotation();
        }
    }
}

void Game::LockBlock()
{
    std::vector<Position> tiles = currentBlock.GetCellPositions();
    
    for (Position item : tiles)
    {
        grid.grid[item.row][item.column] = currentBlock.id;
    }
    
    currentBlock = nextBlock;
    
    if (BlockFits() == false)
    {
        gameOver = true;
    }
    
    nextBlock = GetRandomBlock();
    int rowsCleared = grid.EraseFullRows();
    
    if (rowsCleared > 0)
    {
        UpdateScore(rowsCleared, 0);
    }
}

bool Game::BlockFits()
{
    std::vector<Position> tiles = currentBlock.GetCellPositions();
    
    for (Position item : tiles)
    {
        if (grid.IsCellEmpty(item.row, item.column) == false)
        {
            return false;
        }
    }
    return true;
}

void Game::Reset()
{
    grid.Initialize();
    blocks = GetAllBlocks();
    
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
    score = 0;
}

void Game::UpdateScore(int linesCleared, int moveDownPoints)
{
    switch (linesCleared)
    {
    case 1:
        score += 100;
        break;
    case 2:
        score += 300;
        break;
    case 3:
        score += 500;
        break;
    default:
        break;
    }

    score += moveDownPoints;
}
