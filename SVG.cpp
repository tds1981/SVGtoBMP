#include "SVG.h"

void SVG::GetNum(vector<float> &R)
{
	R.clear();
	string numStr;
	auto numControl{ [](char ch) {return ch >= '0' && ch <= '9'; } };
	auto BeginNumControl{ [](char ch) {return ch == '-' || (ch >= '0' && ch <= '9') || ch == '.'; } };

	while (!BeginNumControl(tag[tagPos])) { tagPos++; };
	printf("\n GetNumber: ");
	while(tagPos < tag.length())
	{
		bool dot = true;
		if (BeginNumControl(tag[tagPos]))
		{
			
			do { 
				 if (tag[tagPos] == '.') dot = false;
				 numStr += tag[tagPos]; tagPos++;
			}
			while ( numControl(tag[tagPos]) || (dot && tag[tagPos] == '.') );
			
		    R.push_back(stof(numStr));
			printf(" %s   ", numStr.c_str() );
			numStr.clear();
		}
		if (!BeginNumControl(tag[tagPos]) && tag[tagPos] != ' ' && tag[tagPos] != '\n' && tag[tagPos] != '\r') break; //если любой символ, кроме пробела и цифры прерываем работу цикла 
		if (!BeginNumControl(tag[tagPos])) tagPos++;
	}	
}

string SVG::Open(string nFile)
{
	string str = nFile.substr(nFile.find_last_of("/\\") + 1);
	Name = str.substr(0, str.rfind("."));
	NamePath = nFile.substr(0, nFile.rfind("/"));
	if (print) printf("Name: %s, Path: %s \n", Name.c_str(), NamePath.c_str());

	ifstream f;
	f.open(nFile, ios::in);
	
	if (!f.is_open()) { printf("ERROR: File not open \n"); return string("File not open "); }
	else printf("Open File: %s \n", nFile.c_str());

	int n = 0;
	while (getline(f, tag, '>'))
	{
		//printf("\n TAG: %s ", tag.c_str());
		if (tag.find("<svg") != -1)
		{
			tagPos = tag.find("width=");
			if (tagPos != -1)
			{
				tagPos += 7;
				vector<float> f;
				GetNum(f);
				Width = round(f.at(0));
			}
			else Width = 1000;

			tagPos = tag.find("height=");
			if (tagPos != -1)
			{
				tagPos += 8;
				vector<float> f;
				GetNum(f);
				Height = round(f.at(0));
			}
			else Height = 1000;

			tagPos = tag.find("viewBox=");
			if (tagPos != -1)
			{
				tagPos += 8;
				vector<float> f;
				GetNum(f);
				int min_x = round(f.at(0));
				int min_y = round(f.at(1));
				int w = round(f.at(2));
				int h = round(f.at(3));
				sc.x = Width / (w - min_x);
				sc.y = Height / (h - min_y);
			}
			else { sc.x = 1; sc.y = 1; }

			if (print) printf("Width =  %i, Height =  %i, sc_x = %f, sc_y = %f  \n", Width, Height, sc.x, sc.y);
			bitAraay.resize(Width * Height);

		}

		if (tag.find("<path") != -1)
		{
			PathSvg pS;
			pS.Parsel(tag);

			for (auto atr = pS.d.begin(); atr < pS.d.end(); atr++)
			{
				switch (atr->cm)
				{
					case 'M':  m(atr->v, true); break;
					case 'm':  m(atr->v, false); break;
					case 'L':  L(atr->v, { 100, 150, 255 }, thick, true); break;
					case 'l':  L(atr->v, { 100, 150, 255 }, thick, false); break;
					case 'v':  command_v(atr->v, { 100, 150, 255 }, thick, false); break;
					case 'z':  L(vector<float>{M.x, M.y}, { 100, 150, 255 }, thick); tagPos++; break;
					case 'C':  C(atr->v, { 100, 150, 255 }, thick, true); break;
					case 'c':  C(atr->v, { 100, 150, 255 }, thick, false); break;
					case 'A':  A(atr->v, { 100, 150, 255 }, thick, false); break;

				}
			
			}	
		}
		tag.clear(); tagPos = 0;
	}
	f.close();
	printf(" \n ------------------ File end ----------- \n");
	return string("File end");
}

PixFloat SVG::PointOnLine(PixFloat A1, PixFloat A2, unsigned int full, unsigned int t)
{
	PixFloat R;
	R.x = ((full - t) * A1.x + t * A2.x) / full;
	R.y = ((full - t) * A1.y + t * A2.y) / full;
	return R;
}

void SVG::setThick(PixFloat &R0, PixFloat R, int thick, ColorPix Color)
{
	if (thick != 1)
	{
		Pix iR = GetPointInt(R);
		Pix iR0 = GetPointInt(R0);
		if (R0.x == R.x && R0.y != R.y) for (int i = -1 * thick / 2; i < thick; i++) set(GetPointInt({R0.x + i, R0.y }), Color);
		else if (R0.x != R.x && R0.y == R.y) for (int i = -1 * thick / 2; i < thick; i++) set(GetPointInt({R0.x, R0.y + i }), Color);
		else for (int i = -1 * thick / 2;  i < thick; i++)
				for (int j = -1 * thick / 2; j < thick; j++) set(GetPointInt({ R0.x + j, R0.y + i }), Color);
	}
	R0 = R; 
}

inline void SVG::m(vector<float> Pf, bool typeAxes)
{
	M = {Pf.at(0), Pf.at(1)}; // ѕерва€ точка контура до трансформации
	GetPointTransform(M); 
}

void SVG::L(vector<float> Pf, ColorPix Color, int thick, bool typeAxes)
{
	vector<float> Pfm;
	if (typeAxes) Pfm = Pf; // typeAxes = true - абсолютные, false - относительные
	else Pfm = RelativeToAbsolute(Pf, A0); // переход к абсолютным координатам

	auto it = Pfm.begin();
	while (it < Pfm.end())
	{
		PixFloat A1 = GetPointTransform(A0);
		PixFloat A2 = GetPointTransform({ *(it++), *(it++) });
		int CountP = static_cast<int>(ceil(sqrt(pow((A2.x - A1.x), 2) + pow((A2.y - A1.y), 2))));
		PixFloat R;
		PixFloat R0 = A1;
		for (int i = 0; i < CountP; i++)
		{
			R = PointOnLine(A1, A2, CountP, i);
			set(GetPointInt(R), Color);
			if (i) setThick(R0, R, thick, Color);
		}
	}
}

vector<float> SVG::RelativeToAbsolute(vector<float>P, PixFloat BeginPoint)
{
	vector<float>Pfm = P;
	for (auto i = Pfm.begin(); i < Pfm.end(); i += 2)
	{
		if (i == Pfm.begin()) 
		{ 
		  *i = BeginPoint.x + *i;
		  *(i + 1) = BeginPoint.y + *(i + 1);
		}
		else {
			*i = *(i - 2) + *i;
			*(i + 1) = *(i - 1) + *(i + 1);
		}
		printf(" %f %f ", *i, *(i + 1));
	}
	return Pfm;
}

void SVG::C(vector<float>Pf, ColorPix Color, int thick, bool typeAxes)
{
	printf("Length %i /n", Pf.size());
	vector<float> Pfm;
	if (typeAxes) Pfm = Pf; // typeAxes = true - абсолютные, false - относительные
	else Pfm = RelativeToAbsolute(Pf, A0); // переход к абсолютным координатам

	auto it = Pfm.begin();
	int n=0;
	while (it < Pfm.end()-1)
	{
		printf("C begin %i \n", ++n);
		PixFloat A1 = GetPointTransform(A0);
		
		PixFloat A2 = GetPointTransform({ *(it++), *(it++) });
		PixFloat A3 = GetPointTransform({ *(it++), *(it++) });
		PixFloat A4 = GetPointTransform({ *(it++), *(it++) });

		int CountP = static_cast<int>(ceil(sqrt(pow((A2.x - A1.x), 2) + pow((A2.y - A1.y), 2))));
		CountP += static_cast<int>(ceil(sqrt(pow((A3.x - A2.x), 2) + pow((A3.y - A2.y), 2))));
		CountP += static_cast<int>(ceil(sqrt(pow((A4.x - A3.x), 2) + pow((A4.y - A3.y), 2))));
		PixFloat R;
		PixFloat R0 = A1;
		for (int i = 0; i < CountP; i++)
		{
			PixFloat Q1 = PointOnLine(A1, A2, CountP, i);
			PixFloat Q2 = PointOnLine(A2, A3, CountP, i);
			PixFloat Q3 = PointOnLine(A3, A4, CountP, i);

			R = PointOnLine(PointOnLine(Q1, Q2, CountP, i), PointOnLine(Q2, Q3, CountP, i), CountP, i);

			set(GetPointInt(R), Color);
			if (i && thick>1) setThick(R0,  R, thick, Color);

		}
		if (print) printf("C %f, %f, %f, %f, %f, %f, %f, %f \n", A1.x, A1.y, A2.x, A2.y, A3.x, A3.y, A4.x, A4.y);
	}
	printf("C ------------------ END ----------- \n");
}

void SVG::A(vector<float> P, ColorPix Color, int thick, bool typeAxes)
{
	auto it = P.begin();
	PixFloat A1 = GetPointTransform(A0);
	PixFloat R = { *(it++), *(it++) };
	float  x_axis_rotation = *(it++);
	int  large_arc_flag = static_cast<int>(*(it++));
	int  sweep_flag = static_cast<int>(*(it++));
	PixFloat A2 = { *(it++), *(it++) };
	 
	long double A = (A2.x - A1.x) / (2*R.x);
	long double B = (A2.y - A1.y) / (2*R.y);
	printf("A : %f, B: %f     \n", A, B);
	const double PI = 3.141592653589793;
	long double beta1 = -atan(A / B);
	long double beta2 = asin(B / 2 * cos(beta1 + 2 * PI)); 
	printf("beta1: %f, beta2: %f     \n", beta1, beta2);

}

void SVG::command_v(vector<float> P, ColorPix Color, int thick, bool typeAxes)
{
	vector<float> newP;
	newP.push_back(0);
	newP.push_back(P.at(0));

	L(newP, { 100, 150, 255 }, thick, false);
}