#pragma once
#include <string>
#include "Geometry.h"

using namespace std;

#define MEASUREMENT_UNIT 100.0

// class for world object which is the base class
// for all objects in the simulation
class WorldObject
{
public:
	WorldObject(const string& name, const Point& location, unsigned int boxes);

	void setBoxes(unsigned int boxes);
	unsigned int getBoxes() const;
	void removeBoxes(unsigned int boxes);
	const Point& getLocation() const;
	virtual void printStatus() const;
	const string& getName() const;
	void setLocation(const Point&);

private:
	virtual string getClassName() const = 0;
	virtual void printStatusSpecific() const = 0;
	string name;
	Point location;
	unsigned int boxes;
};
