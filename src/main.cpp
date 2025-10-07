#include <raylib.h>
#include "game.h"
#include "colors.h"
#include <iostream>

double LUpdateTime = 0;
int difficulty = 1; 


bool EventTriggered(double interval)
{
    double currentTime = GetTime();
    
    if (currentTime - LUpdateTime >= interval / difficulty)
    {
        LUpdateTime = currentTime;
        return true;
    }
    return false;
}

Font font;
int ShowMenu()
{
    ClearBackground(slate);

    DrawRectangleRounded({200, 85, 200, 60}, 0.3, 6, darkGrey);
    DrawRectangleRounded({200, 155, 200, 60}, 0.3, 6, darkGrey);

    DrawTextEx(font, "Tetris Menu", {205, 10}, 40, 2, RED);
    DrawTextEx(font, "Start Game", {225, 85}, 30, 2, WHITE);
    DrawTextEx(font, "Exit", {270, 155}, 30, 2, WHITE);

    DrawTextEx(font, "Difficulty", {260, 255}, 20, 2, WHITE);
    DrawRectangleRounded({250, 290, 100, 30}, 0.3, 6, darkGrey);

    if (difficulty == 1)
    {
        DrawTextEx(font, TextFormat("Easy"), {260, 295}, 20, 2, WHITE);
    }
    
    else if (difficulty == 2)
    {
        DrawTextEx(font, TextFormat("Medium"), {260, 295}, 20, 2, WHITE);
    }

    else
        DrawTextEx(font, TextFormat("Hard"), {260, 295}, 20, 2, WHITE);

    int result = 0;

    Vector2 mousePoint = GetMousePosition();

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        if (CheckCollisionPointRec(mousePoint, {200, 85, 200, 60}))
        {
            return 1; 
        }

        if (CheckCollisionPointRec(mousePoint, {200, 155, 200, 60}))
        {
            return 2; 
        }

        if (CheckCollisionPointRec(mousePoint, {250, 290, 100, 30}))
        {
            difficulty = (difficulty % 3) + 1;
        }
    }

    return result; 
}

int main()
{
    InitWindow(600, 640, "Tetris");
    SetTargetFPS(60);

    font = LoadFontEx("Font/bahnschrift.ttf", 64, 0, 0);

    bool inMenu = true;
    bool inGame = false;

    Game game;

    while (!WindowShouldClose())
    {
        if (inMenu)
        {
            BeginDrawing();

            int menuResult = ShowMenu();

            if (menuResult == 1) 
            { 
                inMenu = false;
                inGame = true;
            }
            else if (menuResult == 2) 
            {

                break;
            }

            EndDrawing();
        }
        else if (inGame)
        {   
            switch (difficulty)
            {
                case 1:
                    UpdateMusicStream(game.easyMusic);
                    break;
                case 2:
                    UpdateMusicStream(game.mediumMusic);
                    break;
                case 3:
                    UpdateMusicStream(game.hardMusic);
                    break;
                default:
                    break;
            }
            game.InputHandler();

            if (EventTriggered(0.6 / difficulty))
            {
                game.MoveDown();
            }

            BeginDrawing();
            ClearBackground(slate);

            DrawTextEx(font, "En buyuk Trabzonspor", {320, 120}, 20, 2, RED);
            DrawTextEx(font, "Score:", {360, 15}, 38, 2, WHITE);
            DrawTextEx(font, "Next Block:", {335, 175}, 38, 2, WHITE);

            if(game.gameOver)
            {
                DrawTextEx(font, "GAME OVER", {320, 450}, 38, 2, RED);
            }

            DrawRectangleRounded({320, 55, 170, 60}, 0.3, 6, darkGrey);

            char scoreText[10];
            sprintf(scoreText, "%d", game.score);

            Vector2 textSize = MeasureTextEx(font, scoreText, 38, 2);

            DrawTextEx(font, scoreText, {320 + (170 - textSize.x) / 2, 65}, 38, 2, WHITE);
            DrawRectangleRounded({320, 215, 170, 180}, 0.3, 6, darkGrey);

            DrawTextEx(font, "Held Block:", {335, 395}, 38, 2, WHITE);
            DrawRectangleRounded({320, 435, 170, 180}, 0.3, 6, darkGrey);

            game.Draw();

            EndDrawing();
        }
    }

    CloseWindow();

    return 0;
}



////////////////



// CODE FOR THE NORMAL TETRIS GAME BELOW
// int main()
// {
//     InitWindow(600, 620, "Tetris");
//     SetTargetFPS(60);

//     Font font = LoadFontEx("Font/bahnschrift.ttf", 64, 0, 0);

//     Game game = Game();



//     while (WindowShouldClose() == false)
//     {
//         UpdateMusicStream(game.music);
        
//         game.InputHandler();
        
//         if (EventTriggered(0.4))
//         {
//             game.MoveDown();
//         }

//         BeginDrawing();

//         ClearBackground(slate);

//         DrawTextEx(font, "En buyuk Trabzonspor.", {320, 120}, 20, 2, RED);
//         DrawTextEx(font, "Score:", {360, 15}, 38, 2, WHITE);
//         DrawTextEx(font, "Next Block:", {335, 175}, 38, 2, WHITE);
        
//         if (game.gameOver)
//         {
//             DrawTextEx(font, "GAME OVER", {320, 450}, 38, 2, RED);
//         }
//         DrawRectangleRounded({320, 55, 170, 60}, 0.3, 6, darkGrey);

//         char scoreText[10];
//         sprintf(scoreText, "%d", game.score);
//         Vector2 textSize = MeasureTextEx(font, scoreText, 38, 2);

//         DrawTextEx(font, scoreText, {320 + (170 - textSize.x) / 2, 65}, 38, 2, WHITE);
//         DrawRectangleRounded({320, 215, 170, 180}, 0.3, 6, darkGrey);
        
//         game.Draw();
        
//         EndDrawing();
//     }

//     CloseWindow();
// }