#include<iostream>
#include<string>
#include<vector>
#include<set>
#include"ReadFile.h"

void readInput(std::vector<std::string> &ll)
{
	mhr::ReadFile inf("input.txt");
	std::string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		ll.push_back(ss);
	}
	inf.close();
}

int getLetterCount(char ch, const std::string &ss)
{
	int cnt = 0;
	for(char c : ss)
		if(c == ch) cnt++;
	return cnt;
}

void getCounts(const std::string &ss, int &twoCnt, int &threeCnt)
{
	static char chs[] = {
		'a','b','c','d','e','f','g','h','i','j','k','l','m',
		'n','o','p','q','r','s','t','u','v','w','x','y','z' };

	bool twoFnd = false;
	bool threeFnd = false;
	for(char c : chs)
	{
		int ii = getLetterCount(c, ss);
		if(ii == 2 && !twoFnd)
		{
			twoCnt++;
			twoFnd = true;
		}
		else if(ii == 3 && !threeFnd)
		{
			threeCnt++;
			threeFnd = true;
		}
		if(twoFnd && threeFnd) break;
	}
}

int countDiffs(const std::string &s1, const std::string &s2, std::string &out)
{
	out = "";
	int ret = 0;
	int cnt = s1.size();
	for(int i = 0; i < cnt; i++)
	{
		if(s1[i] != s2[i])
			ret++;
		else
			out.append(1, s1[i]);
	}
	return ret;
}

int main()
{
	std::vector<std::string> ll;
	readInput(ll);

	int twoCnt = 0;
	int threeCnt = 0;
	for(std::string ss : ll)
		getCounts(ss, twoCnt, threeCnt);

	int answer1 = twoCnt * threeCnt;
	std::cout << "PART1 answer = " << answer1 << std::endl;

	////////////////////////////////////////

	bool done = false;
	int cnt = ll.size();
	std::string answer2 = "";
	for(int i = 0; i < cnt; i++)
	{
		for(int j = 0; j < cnt; j++)
		{
			if(i == j) continue;
			if(countDiffs(ll[i], ll[j], answer2) == 1)
			{
				done = true;
				break;
			}
		}
		if(done) break;
	}
	std::cout << "PART2 answer = " << answer2 << std::endl;

	return 0;
}
