#include "PathSvg.h"
#include <iostream>

int PathSvg::StrControl(string& s, const char ch[], string& res)
{
	typedef struct a
	{
		string s;
		int r;
	};

	vector <a> vs;
	vs.resize(1);
	int ivs = 0;
	int k = 0;
	while (ch[k])
		if (ch[k] != ' ') vs.at(ivs).s += ch[k++];
		else { vs.resize(vs.size() + 1); ivs++; k++; } 

	for (int i = 0; i < s.length(); i++)
	{
		for (auto it = vs.begin(); it < vs.end(); it++)
		{
			if (CharControl(s[i], it->s)) it->r++;
			else it->r = 0;
			if (it->r == it->s.length()) { s = s.substr(i + 1); res = it->s; return i; }
		}
	}
	return -1;
};

vector<float> PathSvg::GetFloatVector(string &s)
{

	string numStr;
	vector<float> R;
	int pos = 0;
	auto numControl{ [](char ch) {return ch >= '0' && ch <= '9'; } };
	auto BeginNumControl{ [](char ch) {return ch == '-' || (ch >= '0' && ch <= '9') || ch == '.'; } };

	while (!BeginNumControl(s[pos])) { pos++; };
	while (pos < s.length())
	{
		bool dot = true;
		if (BeginNumControl(s[pos]))
		{
			do {
				if (s[pos] == '.') dot = false;
				numStr += s[pos]; pos++;
			} while (numControl(s[pos]) || (dot && s[pos] == '.'));

			R.push_back(stof(numStr));
			numStr.clear();
		}
		if (!BeginNumControl(s[pos]) && s[pos] != ' ' && s[pos] != '\n' && s[pos] != '\r') break; //если любой символ, кроме пробела и цифры прерываем работу цикла 
		if (!BeginNumControl(s[pos])) pos++;
	}
	int k = 0;
	//printf("\n GetFloatVector: \n"); for (auto it = R.begin(); it < R.end(); it++) { printf(" %f ", *it); if ((++k) % 6 == 0) printf(" \n"); }
	s = s.substr(pos);
	return R;
}

int PathSvg::Parsel(string tag)
{
	//char gap[] = { ' ', '\n', '\r', '\t' };
	int p = tag.find("<path");
	if (p == -1) { printf("Not found tag path \n"); return 0; };
	string sc = tag.substr(p+6);
	string res;
	if (StrControl(sc, "d", res) != -1)
		if (StrControl(sc, "=", res) != -1 && StrControl(sc, "\"", res) != -1)
			while (StrControl(sc, "M m A a C c S s Q q T t L l H h V v z \"", res) != -1 && res != "\"")
			{
				vector<float> vF;
				if (res != "z") vF = GetFloatVector(sc);
				d.push_back({ res[0], vF});
			}
	PrintAtribut_d();
	//RelativToAbsolut_d();
	//PrintAtribut_d();
}

void PathSvg::PrintAtribut_d()
{
	printf("----------- Print atribut d ------------------ \n ");
	for (auto atr = d.begin(); atr < d.end(); atr++)
	{
		printf("\n Command: %c --> ", atr->cm);
		for (auto it = atr->v.begin(); it < atr->v.end(); it++) { printf(" %f ", *it); }
	}
	printf(" \n ");
}

void PathSvg::RelativToAbsolut_d()
{
	Point P = {0, 0};
	for (auto atr = d.begin(); atr < d.end(); atr++)
	{
		auto it = atr->v.begin();
		if(islower(atr->cm) && atr->cm != 'z')
			while(it < atr->v.end()) 
			{
				if (atr->cm != 'v') { P.x += *it;  *it = P.x;  it++; }
				if (atr->cm != 'h') { P.y += *it;  *it = P.y;  it++; }
			}
		else 			
			while (it < atr->v.end())
			{
				if (atr->cm != 'V') { P.x = *it;  it++; }
				if (atr->cm != 'H') { P.y = *it;  it++; }
			}
	}
}

void PathSvg::DrawPath()
{
	/*for (auto atr = d.begin(); atr < d.end(); atr++)
	switch (atr->cm)
	{
		case 'M':  m(GN, true); break;
		case 'm':  m(GN, false); break;
		case 'L':  L(GN, { 100, 150, 255 }, thick, true); break;
		case 'l':  L(GN, { 100, 150, 255 }, thick, false); break;
		case 'v':  command_v(GN, { 100, 150, 255 }, thick, false); break;
		case 'z':  L(vector<float>{M.x, M.y}, { 100, 150, 255 }, thick); tagPos++; break;
		case 'C':  C(GN, { 100, 150, 255 }, thick, true); break;
		case 'c':  C(GN, { 100, 150, 255 }, thick, false); break;
		case 'A':  A(GN, { 100, 150, 255 }, thick, false); break;
		case '"':  tagPos = tag.length(); break;
		default: tagPos++;
	}
*/
}
