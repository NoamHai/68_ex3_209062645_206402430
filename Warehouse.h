#pragma once

#include "WorldObject.h"

// class for warehouse
class Warehouse : public WorldObject
{
public:
	Warehouse(const string& name, const Point& location, unsigned int boxes);

private:
	virtual string getClassName() const;
	virtual void printStatusSpecific() const;
};
