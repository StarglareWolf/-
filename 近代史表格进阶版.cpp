//初始化数据
//#include"Student.h"
//int main()
//{
//	Student stu;
//	ofstream ofile1("", ios::out);              //避免我哪天误删
//	stu.setting();
//	vector<string>v1 = stu.getnum();
//	vector<string>v2 = stu.getname();
//	vector<int>v3 = stu.gettimes();
//	vector<int>v4;
//	size_t start = 0;
//	size_t end = 32;
//	for (int i = 0; i < 94; i++)
//	{
//		ofile1 << setw(9) << v1[i] << " " << setw(9) << v2[i] << " ";
//		stu.puttimeinfile(start, end, ofile1, v3);
//		start = min(start + 32, v3.size());
//		end = min(end + 32, v3.size());
//		ofile1 << endl;
//	}
//	ofile1.close();
//	ifstream ifile1("");                     //避免我哪天误删
//	string num, name;
//	const size_t solid = 32;
//	while (ifile1 >> num >> name)
//	{
//		v1.push_back(num);
//		v2.push_back(name);
//		for (size_t i = 0; i < solid; i++)
//		{
//			int n;
//			if (ifile1 >> n)
//			{
//				v4.push_back(n);
//			}
//			else
//				break;
//		}
//
//	}
//	ifile1.close();
//	cout << "请问需要更改多少天的日期：";
//	int need;
//	cin >> need;
//	for (int i = 0; i < need; i++)
//	{
//		cout << "请输入日期：";
//		int date;
//		cin >> date;
//		cout << "请输入需要更改的人数：";
//		int count;
//		cin >> count;
//		for (int i = 0; i < count; i++)
//		{
//			string num;
//			size_t numplace, dateplace;
//			dateplace = stu.timeplace(date, v4);
//			cout << "dateplace=" << dateplace << endl;
//			cout << "请输入学号：";
//			cin >> num;
//			numplace = stu.numplace(num, v1);
//			cout << "numplace=" << numplace << endl;
//			cout << "请输入需要添加的分数（0取消）:";
//			int goal;
//			cin >> goal;
//			stu.updatetimes(numplace, dateplace, goal, v4);
//		}
//	}
//	ofstream ofile2("", ios::out);                   //避免我哪天误删
//	start = 0;
//	end = 32;
//	for (int i = 0; i < 94; i++)
//	{
//		if (i == 0)
//		{
//			ofile2 << setw(18) << v1[i] << setw(14) << v2[i] << " ";
//		}
//		else
//		{
//			ofile2 << setw(12) << v1[i];
//			if (v2[i].size() == 4)
//			{
//				ofile2 << setw(13.5) << v2[i] << " ";
//			}
//			else
//			{
//				ofile2 << setw(12) << v2[i] << " ";
//			}
//		}
//		stu.puttimeinfile(start, end, ofile2, v4);
//		start = min(start + 32, v4.size());
//		end = min(end + 32, v4.size());
//		ofile2 << endl;
//	}
//	ofile2.close();
//	return 0;
//}






//只负责更新数据
#include"Student.h"
#include<unordered_map>
int main()
{
	Student stu;
	vector<string>v1;
	vector<string>v2;
	vector<int>v3;
	size_t start = 0;
	size_t end = 32;
	ifstream ifile1("C:\\Users\\windows\\Desktop\\historyStudent.txt");
	string num, name;
	const size_t solid = 32;
	size_t mfind = 0;
	unordered_map<string, size_t>unm;
	while (ifile1 >> num >> name)
	{
		v1.push_back(num);
		v2.push_back(name);
		unm[v2[mfind]] = mfind;
		mfind++;
		for (size_t i = 0; i < solid; i++)
		{
			int n;
			if (ifile1 >> n)
			{
				v3.push_back(n);
			}
			else
				break;
		}

	}
	ifile1.close();
	cout << "请问你需要查找学号还是更改分数数据(学号/分数):";
	string str;
	cin >> str;
	if (str == "学号")
	{
		cout << "请问需要查找多少人的学号:";
		int total;
		cin >> total;
		for (int i = 0; i < total; i++)
		{
			cout << "请输入姓名:";
			string str2;
			cin >> str2;
			auto it = unm.find(str2);
			if (it != unm.end())
			{
				cout << "对应学号为:" << v1[it->second] << endl;
			}
			else
			{
				cout << "没找到相应学生，请检查是否输入错误!";
				i--;
			}
		}
		cout << "你共查找了" << total << "名学生的学号" << endl;
		cout << "请问需要跳转到更改界面吗(需要/不需要):";
		string str3;
		cin >> str3;
		if (str3 == "需要")
		{
			str = "分数";
		}
		else if (str3 == "不需要")
		{
			return 0;
		}
	}
	if (str == "分数")
	{
		cout << "请问需要更改多少天的日期：";
		int need;
		cin >> need;
		for (int i = 0; i < need; i++)
		{
			cout << "请输入日期：";
			int date;
			cin >> date;
			cout << "请输入需要更改的人数：";
			int count;
			cin >> count;
			for (int i = 0; i < count; i++)
			{
				string num;
				size_t numplace, dateplace;
				dateplace = stu.timeplace(date, v3);
				cout << "请输入学号：";
				cin >> num;
				numplace = stu.numplace(num, v1);
				int punish = 0;
				for (size_t j = 0; j < dateplace; j++)
				{
					if (v3[numplace * 32 + j] <=-3)
					{
						punish++;
					}
				}
				if (punish > 0)
				{
					cout << "该生曾无故旷课或缺勤" << punish << "次,如果这次登记旷课，需要扣除" << 5 * (punish+1) << "分，如果不是这种情况，当我没说" << endl;
				}
				cout << "请输入需要添加的分数（0取消）:";
				int goal;
				cin >> goal;
				stu.updatetimes(numplace, dateplace, goal, v3);
			}
		}
	}
	ofstream ofile2("C:\\Users\\windows\\Desktop\\historyStudent.txt", ios::out);
	start = 0;
	end = 32;
	for (int i = 0; i < 94; i++)
	{
		if (i == 0)
		{
			ofile2 << setw(18) << v1[i] << setw(14) << v2[i] << " ";
		}
		else
		{
			ofile2 << setw(12) << v1[i];
			if (v2[i].size() == 4)
			{
				ofile2 << setw(13.5) << v2[i] << " ";
			}
			else
			{
				ofile2 << setw(12) << v2[i] << " ";
			}
		}
		stu.puttimeinfile(start, end, ofile2, v3);
		start = min(start + 32, v3.size());
		end = min(end + 32, v3.size());
		ofile2 << endl;
	}
	ofile2.close();
	return 0;
}