
#include <iostream>
#include <Windows.h>
#include <conio.h>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <chrono>

using namespace std;

class Console
{
public:
    static void SetColor(int color)
    {
        SetConsoleTextAttribute(
            GetStdHandle(STD_OUTPUT_HANDLE), color);
    }

    static void GotoXY(int x, int y)
    {
        COORD coordinate;
        coordinate.X = x;
        coordinate.Y = y;

        SetConsoleCursorPosition(
            GetStdHandle(STD_OUTPUT_HANDLE), coordinate);
    }

    static void HideCursor()
    {
        HANDLE consoleHandle =
            GetStdHandle(STD_OUTPUT_HANDLE);

        CONSOLE_CURSOR_INFO info;
        info.dwSize = 100;
        info.bVisible = FALSE;

        SetConsoleCursorInfo(consoleHandle, &info);
    }

    static void GetSize(int& width, int& height)
    {
        CONSOLE_SCREEN_BUFFER_INFO csbi;

        GetConsoleScreenBufferInfo(
            GetStdHandle(STD_OUTPUT_HANDLE), &csbi);

        width = csbi.srWindow.Right -
            csbi.srWindow.Left + 1;

        height = csbi.srWindow.Bottom -
            csbi.srWindow.Top + 1;
    }
};

enum Direction
{
    LEFT,
    RIGHT,
    UP,
    DOWN
};

class Snake
{
private:
    vector<COORD> body;
    Direction direction;

public:
    Snake()
    {
        Reset(30, 12);
    }

    void Reset(int x, int y)
    {
        body.clear();

        COORD position;
        position.X = x;
        position.Y = y;

        body.push_back(position);

        direction = RIGHT;
    }

    void SetDirection(Direction newDirection)
    {
        if (direction == LEFT && newDirection == RIGHT)
            return;

        if (direction == RIGHT && newDirection == LEFT)
            return;

        if (direction == UP && newDirection == DOWN)
            return;

        if (direction == DOWN && newDirection == UP)
            return;

        direction = newDirection;
    }

    COORD GetHead() const
    {
        return body.front();
    }

    COORD GetTail() const
    {
        return body.back();
    }

    COORD GetNextPosition() const
    {
        COORD next = GetHead();

        switch (direction)
        {
        case LEFT:
            next.X--;
            break;

        case RIGHT:
            next.X++;
            break;

        case UP:
            next.Y--;
            break;

        case DOWN:
            next.Y++;
            break;
        }

        return next;
    }

    bool Contains(COORD position) const
    {
        for (int i = 0; i < body.size(); i++)
        {
            if (body[i].X == position.X &&
                body[i].Y == position.Y)
            {
                return true;
            }
        }

        return false;
    }

    bool CanMove(COORD next, int width,
        int height, bool eating) const
    {
        if (next.X <= 0 || next.X >= width - 1 ||
            next.Y <= 1 || next.Y >= height - 1)
        {
            return false;
        }

        for (int i = 0; i < body.size(); i++)
        {
            if (!eating && i == body.size() - 1)
                continue;

            if (next.X == body[i].X &&
                next.Y == body[i].Y)
            {
                return false;
            }
        }

        return true;
    }

    void Move(COORD next, bool eating)
    {
        if (!eating)
            body.pop_back();

        body.insert(body.begin(), next);
    }

    void Draw()
    {
        SetColor(10);

        for (int i = 0; i < body.size(); i++)
        {
            Console::GotoXY(body[i].X, body[i].Y);

            if (i == 0)
                cout << '#';
            else
                cout << 'o';
        }
    }
};

class Food
{
private:
    COORD position;

public:
    COORD GetPosition() const
    {
        return position;
    }

    bool IsAt(COORD point) const
    {
        return position.X == point.X &&
            position.Y == point.Y;
    }

    bool Create(int width, int height,
        const Snake& snake)
    {
        vector<COORD> freeCells;

        for (int y = 2; y < height - 1; y++)
        {
            for (int x = 1; x < width - 1; x++)
            {
                COORD point;
                point.X = x;
                point.Y = y;

                if (!snake.Contains(point))
                    freeCells.push_back(point);
            }
        }

        if (freeCells.empty())
            return false;

        position = freeCells[rand() % freeCells.size()];

        return true;
    }

    void Draw()
    {
        SetColor(12);

        Console::GotoXY(position.X, position.Y);

        cout << '@';
    }
};

class Game
{
private:
    int WIDTH;
    int HEIGHT;
    int score;

    bool gameOver;
    bool exitGame;
    bool restartGame;

    Snake snake;
    Food food;

public:
    Game()
    {
        WIDTH = 60;
        HEIGHT = 25;

        score = 0;

        gameOver = false;
        exitGame = false;
        restartGame = false;
    }

    void DrawBorder()
    {
        SetColor(11);

        for (int x = 0; x < WIDTH; x++)
        {
            Console::GotoXY(x, 0);
            cout << (char)219;

            Console::GotoXY(x, HEIGHT - 1);
            cout << (char)219;
        }

        for (int y = 0; y < HEIGHT; y++)
        {
            Console::GotoXY(0, y);
            cout << (char)219;

            Console::GotoXY(WIDTH - 1, y);
            cout << (char)219;
        }
    }

    void DrawScore()
    {
        SetColor(14);

        Console::GotoXY(2, 1);
        cout << "SCORE: " << score << "       ";

        if (WIDTH >= 45)
        {
            Console::GotoXY(WIDTH - 17, 1);
            cout << "ARROWS: MOVE";

            Console::GotoXY(WIDTH - 5, 1);
            cout << "ESC";
        }
    }

    void ResetGame()
    {
        score = 0;

        gameOver = false;
        restartGame = false;

        snake.Reset(WIDTH / 2, HEIGHT / 2);

        system("cls");

        DrawBorder();

        food.Create(WIDTH, HEIGHT, snake);
        food.Draw();

        snake.Draw();

        DrawScore();
    }

    void Input()
    {
        if (!_kbhit())
            return;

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
                snake.SetDirection(UP);
                break;

            case 80:
                snake.SetDirection(DOWN);
                break;

            case 75:
                snake.SetDirection(LEFT);
                break;

            case 77:
                snake.SetDirection(RIGHT);
                break;
            }
        }
    }

    void Logic()
    {
        COORD next = snake.GetNextPosition();

        bool eating = food.IsAt(next);

        if (!snake.CanMove(next, WIDTH, HEIGHT, eating))
        {
            gameOver = true;
            return;
        }

        if (!eating)
        {
            COORD last = snake.GetTail();

            SetColor(7);

            Console::GotoXY(last.X, last.Y);

            cout << ' ';
        }

        snake.Move(next, eating);

        if (eating)
        {
            score += 10;

            if (!food.Create(WIDTH, HEIGHT, snake))
            {
                gameOver = true;
            }
            else
            {
                food.Draw();
            }
        }

        snake.Draw();

        DrawScore();
    }

    void GameOverScreen()
    {
        SetColor(12);

        Console::GotoXY(WIDTH / 2 - 5, HEIGHT / 2);
        cout << "GAME OVER!";

        SetColor(14);

        Console::GotoXY(WIDTH / 2 - 8, HEIGHT / 2 + 2);
        cout << "YOUR SCORE: " << score;

        SetColor(10);

        Console::GotoXY(WIDTH / 2 - 9, HEIGHT / 2 + 4);
        cout << "PRESS R TO RESTART";

        Console::GotoXY(WIDTH / 2 - 9, HEIGHT / 2 + 5);
        cout << "PRESS ESC TO EXIT";
    }

    bool Initialize()
    {
        srand((unsigned int)time(0));

        ShowWindow(GetConsoleWindow(), SW_MAXIMIZE);

        Sleep(200);

        system("cls");

        Console::GetSize(WIDTH, HEIGHT);

        Console::HideCursor();

        if (WIDTH < 25 || HEIGHT < 12)
        {
            cout << "Terminal is too small!";
            system("pause");
            return false;
        }

        ResetGame();

        return true;
    }

    void Run()
    {
        if (!Initialize())
            return;

        while (!exitGame)
        {
            auto start = chrono::steady_clock::now();

            while (!gameOver && !exitGame && !restartGame)
            {
                Input();

                if (exitGame || restartGame)
                    break;

                auto now = chrono::steady_clock::now();

                if (now - start >= chrono::milliseconds(120))
                {
                    Logic();

                    start = chrono::steady_clock::now();
                }

                Sleep(1);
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
    }
};

int main()
{
    Game game;

    game.Run();

    return 0;
}
