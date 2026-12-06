#include<iostream>
#include<string>
#include<vector>
#include"ReadFile.h"
#include"StrUtils.h"

using std::vector;
using std::string;
using std::cout;
using std::endl;

string inp, origInp;
vector<string> polys;

void readInput()
{
	ReadFile inf("input.txt");
	//ReadFile inf("input_test.txt");
	inf.readLine(inp);
	inf.close();
	origInp = inp;
}

void createPolys()
{
	string big = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	string lit = "abcdefghijklmnopqrstuvwxyz";
	string ss = "  ";
	for(int i = 0; i < 26; i++)
	{
		ss[0] = big[i];
		ss[1] = lit[i];
		polys.push_back(ss);
		ss[0] = lit[i];
		ss[1] = big[i];
		polys.push_back(ss);
	}
}

int calc(string p2)
{
	if(!p2.empty())
	{
		StrUtils::replaceAll(inp, p2.substr(0, 1) , "");
		StrUtils::replaceAll(inp, p2.substr(1, 1) , "");
	}
	while(true)
	{
		bool fnd = false;
		for(string poly : polys)
		{
			if(StrUtils::replaceAll(inp, poly, ""))
				fnd = true;
		}
		if(!fnd) break;
	}
	return inp.size();
}

int main()
{
	readInput();
	createPolys();
	int answer1 = calc("");
	cout << "PART1 answer = " << answer1 << endl;

	/////

	int answer2 = INT_MAX;
	for(string poly : polys)
	{
		inp = origInp;
		answer2 = std::min(calc(poly), answer2);
	}
	cout << "PART2 answer = " << answer2 << endl;

	return 0;
}
