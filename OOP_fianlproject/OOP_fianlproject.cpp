
#include <iostream>
#include <Windows.h>
#include <conio.h>
#include <vector>
#include <ctime>
#include <cstdlib>

using namespace std;

int WIDTH = 60;
int HEIGHT = 25;

void SetColor(int color)
{
    SetConsoleTextAttribute(
        GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void gotoxy(int x, int y)
{
    COORD coordinate;
    coordinate.X = x;
    coordinate.Y = y;

    SetConsoleCursorPosition(
        GetStdHandle(STD_OUTPUT_HANDLE), coordinate);
}

void hideCursor()
{
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;

    SetConsoleCursorInfo(consoleHandle, &info);
}

void SetTerminalSize()
{
    CONSOLE_SCREEN_BUFFER_INFO csbi;

    GetConsoleScreenBufferInfo(
        GetStdHandle(STD_OUTPUT_HANDLE), &csbi);

    WIDTH = csbi.srWindow.Right -
        csbi.srWindow.Left + 1;

    HEIGHT = csbi.srWindow.Bottom -
        csbi.srWindow.Top + 1;
}

enum Direction
{
    LEFT,
    RIGHT,
    UP,
    DOWN
};

class Hero
{
    int hp;
    int h, w;
    COORD position;
    char symbol;
    Direction dir;

public:

    Hero() : hp(100), h(1), w(1),
        position{ 30, 12 }, symbol('#'), dir(RIGHT) {
    }

    void Reset(int x, int y)
    {
        position.X = x;
        position.Y = y;
        dir = RIGHT;
    }

    void Print(char fill)
    {
        for (int i = 0; i < h; i++)
        {
            gotoxy(position.X, position.Y + i);

            for (int j = 0; j < w; j++)
                cout << fill;
        }
    }

    void SetDirection(Direction dir)
    {
        if (this->dir == LEFT && dir == RIGHT) return;
        if (this->dir == RIGHT && dir == LEFT) return;
        if (this->dir == UP && dir == DOWN) return;
        if (this->dir == DOWN && dir == UP) return;

        this->dir = dir;
    }

    void PrintHero()
    {
        SetColor(10);
        Print('#');
    }

    void MarkHero()
    {
        SetColor(5);
        Print('#');
    }

    void ClearHero()
    {
        Print(' ');
    }

    bool MoveRight()
    {
        if (IsValidPos(position.X + 1, position.Y))
        {
            ClearHero();
            position.X++;
            return true;
        }

        return false;
    }

    bool MoveLeft()
    {
        if (IsValidPos(position.X - 1, position.Y))
        {
            ClearHero();
            position.X--;
            return true;
        }

        return false;
    }

    bool MoveUp()
    {
        if (IsValidPos(position.X, position.Y - 1))
        {
            ClearHero();
            position.Y--;
            return true;
        }

        return false;
    }

    bool MoveDown()
    {
        if (IsValidPos(position.X, position.Y + 1))
        {
            ClearHero();
            position.Y++;
            return true;
        }

        return false;
    }

    bool Move()
    {
        bool isMoved = false;

        switch (dir)
        {
        case LEFT:
            isMoved = MoveLeft();
            break;

        case RIGHT:
            isMoved = MoveRight();
            break;

        case UP:
            isMoved = MoveUp();
            break;

        case DOWN:
            isMoved = MoveDown();
            break;
        }

        isMoved ? PrintHero() : MarkHero();

        return isMoved;
    }

    bool IsValidPos(int x, int y)
    {
        return x > 0 && x < WIDTH - 1 &&
            y > 1 && y < HEIGHT - 1;
    }

    COORD GetPosition()
    {
        return position;
    }
};


Hero h;

vector<COORD> tail;

COORD food;

int score = 0;

bool gameOver = false;
bool exitGame = false;
bool restartGame = false;


void DrawBorder()
{
    SetColor(11);

    for (int x = 0; x < WIDTH; x++)
    {
        gotoxy(x, 0);
        cout << (char)219;

        gotoxy(x, HEIGHT - 1);
        cout << (char)219;
    }

    for (int y = 0; y < HEIGHT; y++)
    {
        gotoxy(0, y);
        cout << (char)219;

        gotoxy(WIDTH - 1, y);
        cout << (char)219;
    }
}


void DrawScore()
{
    SetColor(14);

    gotoxy(2, 1);
    cout << "SCORE: " << score << "       ";

    gotoxy(WIDTH - 22, 1);
    cout << "ARROWS - MOVE";

    gotoxy(WIDTH - 8, 1);
    cout << "ESC";
}


void DrawFood()
{
    SetColor(12);

    gotoxy(food.X, food.Y);
    cout << '@';
}


void CreateFood()
{
    bool valid = false;

    while (!valid)
    {
        food.X = 1 + rand() % (WIDTH - 2);
        food.Y = 2 + rand() % (HEIGHT - 3);

        valid = true;

        COORD head = h.GetPosition();

        if (food.X == head.X && food.Y == head.Y)
            valid = false;

        for (int i = 0; i < tail.size(); i++)
        {
            if (food.X == tail[i].X &&
                food.Y == tail[i].Y)
            {
                valid = false;
                break;
            }
        }
    }

    DrawFood();
}


void DrawTail()
{
    SetColor(10);

    for (int i = 0; i < tail.size(); i++)
    {
        gotoxy(tail[i].X, tail[i].Y);
        cout << 'o';
    }
}


void ClearLastTail()
{
    if (!tail.empty())
    {
        SetColor(7);

        gotoxy(tail.back().X, tail.back().Y);
        cout << " ";
    }
}


void Input()
{
    if (_kbhit())
    {
        int key = _getch();

        if (key == 27)
        {
            exitGame = true;
            return;
        }

        if (key == 'r' || key == 'R')
        {
            restartGame = true;
            return;
        }

        if (key == 224)
        {
            key = _getch();

            switch (key)
            {
            case 72:
                h.SetDirection(UP);
                break;

            case 80:
                h.SetDirection(DOWN);
                break;

            case 77:
                h.SetDirection(RIGHT);
                break;

            case 75:
                h.SetDirection(LEFT);
                break;
            }
        }
    }
}


void Logic()
{
    if (gameOver)
        return;

    COORD oldPosition = h.GetPosition();

    if (!h.Move())
    {
        gameOver = true;
        return;
    }

    COORD newPosition = h.GetPosition();

    bool eating =
        newPosition.X == food.X &&
        newPosition.Y == food.Y;

    int checkLength = (int)tail.size();

    if (!eating && checkLength > 0)
        checkLength--;

    for (int i = 0; i < checkLength; i++)
    {
        if (newPosition.X == tail[i].X &&
            newPosition.Y == tail[i].Y)
        {
            gameOver = true;
            return;
        }
    }

    if (!eating)
    {
        ClearLastTail();

        if (!tail.empty())
        {
            for (int i = (int)tail.size() - 1; i > 0; i--)
            {
                tail[i] = tail[i - 1];
            }

            tail[0] = oldPosition;
        }
    }
    else
    {
        score += 10;

        tail.insert(tail.begin(), oldPosition);

        CreateFood();
    }

    DrawTail();
    DrawScore();
}


void ResetGame()
{
    score = 0;

    gameOver = false;
    restartGame = false;

    tail.clear();

    h.Reset(WIDTH / 2, HEIGHT / 2);

    system("cls");

    DrawBorder();
    CreateFood();
    h.PrintHero();
    DrawScore();
}


void GameOverScreen()
{
    SetColor(12);

    gotoxy(WIDTH / 2 - 5, HEIGHT / 2);
    cout << "GAME OVER!";

    SetColor(14);

    gotoxy(WIDTH / 2 - 8, HEIGHT / 2 + 2);
    cout << "YOUR SCORE: " << score;

    SetColor(10);

    gotoxy(WIDTH / 2 - 12, HEIGHT / 2 + 4);
    cout << "PRESS R TO RESTART";

    gotoxy(WIDTH / 2 - 12, HEIGHT / 2 + 5);
    cout << "PRESS ESC TO EXIT";
}


// MAIN

int main()
{
    srand((unsigned int)time(0));

    ShowWindow(GetConsoleWindow(), SW_MAXIMIZE);

    Sleep(200);

    system("cls");

    SetTerminalSize();

    hideCursor();

    if (WIDTH < 25 || HEIGHT < 12)
    {
        cout << "Terminal is too small!";
        system("pause");
        return 0;
    }

    ResetGame();

    while (!exitGame)
    {
        clock_t start = clock();

        while (!gameOver && !exitGame && !restartGame)
        {
            Input();

            if (clock() >= start + 120)
            {
                Logic();
                start = clock();
            }
        }

        if (exitGame)
            break;

        if (restartGame)
        {
            ResetGame();
            continue;
        }

        GameOverScreen();

        while (!exitGame && !restartGame)
        {
            if (_kbhit())
            {
                int key = _getch();

                if (key == 27)
                    exitGame = true;

                if (key == 'r' || key == 'R')
                    restartGame = true;
            }

            Sleep(20);
        }

        if (restartGame)
            ResetGame();
    }

    SetColor(7);

    system("cls");

    return 0;
}
