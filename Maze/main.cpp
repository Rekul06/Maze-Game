/*
	GPF Week 6 - Maze Start Code
*/

#include <iostream>
#include <vector>
#include <time.h>
#include <stdio.h>
#include <fstream>

#include "Framework.h"
using namespace std;

// Screen dimensions
int gScreenWidth{ 800 };
int gScreenHeight{ 600 };

// Delay to slow things down
int gTimeDelayMS{ 100 };

// Maze size as constants
constexpr int kMazeColumnsX{ 20 };
constexpr int kMazeRowsY{ 20 };

/*
	2 Dimensional Arrays
	You can think of these as being an array of arrays
	
	The maze has kMazeColumnsX columns across (20 by default) represented by an array
	We then have kMazeRowsY (20) of these arrays, one for each row
	
	Columns and rows can be confusing so we tend to prefer working with x and y
	x is the horizontal axis (columns) across and y is the vertical axis (rows) down.

	Each single item is called a cell. 
	
	E.g. to output the value of the cell at 16 X (column 16) and 1 Y (row 1) we would write:
	cout << map[1][16] << endl; // outputs G
*/

char map[kMazeRowsY][kMazeColumnsX] = {
	// 20 columns (x axis) by 20 rows (y axis)
	// X0   X1   X2   X3   X4   X5   X6   X7   X8   X9   X10  X11  X12  X13  X14  X15  X16  X17  X18  X19 
	{ 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W' },	//Y0
	{ 'W', '.', '.', '.', '.', 'W', '.', '.', '.', 'W', 'W', '.', '.', '.', '.', '.', '.', '.', '.', 'W' },	//Y1
	{ 'W', '.', 'W', 'W', 'W', 'W', 'W', 'W', '.', 'W', '.', '.', 'W', 'W', 'W', 'W', 'W', 'W', '.', 'W' },	//Y2
	{ 'W', '.', 'W', '.', '.', '.', 'W', '.', '.', 'W', '.', 'W', 'W', '.', 'W', '.', '.', '.', '.', 'W' },	//Y3
	{ 'W', '.', 'W', '.', 'W', '.', 'W', '.', 'W', 'W', '.', 'W', 'W', '.', 'W', 'W', 'W', '.', 'W', 'W' },	//Y4
	{ 'W', '.', 'W', '.', 'W', '.', '.', '.', '.', '.', '.', '.', 'W', '.', 'W', '.', '.', '.', '.', 'W' },	//Y5
	{ 'W', '.', 'W', '.', 'W', 'W', 'W', '.', '.', 'W', 'W', '.', 'W', '.', 'W', '.', 'W', '.', '.', 'W' },	//Y6
	{ 'W', '.', 'W', '.', 'W', '.', 'W', 'W', 'W', 'W', 'W', '.', 'W', '.', 'W', '.', 'W', 'W', 'W', 'W' },	//Y7
	{ 'W', '.', '.', '.', '.', '.', '.', '.', '.', '.', 'W', '.', '.', '.', 'W', '.', '.', '.', '.', 'W' },	//Y8
	{ 'W', '.', 'W', '.', 'W', '.', 'W', 'W', '.', 'W', 'W', 'W', '.', 'W', 'W', 'W', 'W', '.', 'W', 'W' },	//Y9
	{ 'W', '.', 'W', 'W', 'W', 'W', 'W', 'W', '.', 'W', 'W', 'W', '.', 'W', '.', 'W', 'W', '.', 'W', 'W' },	//Y10
	{ 'W', '.', '.', '.', '.', 'W', '.', '.', '.', 'W', 'W', '.', '.', '.', '.', 'W', '.', '.', '.', 'W' },	//Y11
	{ 'W', '.', 'W', 'W', 'W', 'W', 'W', 'W', '.', '.', '.', '.', 'W', '.', 'W', 'W', 'W', 'W', '.', 'W' },	//Y12
	{ 'W', '.', 'W', '.', '.', '.', 'W', '.', '.', 'W', 'W', '.', 'W', '.', 'W', '.', '.', '.', '.', 'W' },	//Y13
	{ 'W', '.', 'W', '.', 'W', '.', 'W', '.', 'W', 'W', 'W', '.', 'W', '.', 'W', '.', 'W', 'W', 'W', 'W' },	//Y14
	{ 'W', '.', 'W', '.', 'W', '.', '.', '.', '.', '.', 'W', '.', 'W', '.', 'W', '.', '.', '.', 'W', 'W' },	//Y15
	{ 'W', '.', 'W', '.', 'W', 'W', 'W', '.', '.', 'W', 'W', '.', 'W', '.', '.', '.', 'W', '.', '.', 'W' },	//Y16
	{ 'W', '.', 'W', '.', 'W', '.', 'W','W', 'W', 'W', '.', '.', 'W', 'W', 'W', '.', 'W', 'W', '.', 'W' },	//Y17
	{ 'W', 'P', '.', '.', '.', '.', '.', '.', '.', 'W', '.', '.', '.', '.', '.', '.', '.', '.', '.', 'W' },	//Y18
	{ 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W' },	//Y19
};

void DrawMaze() {
	for (size_t CellY = 0; CellY < kMazeRowsY; CellY++)
	{
		for (size_t CellX = 0; CellX < kMazeColumnsX; CellX++)
		{
			char cell = map[CellY][CellX];

			switch (cell)
			{
			case 'W':
				ChangeColour(0, 0, 0);
				break;
			case '.':
				ChangeColour(255, 255, 255);
				break;
			case 'P':
				ChangeColour(0, 0, 255);
				break;
			case 'G':
				ChangeColour(255, 0, 0);
				break;
			default:
				break;
				}

				DrawRectangle(CellX * 40, CellY * 30, 40, 30);
			}
		}
	}

void SaveMaze(const char* mazeFilename) {
	ofstream output(mazeFilename);
	if (output.fail()) {
		cerr << "Could not open file for write." << endl;
		return;
	}
	for (int y = 0; y < kMazeRowsY; y++) {
		for (int x = 0; x < kMazeColumnsX; x++) {
			output << map[y][x];
		}
		output << endl;
	}
	output.close();

	cout << "Maze is saved to SaveMaze.txt" << endl;
}

void LoadMaze(const char* mazeFilename) {
	ifstream input(mazeFilename);
	if (input.fail()) {
		cerr << "Could not open file for write." << endl;
		return;
	}
	for (int y = 0; y < kMazeRowsY; y++) {
		for (int x = 0; x < kMazeColumnsX; x++) {
			input >> map[y][x];
		}
	}
	input.close();

	cout << "Maze loaded." << endl;
}


void RandomGoalPosition() {
	srand(time(0));

	bool goalPlaced = false;

	while (!goalPlaced) {
	int goalY = rand() % kMazeRowsY;
	int goalX = rand() % kMazeColumnsX;
	
	if (map[goalY][goalX] == '.') {
		map[goalY][goalX] = 'G';
		goalPlaced = true;
		}
	}
}

void FindPlayer(int& playerY, int& playerX) {
	for (int y = 0; y < kMazeRowsY; y++) {
		for (int x = 0; x < kMazeColumnsX; x++) {
			if (map[y][x] == 'P') {
				playerX = x;
				playerY = y;
				return;
			}
		}
	}
}

bool CanMoveThere(int x, int y)
{
	if (x >= kMazeColumnsX || y >= kMazeRowsY)
	{
		return false;
	}
	return map[y][x] != 'W';
}

void GoalReached() {
	float Gold = 10.0f;
	float Silver = 25.0f;
	float Bronze = 50.0f;
	int TimeScore = GetElapsedTime();
	float Time = GetElapsedTime();
	
	int ScoreMultiplier = 0;

	if (TimeScore <= Gold) {
		ScoreMultiplier = 50;
		cout << "You completed the maze in " << Time << " seconds! You win a Gold Medal!" << endl;
		cout << "Final Score: " << (TimeScore + 1000) * ScoreMultiplier << endl;
	}
	else if (Time <= Silver) {
		ScoreMultiplier = 25;
		cout << "You completed the maze in " << Time << " seconds! You win a Silver Medal!" << endl;
		cout << "Final Score: " << (TimeScore + 500) * ScoreMultiplier << endl;
	}
	else {
		ScoreMultiplier = 10;
		cout << "You completed the maze in " << Time << " seconds! You win a Bronze Medal!" << endl;
		cout << "Final Score: " << (TimeScore + 250) * ScoreMultiplier << endl;
	}
	exit(0);
}

void HandleMovement(int& playerX, int& playerY) {
	EKeyPressed key = GetLastKeyPressed();

	if (key == EKeyPressed::eSave) {
		char filename[50];
		cout << "Enter the filename to save:";
		cin >> filename;
		SaveMaze(filename);
		return;
	}
	if (key == EKeyPressed::eLoad) {
		char filename[50];
		cout << "Enter the filename to load:";
		cin >> filename;
		LoadMaze(filename);
		FindPlayer(playerY, playerX);
		return;
	}

	int newX = playerX;
	int newY = playerY;

	switch (key)
	{
	case EKeyPressed::eLeft:
		newX--;
		break;
	case EKeyPressed::eRight:
		newX++;
		break;
	case EKeyPressed::eUp:
		newY--;
		break;
	case EKeyPressed::eDown:
		newY++;
		break;
	default:
		break;
	}



	if (CanMoveThere(newX, newY))
	{

		if (map[newY][newX] == 'G') {
			GoalReached();

			map[playerY][playerX] = '.';
			map[newY][newX] = 'P';
		}
		else {
			map[playerY][playerX] = '.';
			playerX = newX;
			playerY = newY;
			map[playerY][playerX] = 'P';
		}
	}

}


int main()
{
	int playerX = 0;
	int playerY = 0;

	RandomGoalPosition();
	StartClock();
	FindPlayer(playerY, playerX );

	while (UpdateFramework()) {
		HandleMovement(playerX, playerY);
		DrawMaze();
	}

	return 0;
}
