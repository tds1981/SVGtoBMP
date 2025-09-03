#pragma once
#include <string>
#include <vector>

using namespace std;

#pragma pack(push,1)
typedef struct atribut_d 
{
	char cm;
	vector<float> v;
};
typedef struct Point { float x; float y; };

class PathSvg
{
public:
	int Parsel(string tag);
	void PrintAtribut_d();
	int StrControl(string& s, const char ch[], string& res);
	vector<float> GetFloatVector(string& s);
	void RelativToAbsolut_d();
	void DrawPath();
	
	bool CharControl(char ch, string simv)
	{
		for (int i = 0; i < simv.length(); i++)
			if (simv[i] == ch) return true;
		return false;
	};
	
	vector<atribut_d> d;

};

