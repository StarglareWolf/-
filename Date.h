#pragma once
#include<iostream>
#include<vector>
#include<chrono>
using namespace std;
using namespace std::chrono;
class Date
{
private:
	int month;
	int day;
public:
	int getmonth() { return month; }
	int getday() { return day; }
	vector<int>getdate()
	{
		vector<int>vec;
		year_month_day start = 2026y / March / 9d;
		year_month_day end = 2026y / June / 28d;
		int i = 0;
		for (auto day = sys_days{ start }; day <= sys_days{ end }; day += days{ 1 })
		{
			weekday wd{ day };
			if (wd == Monday || wd == Friday)
			{
				auto ymd = year_month_day{ day };
				month = static_cast<unsigned>(ymd.month());
				int day = static_cast<unsigned>(ymd.day());
				vec.push_back(month * 100 + day);
				i++;
			}
		}
		cout << "本学期总共需要设置";
		cout << i << "次日期" << endl;
		return vec;
	}
};
