#include <iostream>
#include <Windows.h>
#include <conio.h>    
#include <chrono>
#include <thread>

enum class Inputs
{
    SpaceBar = 32,
    LBracket = 219,
    RBracket = 221
};

struct Input
{
    bool SpaceBar = false;
    bool LBracket = false;
    bool RBracket = false;

    void Clear()
    {
        SpaceBar = false;
        LBracket = false;
        RBracket = false;
    }
};

void OnInput(Input input, Input prevInput);

POINT g_PausePos;
bool g_Status = true;

int main()
{
    Input input;
    Input prevInput;

    
    while (true)
    {
        // for (int i = 0; i < 255; i++)
        // {
        //     if (GetAsyncKeyState(i) & 0x8000)
        //     {
        //         printf("Key: %d", i);
        //     }
        // }
        if (GetAsyncKeyState(static_cast<int>(Inputs::SpaceBar)) & 0x8000)
        {
            input.SpaceBar = true;  
        };

        if (GetAsyncKeyState(static_cast<int>(Inputs::LBracket)) & 0x8000)
        {
            input.LBracket = true;
        };

        if (GetAsyncKeyState(static_cast<int>(Inputs::RBracket)) & 0x8000)
        {
            input.RBracket = true;
        };


        OnInput(input, prevInput);

        prevInput = input;
        input.Clear();
    }

    return 0;
}

void OnInput(Input input, Input prevInput)
{
    if (input.SpaceBar && !prevInput.SpaceBar && g_Status)
    {
        POINT prevMousePos;

        if (GetCursorPos(&prevMousePos))
        {
            SetCursorPos(g_PausePos.x, g_PausePos.y);

            std::this_thread::sleep_for(std::chrono::milliseconds(30));

            mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
            mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);

            SetCursorPos(prevMousePos.x, prevMousePos.y);
        }
    }

    if (input.RBracket && !prevInput.RBracket)
    {
        g_Status = !g_Status;
        if (g_Status)
            printf("Programm is on\n");
        else printf("Programm is off\n");
    }

    if (input.LBracket && !prevInput.LBracket && g_Status)
    {
        POINT mousePos;

        if (GetCursorPos(&mousePos))
        {
            g_PausePos = mousePos;

            printf("Pause pos set to: %d %d \n", mousePos.x, mousePos.y);
        }
    }
}
