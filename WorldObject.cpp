#include "WorldObject.h"
#include <iostream>

using namespace std;

WorldObject::WorldObject(const string& _name, const Point& _location, unsigned int _boxes) :
	name(_name), location(_location), boxes(_boxes)
{
}

void WorldObject::setBoxes(unsigned int boxes)
{
	this->boxes = boxes;
}

void WorldObject::removeBoxes(unsigned int boxes)
{
	this->boxes -= boxes;
}

const Point& WorldObject::getLocation() const
{
	return location;
}

void WorldObject::setLocation(const Point& location)
{
	this->location = location;
}

void WorldObject::printStatus() const
{
	string className = getClassName();

	cout << className << " " << name << " at position (" << location.x;
	cout << ", " << location.y << "), ";
	printStatusSpecific();
	cout << endl;
}

unsigned int WorldObject::getBoxes() const
{
	return boxes;
}

const string& WorldObject::getName() const
{
	return name;
}
