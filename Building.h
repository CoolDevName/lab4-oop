#pragma once
#include <string>
using namespace std;

class Building {
public:
	string type;
	int x, y;
	Building(string t, int x, int y): type(t), x(x), y(y) {}
};