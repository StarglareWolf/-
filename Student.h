#pragma once
#include<iostream>
#include<fstream>
#include<vector>
#include"Date.h"
using namespace std;
class Student :public Date
{
private:
	vector<string>num;
	vector<string>name;
	vector<int>times;
public:
	void setnum();
	void setname();
	void settimes();
	vector<string>getnum() { return num; }
	vector<string>getname() { return name; }
	vector<int>gettimes() { return times; }
	void puttimeinfile(size_t&, size_t&, ofstream&, vector<int>&);
	void setting() { settimes(); setnum(); setname(); }
	size_t numplace(string&, vector<string>&);
	size_t timeplace(int&, vector<int>&);
	void updatetimes(size_t&, size_t&, int&, vector<int>&);
	void putinfile(int&, size_t&, size_t&, vector<string>&, vector<string>&, vector<int>&, ofstream&);
};

void Student::setnum()
{
	cout << "请输入学号（先输入“学号”二字）：" << endl;
	string str;
	for (int i = 0; i < 94; i++)
	{
		cin >> str;
		num.push_back(str);
	}
}
void Student::setname()
{
	cout << "请输入姓名（先输入“姓名”二字）：" << endl;
	string str;
	for (int i = 0; i < 94; i++)
	{
		cin >> str;
		name.push_back(str);
	}
}
void Student::settimes()
{
	int a[94][32] = { 0 };
	vector<int>date = getdate();
	int i = 0;
	for (int n : date)
	{
		a[0][i] = n;
		i++;
	}
	for (int j = 0; j < 94; j++)
	{
		for (int k = 0; k < 32; k++)
		{
			times.push_back(a[j][k]);
		}
	}
}
void Student::puttimeinfile(size_t& start, size_t& end, ofstream& ofile, vector<int>& vec)
{
	end = min(end, vec.size());
	if (end > 33)
	{
		for (size_t i = start; i < end; i++)
		{
			ofile << setw(6) << vec[i] << " ";
		}
	}
	else
	{
		for (size_t i = start; i < end; i++)
		{
			ofile << setw(4) << vec[i] << " ";
		}
	}
}

size_t Student::numplace(string& str, vector<string>& vec)
{
	for (size_t i = 0; i < vec.size(); i++)
	{
		if (vec[i] == str)
		{
			return i;
		}
	}
}
size_t Student::timeplace(int& t, vector<int>& vec)
{
	for (size_t i = 0; i < vec.size(); i++)
	{
		if (vec[i] == t)
		{
			return i;
		}
	}
}
void Student::updatetimes(size_t& nu, size_t& date, int& add, vector<int>& vec)
{
	size_t target = date + nu * 32;
	vec[target] += add;
}
void Student::putinfile(int& time, size_t& start, size_t& end, vector<string>& v1, vector<string>& v2, vector<int>& v3, ofstream& ofile)
{
	for (int i = 0; i < time; i++)
	{
		ofile << v1[i] << " " << v2[i] << " ";
		puttimeinfile(start, end, ofile, v3);
		start = min(start + 32, v3.size());
		end = min(end + 32, v3.size());
		ofile << endl;
	}
}