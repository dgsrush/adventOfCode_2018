#include<iostream>
#include<string>
#include<vector>
#include"ReadFile.h"
#include"StrUtils.h"

using std::cout;
using std::endl;
using std::string;
using std::vector;

int minx = INT_MAX;
int maxx = -INT_MAX;
int miny = INT_MAX;
int maxy = -INT_MAX;
char grid[500][500];
char minname;
int mincnt;

class Cell
{
public:
	Cell(int xx, int yy, char n) : x(xx), y(yy), name(n) {}

	void print() { cout << "Cell: " << name << " " << x << " " << y << endl; }

	bool isInfinite()
	{
		//top row
		for(int x = minx; x <= maxx; x++)
			if(grid[miny][x] == name) return true;
		//bottom row
		for(int x = minx; x <= maxx; x++)
			if(grid[maxy][x] == name) return true;
		//left side
		for(int y = miny; y <= maxy; y++)
			if(grid[y][minx] == name) return true;
		//right side
		for(int y = miny; y <= maxy; y++)
			if(grid[y][maxx] == name) return true;
		return false;
	}

	int x, y;
	char name;
};

vector<Cell> cells;

void readInput()
{
	ReadFile inf("input.txt");
	//ReadFile inf("test_input.txt");
	char names[] = { 'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z',
					 'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z' };
	int ii = 0;
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		vector<int> ll;
		StrUtils::tokenizeInt(ss, ", ", ll);
		cells.emplace_back(ll[0], ll[1], names[ii++]);
		minx = std::min(minx, ll[0]);
		maxx = std::max(maxx, ll[0]);
		miny = std::min(miny, ll[1]);
		maxy = std::max(maxy, ll[1]);
	}
	inf.close();
	minx--;
	miny--;
	maxx++;
	maxy++;
}

void buildGrid()
{
	for(int y = miny; y <= maxy; y++)
	{
		for(int x = minx; x <= maxx; x++)
		{
			grid[y][x] = '.';
			for(Cell cell : cells)
			{
				if(cell.x == x && cell.y == y)
					grid[y][x] = cell.name;
			}
		}
	}
}

void printGrid()
{
	for(int y = miny; y <= maxy; y++)
	{
		for(int x = minx; x <= maxx; x++)
			cout << grid[y][x];
		cout << endl;
	}
}

void findClosestCell(int x, int y)
{
	int mindist = INT_MAX;
	mincnt = 0;
	minname = '.';
	for(Cell cell : cells)
	{
		int dist = abs(x-cell.x) + abs(y-cell.y);
		if(dist == mindist)
			mincnt++;
		if(dist < mindist)
		{
			mindist = dist;
			mincnt = 1;
			minname = cell.name;
		}
	}
}

void part1()
{
	readInput();
	buildGrid();

	//loop thru each cell in grid
	//	assign closest Cell if there is one
	for(int y = miny; y <= maxy; y++)
	{
		for(int x = minx; x <= maxx; x++)
		{
			if(grid[y][x] != '.') continue;
			findClosestCell(x, y);
			if(mincnt == 1)
				grid[y][x] = minname;
		}
	}

	//if a Cell exists on the edge of the grid, then it is infinite
	//count the non-infinite Cells
	int answer1 = 0;
	for(Cell c : cells)
	{
		if(c.isInfinite()) continue;
		int cnt = 0;
		for(int y = miny; y <= maxy; y++)
		{
			for(int x = minx; x <= maxx; x++)
			{
				if(grid[y][x] == c.name) cnt++;
			}
		}
		answer1 = std::max(answer1, cnt);
	}

	cout << "PART1 answer = " << answer1 << endl;
}

void part2()
{
	readInput();
	buildGrid();

	int answer2 = 0;
	for(int y = miny; y <= maxy; y++)
	{
		for(int x = minx; x <= maxx; x++)
		{
			int total = 0;
			for(Cell cell : cells)
			{
				int dist = abs(x-cell.x) + abs(y-cell.y);
				total += dist;
			}
			if(total < 10000)
				answer2++;
		}
	}

	cout << "PART2 answer = " << answer2 << endl;
}

int main()
{
	part1();
	cells.clear();
	part2();
	return 0;
}
