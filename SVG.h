#pragma once

#include <string>
#include <stdio.h>
#include <vector>
#include <algorithm>
#include <iterator>
#include <direct.h>
#include <cmath>
#include "TMatrix.h"
#include "BMP.h"
#include "PathSvg.h"
using namespace std;

#pragma pack(push,1)
typedef struct Pix { int x; int y; };
typedef struct PixFloat { float x; float y; };

class SVG
{
	public:
		SVG() {
				Width = 1000; Height = 1000; 
				bitAraay.resize(Width * Height);
				thick = 1;
		}
		~SVG() {
			bitAraay.clear();
			//delete Cls;
		}
	string Open(string nFile);

//private:
	PixFloat PointOnLine(PixFloat A1, PixFloat A2, unsigned int full, unsigned int t) ;
	void m(vector<float> Pf, bool typeAxes = true);
	void L(vector<float> P, ColorPix Color, int thick = 1, bool typeAxes = true);
	void Q(Pix A2, ColorPix Color);
	void C(vector<float> P, ColorPix Color, int thick = 1, bool typeAxes = true);
	void A(vector<float> P, ColorPix Color, int thick = 1, bool typeAxes = true);
	void command_v(vector<float> P, ColorPix Color, int thick, bool typeAxes);
	void GetNum(vector<float> &R);
	void setThick(PixFloat& R0, PixFloat R, int thick, ColorPix Color);
	//void path(string tg);
	vector<float> RelativeToAbsolute(vector<float>P, PixFloat BeginPoint);

	uint32_t   Width;
	uint32_t   Height;
	PixFloat sc = { 1, 1 };
	PixFloat translate = { 0, 0 };
	int thick = 1;
	PixFloat M;
	PixFloat A0;
	vector<ColorPix> bitAraay;
	string tag;
	int tagPos;
	string NamePath;
	string Name;
	bool print = true;
	
	inline Pix GetPointInt(PixFloat Pf) // перевод координат из float в int, 
	 {													// typeAxes = true - абсолютные, false - относительные
		Pix P;
		if (P.x >= 0) P.x = round(Pf.x); else P.x = 0;
		if (P.y >= 0) P.y = round(Pf.y); else P.y = 0;
		return P;
	 }

	PixFloat GetPointTransform(PixFloat Pf) // трансформирование координаты
	{
		A0 = { Pf.x, Pf.y }; //A0 - точка контура в абсолютных координатах, до трансформации
		PixFloat T;
		T.x = translate.x + Pf.x * sc.x;
		T.y = translate.y + Pf.y * sc.y;  
		return T;
	}

	void SaveBmp(string FullNameFile = "")
	{
		if (FullNameFile.size()) Save_Bmp24b(FullNameFile, bitAraay, Width, Height);
		else
		{
			string pth = NamePath + "/OUT/";
			int r = _mkdir(pth.c_str());
			reverse(bitAraay.begin(), bitAraay.end());
			pth += Name + ".bmp";
			Save_Bmp24b(pth, bitAraay, Width, Height);
		}  
	}

	inline void set(Pix A, ColorPix Color)
	{
		if (A.x >= 0 && A.x < Width && A.y >= 0 && A.y < Height)
			bitAraay.at(Width - A.x + A.y * Width) = Color;
		//else printf("ERROR point: %i, %i \n", A.x, A.y);
	}

	inline ColorPix v(Pix A) { return bitAraay.at(A.x + A.y * Width); }
};

