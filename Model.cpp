#include <fstream>
#include "Model.h"
#include "Exception.h"
#include "Utilities.h"
#include "Geometry.h"
#include "Warehouse.h"
#include "Truck.h"
#include "Segment.h"
#include "StateTrooper.h"
#include "Chopper.h"

Model::Model(const string& depotName, const vector<string>& truckFiles)
{
	warehouses[INITIAL_DEPOT_NAME] = make_shared<Warehouse>(INITIAL_DEPOT_NAME, Point(INITIAL_DEPOT_X, INITIAL_DEPOT_Y), INITIAL_DEPOT_BOXES);
	readDepot(depotName);
	readTruckFiles(truckFiles);
}

// read the depot file
void Model::readDepot(const string& depotName)
{
	ifstream fs(depotName);
	if (!fs)
	{
		throw Exception("ERROR opening/reading the specified file.");
	}
	string str;
	while (fs)
	{
		getline(fs, str);
		if (!fs)
		{
			break;
		}
		vector<string> strs;
		Utilities::split(str, strs, ',');
		if (strs.size() != 4)
		{
			throw Exception("ERROR bad line in the depot file.");
		}
		for (auto iter = strs.begin(); iter != strs.end(); iter++)
		{
			Utilities::strip(*iter);
		}
		string depotName = strs[0];
		int boxes;
		Utilities::stringToInt(strs[3], boxes);
		// remove ( from strs[1]
		if (strs[1][0] == '(')
		{
			strs[1] = strs[1].substr(1);
		}
		// remove ) from strs[2]
		if (strs[2][strs[2].size() - 1] == ')')
		{
			strs[2] = strs[2].substr(0, strs[2].size() - 1);
		}
		Point point;
		Utilities::stringToDouble(strs[1], point.x);
		Utilities::stringToDouble(strs[2], point.y);
		warehouses[depotName] = make_shared<Warehouse>(depotName, point, boxes);
	}
	fs.close();
}

// read the truck files
void Model::readTruckFiles(const vector<string>& truckFiles)
{
	for (auto fileName : truckFiles)
	{
		ifstream fs(fileName);
		if (!fs)
		{
			throw Exception("ERROR opening/reading the specified file.");
		}
		vector<string> strs;
		Utilities::split(fileName, strs, '.');
		if (strs.size() != 2)
		{
			throw Exception("ERROR bad truck file name.");
		}
		string truckName = strs[0];
		shared_ptr<Truck> truck = make_shared<Truck>(truckName, Point(), 0);
		trucks[truckName] = truck;
		string str;
		getline(fs, str);
		Utilities::split(str, strs, ',');
		if (strs.size() != 2)
		{
			throw Exception("ERROR bad line in the depot file.");
		}
		for (auto iter = strs.begin(); iter != strs.end(); iter++)
		{
			Utilities::strip(*iter);
		}
		string warehouseName = strs[0];
		shared_ptr<Warehouse> warehouse = getWarehouse(warehouseName);
		if (warehouse != nullptr)
		{
			truck->setLocation(warehouse->getLocation());
		}
		else
		{
			throw Exception("ERROR warehouse not found.");
		}
		Time ariveTime;
		Time leaveTime;
		leaveTime.read(strs[1]);
		truck->add(make_shared<Segment>(warehouseName, leaveTime));
		unsigned int boxes = 0;
		while (fs)
		{
			getline(fs, str);
			if (!fs)
			{
				break;
			}
			Utilities::split(str, strs, ',');
			if (strs.size() != 4)
			{
				throw Exception("ERROR bad line in the depot file.");
			}
			for (auto iter = strs.begin(); iter != strs.end(); iter++)
			{
				Utilities::strip(*iter);
			}
			warehouseName = strs[0];
			int segmentBoxes;
			Utilities::stringToInt(strs[2], segmentBoxes);
			boxes += segmentBoxes;
			ariveTime.read(strs[1]);
			leaveTime.read(strs[3]);
			truck->add(make_shared<Segment>(warehouseName, ariveTime, leaveTime, segmentBoxes));
		}
		truck->setBoxes(boxes);
		// take the boxes from the warehouse
		warehouse->removeBoxes(boxes);
		fs.close();
	}
}

bool Model::hasVehicle(const string& name) const
{
	if (trucks.find(name) != trucks.end())
	{
		return true;
	}
	if (choppers.find(name) != choppers.end())
	{
		return true;
	}
	if (stateTroopers.find(name) != stateTroopers.end())
	{
		return true;
	}
	return false;
}

bool Model::hasWarehouse(const string& name) const
{
	return (warehouses.find(name) != warehouses.end());
}

bool Model::hasStateTrooper(const string& name) const
{
	return (stateTroopers.find(name) != stateTroopers.end());
}

bool Model::hasChopper(const string& name) const
{
	return (choppers.find(name) != choppers.end());
}

bool Model::hasTruck(const string& name) const
{
	return (trucks.find(name) != trucks.end());
}

shared_ptr<Warehouse> Model::getWarehouse(const string& name) const
{
	if (!hasWarehouse(name))
	{
		return nullptr;
	}
	return warehouses.at(name);
}

shared_ptr<Vehicle> Model::getVehicle(const string& name) const
{
	if (hasStateTrooper(name))
	{
		return getStateTrooper(name);
	}
	if (hasChopper(name))
	{
		return getChopper(name);
	}
	if (hasTruck(name))
	{
		return getTruck(name);
	}
	return nullptr;
}

void Model::create(const vector<string>& strs)
{
	static const string stateTrooperType = "State_trooper"; //police
	static const string chopperType = "Chopper"; //motor cycle
	const string& name = strs[1];
	if (hasVehicle(name))
	{
		throw Exception("ERROR vehicle doesn't exist.");
	}
	const string& type = strs[2];
	if (type == stateTrooperType)
	{
		if (strs.size() != 4)
		{
			throw Exception("ERROR bad number of arguments.");
		}
		const string& warehouseName = strs[3];
		shared_ptr<Warehouse> warehouse = getWarehouse(warehouseName);
		if (warehouse == nullptr)
		{
			throw Exception("ERROR no such warehouse.");
		}
		shared_ptr<StateTrooper> stateTrooper = make_shared<StateTrooper>(name, warehouse->getLocation());
		stateTroopers[name] = stateTrooper;
		stateTrooper->setStartWarehouse(warehouse);
		vector <shared_ptr<Warehouse>> warehouses;
		fillAllWarehouses(warehouses);
		stateTrooper->setWarehouses(warehouses);
	}
	else if (type == chopperType)
	{
		string location = strs[3];
		if (strs.size() == 5)
		{
			// this is for the case that there is a space after the comma
			location += strs[4];
		}
		vector<string> locationStrs;
		Utilities::split(location, locationStrs, ',');
		if (locationStrs.size() != 2)
		{
			throw Exception("ERROR bad command format.");
		}
		// remove ( from locationStrs[0]
		if (locationStrs[0][0] == '(')
		{
			locationStrs[0] = locationStrs[0].substr(1);
		}
		// remove ) from locationStrs[1]
		if (locationStrs[1][locationStrs[1].size() - 1] == ')')
		{
			locationStrs[1] = locationStrs[1].substr(0, locationStrs[1].size() - 1);
		}
		Point point;
		Utilities::stringToDouble(locationStrs[0], point.x);
		Utilities::stringToDouble(locationStrs[1], point.y);
		choppers[name] = make_shared<Chopper>(name, point);
	}
	else
	{
		throw Exception("ERROR bad type.");
	}
}

void Model::status() const
{
	for(auto element : warehouses)
	{
		element.second->printStatus();
	}
	for (auto element : trucks)
	{
		element.second->printStatus();
	}
	for (auto element : choppers)
	{
		element.second->printStatus();
	}
	for (auto element : stateTroopers)
	{
		element.second->printStatus();
	}
}

// run a step
void Model::go()
{
	for (auto element : trucks)
	{
		element.second->go(*this);
	}
	for (auto element : choppers)
	{
		element.second->go(*this);
	}
	for (auto element : stateTroopers)
	{
		element.second->go(*this);
	}
	time++;
}

void Model::stop(const vector<string>& strs)
{
	shared_ptr<Vehicle> vehicle = getVehicle(strs[1]);
	if (vehicle == nullptr)
	{
		throw Exception("ERROR vehicle doesn't exist.");
	}
	vehicle->stop();
}

void Model::destination(const vector<string>& strs)
{
	const string& name = strs[0];
	const string& destination = strs[2];
	shared_ptr<StateTrooper> stateTrooper = getStateTrooper(name);
	if (stateTrooper == nullptr)
	{
		throw Exception("ERROR no such StateTrooper.");
	}
	shared_ptr<Warehouse> warehouse = getWarehouse(destination);
	if (warehouse == nullptr)
	{
		throw Exception("ERROR no such warehouse.");
	}
	stateTrooper->setDestination(warehouse);
}

int Model::getTime() const
{
	return time;
}

void Model::position(const vector<string>& strs)
{
	const string& name = strs[0];
	shared_ptr<Vehicle> vehicle = getVehicle(name);
	if (vehicle == nullptr)
	{
		throw Exception("ERROR bad vehicle.");
	}
	string location = strs[2];
	if (strs.size() == 4)
	{
		// this is for the case that there is a space after the comma
		location += strs[3];
	}
	vector<string> locationStrs;
	Utilities::split(location, locationStrs, ',');
	if (locationStrs.size() != 2)
	{
		throw Exception("ERROR bad format.");
	}
	// remove ( from locationStrs[0]
	if (locationStrs[0][0] == '(')
	{
		locationStrs[0] = locationStrs[0].substr(1);
	}
	// remove ) from locationStrs[1]
	if (locationStrs[1][locationStrs[1].size() - 1] == ')')
	{
		locationStrs[1] = locationStrs[1].substr(0, locationStrs[1].size() - 1);
	}
	Point point;
	Utilities::stringToDouble(locationStrs[0], point.x);
	Utilities::stringToDouble(locationStrs[1], point.y);
	vehicle->setMoveTo(point);
}

bool Model::hasStateTrooperInRange(const Point& location, double range) const
{
	for (auto element : stateTroopers)
	{
		if (element.second->getLocation().distanceTo(location) <= range)
		{
			return true;
		}
	}
	return false;
}

void Model::attack(const vector<string>& strs)
{
	shared_ptr<Chopper> chopper = getChopper(strs[0]);
	if (chopper == nullptr)
	{
		throw Exception("ERROR bad chopper.");
	}
	shared_ptr<Truck> truck = getTruck(strs[2]);
	if (truck == nullptr)
	{
		throw Exception("ERROR bad truck.");
	}
	chopper->attack(truck);
}

void Model::course(const vector<string>& strs)
{
	const string& name = strs[0];
	shared_ptr<Vehicle> vehicle = getVehicle(name);
	if (vehicle == nullptr)
	{
		throw Exception("ERROR bad vehicle.");
	}
	shared_ptr<Chopper> chopper = getChopper(name);
	double direction;
	Utilities::stringToDouble(strs[2], direction);
	if (chopper != nullptr)
	{
		if (strs.size() == 4)
		{
			double speed;
			Utilities::stringToDouble(strs[3], speed);
			chopper->setSpeed(speed);
		}
		else
		{
			throw Exception("ERROR bad number of arguments.");
		}
	}
	vehicle->setDirection(direction);
}

shared_ptr<StateTrooper> Model::getStateTrooper(const string& name) const
{
	if (!hasStateTrooper(name))
	{
		return nullptr;
	}
	return stateTroopers.at(name);
}

shared_ptr<Chopper> Model::getChopper(const string& name) const
{
	if (!hasChopper(name))
	{
		return nullptr;
	}
	return choppers.at(name);
}

shared_ptr<Truck> Model::getTruck(const string& name) const
{
	if (!hasTruck(name))
	{
		return nullptr;
	}
	return trucks.at(name);
}

void Model::fillAllWarehouses(vector <shared_ptr<Warehouse>>& warehouses) const
{
	for (auto element : this->warehouses)
	{
		warehouses.push_back(element.second);
	}
}

void Model::fillAllWorldObjects(vector <shared_ptr<WorldObject>>& worldObjects) const
{
	for (auto element : warehouses)
	{
		worldObjects.push_back(element.second);
	}
	for (auto element : trucks)
	{
		worldObjects.push_back(element.second);
	}
	for (auto element : choppers)
	{
		worldObjects.push_back(element.second);
	}
	for (auto element : stateTroopers)
	{
		worldObjects.push_back(element.second);
	}
}
