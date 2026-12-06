#include<iostream>
#include<string>
#include<vector>
#include<set>
#include"ReadFile.h"

void readInput(std::vector<int> &ll)
{
	mhr::ReadFile inf("input.txt");
	std::string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		ll.push_back(std::stoi(ss));
	}
	inf.close();
}

int main()
{
	std::vector<int> ll;
	readInput(ll);

	int answer1 = 0;
	for(int ii : ll)
		answer1 += ii;
	std::cout << "PART1 answer = " << answer1 << std::endl;

	////////////////////////////////////////

	std::set<int> fnd;
	int freq = 0;
	while(true)
	{
		for(int ii : ll)
		{
			freq += ii;
			if(fnd.count(freq))
			{
				std::cout << "PART2 answer = " << freq << std::endl;
				return 0;
			}
			fnd.insert(freq);
		}
	}

	return 0;
}
