#include<iostream>
#include<string>
#include<vector>
#include<map>
#include<set>
#include<algorithm>
#include"ReadFile.h"
#include"StrUtils.h"

using std::vector;
using std::map;
using std::set;
using std::string;
using std::cout;
using std::endl;

class Event
{
public:
	Event(string ss)
	{
		year = std::stoi(ss.substr(1, 4));
		month = std::stoi(ss.substr(6, 2));
		day = std::stoi(ss.substr(9, 2));
		hour = std::stoi(ss.substr(12, 2));
		min = std::stoi(ss.substr(15, 2));
		event = ss.substr(19);
	}

	void print()
	{
		cout << year << "-" << month << "-" << day << " ";
		cout << hour << ":" << min << "\t";
		cout << event << " " << getGuardId();
		if(isFallsAsleep()) cout << " SLEEP" << endl;
		if(isWakesUp()) cout << " WAKE" << endl;
		cout << endl;
	}

	int getGuardId()
	{
		vector<string> ll;
		StrUtils::tokenize(event, " #", ll);
		if(ll[0] != "Guard") return -1;
		return std::stoi(ll[1]);
	}

	bool isFallsAsleep() { return StrUtils::startsWith(event, "falls"); }
	bool isWakesUp() { return StrUtils::startsWith(event, "wakes"); }

	static bool EventCompare(Event e1, Event e2)
	{
		if(e1.year  != e2.year)  return (e1.year  < e2.year);
		if(e1.month != e2.month) return (e1.month < e2.month);
		if(e1.day   != e2.day)   return (e1.day   < e2.day);
		if(e1.hour  != e2.hour)  return (e1.hour  < e2.hour);
		return (e1.min < e2.min);
	}

	int year, month, day;
	int hour, min;
	string event;
};

vector<Event> events;

void readInput()
{
	ReadFile inf("input.txt");
	//ReadFile inf("input_test.txt");
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		events.emplace_back(ss);
	}
	inf.close();
}

int main()
{
	readInput();
	std::sort(events.begin(), events.end(), Event::EventCompare);

	set<int> ids;
	map<string, int> minutes; //id+":"+min -> count

	int p2id = -1;
	int p2mx = -1;
	int p2day = -1;

	int start = 0;
	int curId = 0;
	for(Event e : events)
	{
		int id = e.getGuardId();
		if(id >= 0)
		{
			curId = id;
			ids.emplace(id);
		}
		else
		{
			if(e.isFallsAsleep())
				start = e.min;
			else if(e.isWakesUp())
			{
				for(int i = start; i < e.min; i++)
				{
					string key = std::to_string(curId) + ":" + std::to_string(i);
					if(minutes.count(key) == 0)
						minutes[key] = 1;
					else
						minutes[key]++;

					int hrs = minutes[key];
					if(hrs > p2mx)
					{
						p2mx = hrs;
						p2id = curId;
						p2day = i;
					}
				}
			}
		}
	}

	//find # hours asleep for each guard
	map<int, int> hoursAsleep; //id -> count
	for(int id : ids)
	{
		for(int i = 0; i < 60; i++)
		{
			string key = std::to_string(id) + ":" + std::to_string(i);
			hoursAsleep[id] += minutes[key];
		}
	}

	//get id of max hours of sleep
	int mx = -1;
	for(int id : ids)
	{
		int hrs = hoursAsleep[id];
		if(hrs > mx)
		{
			curId = id;
			mx = hrs;
		}
	}

	//get day of max hour slept
	mx = -1;
	int day = -1;
	for(int i = 0; i < 60; i++)
	{
		string key = std::to_string(curId) + ":" + std::to_string(i);
		int hrs = minutes[key];
		if(hrs > mx)
		{
			mx = hrs;
			day = i;
		}
	}

	long answer1 = day * curId;
	cout << "PART1 answer = " << answer1 << endl;

	long answer2 = p2day * p2id;
	cout << "PART2 answer = " << answer2 << endl;

	return 0;
}
