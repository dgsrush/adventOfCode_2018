#include<iostream>
#include<string>
#include<vector>
#include<unordered_map>
#include"ReadFile.h"
#include"StrUtils.h"

using std::vector;
using std::unordered_map;
using std::string;
using std::cout;
using std::endl;

void readInput(vector<string> &ll)
{
	ReadFile inf("input.txt");
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		ll.push_back(ss);
	}
	inf.close();
}

#define GSIZE 1010
int grid[GSIZE][GSIZE];

int countId(int id)
{
	int cnt = 0;
	for(int x = 0; x < GSIZE; x++)
	{
		for(int y = 0; y < GSIZE; y++)
		{
			if(grid[x][y] == id)
				cnt++;
		}
	}
	return cnt;
}

int main()
{
	vector<string> ll;
	readInput(ll);

	for(int x = 0; x < GSIZE; x++)
		for(int y = 0; y < GSIZE; y++)
			grid[x][y] = 0;

	unordered_map<int, int> sizes;

	long answer1 = 0;
	for(string s : ll)
	{
		vector<string> tkns;
		StrUtils::tokenize(s, " #:@,x", tkns);

		int id = std::stoi(tkns[0]);
		int x1 = std::stoi(tkns[1]);
		int y1 = std::stoi(tkns[2]);
		int x2 = x1 + std::stoi(tkns[3]);
		int y2 = y1 + std::stoi(tkns[4]);
		sizes[id] = ((x2-x1)*(y2-y1));

		for(int x = x1; x < x2; x++)
		{
			for(int y = y1; y < y2; y++)
			{
				if(grid[x][y] == 9999) continue;
				if(grid[x][y] > 0)
					grid[x][y] = 9999;
				else
					grid[x][y] = id;
			}
		}
	}

	for(int x = 0; x < GSIZE; x++)
		for(int y = 0; y < GSIZE; y++)
			if(grid[x][y] == 9999)
				answer1++;

	cout << "PART1 answer = " << answer1 << endl;

	////////////////////////////////////////

	long answer2 = 0;
	unordered_map<int, int>::iterator it;
	for(it = sizes.begin(); it != sizes.end(); it++)
	{
		if(countId(it->first) == it->second)
		{
			answer2 = it->first;
			break;
		}
	}

	cout << "PART2 answer = " << answer2 << endl;
	return 0;
}
