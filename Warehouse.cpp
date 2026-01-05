#include "Warehouse.h"
#include <iostream>

using namespace std;

Warehouse::Warehouse(const string& name, const Point& location, unsigned int boxes) :
	WorldObject(name, location, boxes)
{
}

string Warehouse::getClassName() const
{
	static string className = "Warehouse";
	return className;
}

void Warehouse::printStatusSpecific() const
{
	cout << "Inventory: " << getBoxes();
}
