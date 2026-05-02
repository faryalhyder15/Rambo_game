#include <iostream>
#include <Windows.h>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include <fstream>

using namespace std;

const int rows = 30, col = 40;
char arr[rows][col];

void draw_stage()
{

	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < col; j++)
		{

			cout << arr[i][j];
		}
		cout << endl;
	}
}

void obstacles(int &count)
{
	int loc;
	while (1)
	{
		loc = rand() % 37;
		if (loc > 3)
		{
			arr[12][loc] = '-';
			arr[12][loc + 1] = '-';
			arr[12][loc + 2] = '-';
			break;
		}
		else
			continue;
	}
	count++;
}

bool checkObstacles()
{
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < col; j++)
		{
			if (arr[i][j] == '-')
			{
				return true;
			}
		}
	}
	return false;
}

void crates()
{
	int loc;
	int loc2;
	while (1)
	{
		loc2 = rand() % 20;
		loc = rand() % 30;
		if (loc > 3 && loc2 > 3)
		{
			if (arr[loc2][loc] != '#' && arr[loc2][loc] != '!' && arr[loc2][loc] != '-')
			{
				arr[loc2][loc] = '+';
				break;
			}
		}
		else
			continue;
	}
}

void cratecollision(int &lives)
{
	int j;
	for (int i = 0; i < rows; i++)
		for (j = 0; j < col; j++)
		{
			if (arr[i][j] == '$' && arr[i][j + 1] == '+' || arr[i][j] == '$' && arr[i + 1][j] == '+' ||
				arr[i][j] == '$' && arr[i - 1][j] == '+' || arr[i][j] == '$' && arr[i][j - 1] == '+')
			{
				lives = 0;
			}
		}
}

void movement(int &x, int &y)
{
	char ch;
	ch = _getch();

	if (int(ch) == 'H')
	{
		if (x > 1)
		{
			arr[x - 1][y] = '$';
			arr[x][y] = ' ';
			x = x - 1;
		}
	}

	if (ch == ' ')
	{
		if (x > 1)
		{
			arr[x - 3][y] = '$';
			arr[x][y] = ' ';
			x = x - 3;
		}
	}

	else if (int(ch) == 'P')
	{
		if (x < 28)
		{
			arr[x + 1][y] = '$';
			arr[x][y] = ' ';
			x = x + 1;
		}
	}
	else if (int(ch) == 'M')
	{
		if (y < 38)
		{
			arr[x][y + 1] = '$';
			arr[x][y] = ' ';
			y = y + 1;
		}
	}
	else if (int(ch) == 'K')
	{
		if (y > 1)
		{
			arr[x][y - 1] = '$';
			arr[x][y] = ' ';
			y = y - 1;
		}
	}

	else if (ch == 's' || ch == 'S')
	{
		if (x > 1)
		{
			arr[x - 1][y] = 'o';
		}
	}
}

void initialize_stage1()
{
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < col; j++)
		{
			if (j == 0 || j == 39 || i == 0 || i == 29)
			{
				arr[i][j] = '*';
			}
			else if ((j == 5 || j == 6 || j == 15 || j == 16 || j == 25 || j == 26) && (i == 2 || i == 3))
			{
				arr[i][j] = '#';
			}
			else if (i == 28 && j == 20)
			{
				arr[i][j] = '$';
			}
			else
				arr[i][j] = ' ';
		}
	}
}

void initialize_stage2()
{

	for (int i = 0; i < rows; i++)
		for (int j = 0; j < col; j++)
			arr[i][j] = ' ';

	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < col; j++)
		{
			if (j == 0 || j == 39 || i == 0 || i == 29)
			{
				arr[i][j] = '*';
			}
			else if ((j == 2 || j == 3 || j == 7 || j == 8 || j == 12 || j == 13 || j == 17 || j == 18 || j == 22 || j == 23 || j == 27 || j == 28) && (i == 2 || i == 3))
			{
				arr[i][j] = '#';
			}
			else
				arr[i][j] = ' ';
		}
	}
}

void obstaclemovement()
{

	for (int i = 29; i >= 0; i--)
	{
		for (int j = 39; j >= 0; j--)
		{
			if (arr[i][j] == '-')
			{
				if (i < 28)
				{

					{
						arr[i + 1][j] = '-';
						arr[i][j] = ' ';
					}
				}
				else
					arr[i][j] = ' ';
			}
		}
	}
}

void tankshooting()
{
	for (int i = 29; i >= 0; i--)
	{
		for (int j = 39; j >= 0; j--)
		{
			if (arr[i][j] == '!')
			{
				if (i < 27)
				{
					arr[i + 2][j] = '!';
					arr[i][j] = ' ';
				}
				else
					arr[i][j] = ' ';
			}
		}
	}
}

void ramboshooting()
{
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < col; j++)
		{
			if (arr[i][j] == 'o')
			{
				if (i > 1)
				{
					arr[i - 1][j] = 'o';
					arr[i][j] = ' ';
				}
				else
					arr[i][j] = ' ';
			}
		}
	}
}

void winning_or_losing(int &score, int &lives, int &score2)
{
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < col; j++)
		{
			if (arr[i][j] == '#' && arr[i + 1][j] == 'o')
			{
				score++;
				arr[i][j] = ' ';
				if (score == 4)
				{
					score2++;
					score = 0;
				}
			}

			else if (arr[i][j] == '#' && arr[i + 1][j] == '$')
				lives--;
			else if (arr[i][j] == '!' && arr[i + 1][j] == '$')
				lives--;
			else if (arr[i][j] == '!' && arr[i][j + 1] == '$')
				lives--;
			else if (arr[i][j] == '!' && arr[i][j - 1] == '$')
				lives--;
			else if (arr[i][j] == '-' && arr[i + 1][j] == '$')
				lives--;
		}
	}
}

void tankMovementStage(bool &check)
{
	if (check)
	{
		for (int i = 2; i < 4; i++)
		{
			for (int j = col - 2; j > 1; j--)
			{
				if (j == col - 3 && arr[i][j] == '#')
				{
					check = false;
					break;
				}
				else if (arr[i][j] == '#')
				{
					arr[i][j + 1] = '#';
					arr[i][j] = ' ';
				}
			}
			if (check == false)
			{
				break;
			}
		}
	}
	else
	{
		for (int i = 2; i < 4; i++)
		{
			for (int j = 2; j < col; j++)
			{
				if (j == 2 && arr[i][j] == '#')
				{
					check = true;
					break;
				}
				else if (arr[i][j] == '#')
				{
					arr[i][j - 1] = '#';
					arr[i][j] = ' ';
				}
			}
			if (check == true)
			{
				break;
			}
		}
	}
}

void tankFire()
{
	for (int j = 0; j < col; j++)
	{
		if (arr[2][j] == '#')
		{
			arr[4][j] = '!';
		}
		if (arr[3][j] == '#')
		{
			arr[5][j] = ' ';
		}
	}
}

bool checkTanks()
{
	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < col; j++)
		{
			if (arr[i][j] == '#')
			{
				return true;
			}
		}
	}
	return false;
}

void generateTanks()
{
	int loc;
	while (1)
	{
		loc = rand() % 37;
		if (loc > 3)
		{
			arr[2][loc] = '#';
			arr[3][loc] = '#';

			arr[2][loc + 5] = '#';
			arr[3][loc + 5] = '#';
			break;
		}
		else
			continue;
	}
}

void writehighscore(int score)
{
	ifstream fin;
	fin.open("highscore.txt");
	int highScore;
	fin >> highScore;
	fin.close();

	if (score > highScore)
	{
		ofstream fout;
		fout.open("highscore.txt");
		fout << score << endl;
		fout.close();
	}
}

void readhighscore()
{
	ifstream fin;
	fin.open("highscore.txt");
	int highscore;
	fin >> highscore;
	fin.close();
	cout << endl
		 << endl
		 << "HIGH SCORE: " << highscore << endl;
	Sleep(200);
	system("pause");
}

int main()
{
	system("color FA");
	int score2 = 0;
	bool enemyMovementCheckStage2 = true;
	bool winlevel1 = true;
	int tankMove = 0;
	int obstacleMove = 0;
	int TankFireStage2 = 0;
	int tankBlletMove = 0;
	int Ramboshooting = 0;
	int crateVar = 0;
	int x = 28, y = 20;
	int obst = 0;
	int dist = 0;
	int lives = 10, score = 0;
	initialize_stage1();
	readhighscore();
	while (1)
	{
		draw_stage();
		tankMove++;
		tankBlletMove++;
		Ramboshooting++;
		TankFireStage2++;
		crateVar++;
		obstacleMove++;
		if (crateVar == 30)
		{
			crates();
			crateVar = 0;
		}
		if (tankMove == 5)
		{
			tankMovementStage(enemyMovementCheckStage2);
			tankMove = 0;
		}
		if (obst < 3)
		{
			obstacles(obst);
		}
		if (!checkObstacles())
		{
			obst = 0;
		}
		if (obstacleMove == 5)
		{
			obstaclemovement();
			obstacleMove = 0;
		}

		if (TankFireStage2 == 15)
		{
			tankFire();
			TankFireStage2 = 0;
		}
		if (tankBlletMove == 10)
		{
			tankshooting();
			tankBlletMove = 0;
		}
		if (!checkTanks())
		{
			generateTanks();
		}
		if (Ramboshooting == 3)
		{
			ramboshooting();
			Ramboshooting = 0;
		}
		cratecollision(lives);

		if (_kbhit())
		{
			movement(x, y);
		}
		winning_or_losing(score, lives, score2);
		cout << "SCORE (Tanks Destroyed):     " << score2 << endl;
		cout << "LIVES:				" << lives << endl;
		cout << "DISTANCE: 			" << dist << endl;
		system("cls");
		if (lives < 1)
		{
			cout << "YOU LOST" << endl;
			cout << "LIVES ENDED" << endl;
			writehighscore(dist);
			return 0;
			break;
		}

		if ((dist > 5000 || score2 > 4) && winlevel1 == true)
		{
			system("cls");
			cout << endl
				 << endl
				 << endl
				 << "YOU WON LEVEL 1" << endl;
			initialize_stage2();
			score2 = score = tankMove = tankBlletMove = Ramboshooting = obst = 0;
			lives = 10;
			winlevel1 = false;
			Sleep(300);
			system("pause");
			continue;
		}
		if (score2 > 8)
		{
			cout << "YOU WON LEVEL 2" << endl;
			writehighscore(dist);
			break;
		}
		dist = dist + 2;
	}
}
