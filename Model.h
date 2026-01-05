#pragma once

#include <string>
#include <vector>
#include <map>
#include <memory>

using namespace std;

class Warehouse;
class Truck;
class Chopper;
class StateTrooper;
class Vehicle;
class WorldObject;
struct Point;

#define INITIAL_DEPOT_NAME "Frankfurt"
#define INITIAL_DEPOT_X 40
#define INITIAL_DEPOT_Y 10
#define INITIAL_DEPOT_BOXES 100000
#define STEP_LENGTH 1

// class for the model
class Model
{
public:
	Model(const string& depotName, const vector<string>& truckFiles);
	void status() const;
	void go();
	void stop(const vector<string>& strs);
	int getTime() const;
	void create(const vector<string>& strs);
	void destination(const vector<string>& strs);
	void position(const vector<string>& strs);
	void course(const vector<string>& strs);
	void attack(const vector<string>& strs);
	void fillAllWorldObjects(vector <shared_ptr<WorldObject>>& worldObjects) const;
	void fillAllWarehouses(vector <shared_ptr<Warehouse>>& worldObjects) const;
	bool hasStateTrooperInRange(const Point& location, double range) const;
	shared_ptr<Warehouse> getWarehouse(const string& name) const;

private:
	void readDepot(const string& depotName);
	void readTruckFiles(const vector<string>& truckFiles);
	bool hasVehicle(const string& name) const;
	bool hasWarehouse(const string& name) const;
	bool hasStateTrooper(const string& name) const;
	bool hasChopper(const string& name) const;
	bool hasTruck(const string& name) const;
	shared_ptr<StateTrooper> getStateTrooper(const string& name) const;
	shared_ptr<Chopper> getChopper(const string& name) const;
	shared_ptr<Truck> getTruck(const string& name) const;
	shared_ptr<Vehicle> getVehicle(const string& name) const;

	// maps for all kinds of objects in the "world"
	map<string, shared_ptr<Warehouse>> warehouses;
	map<string, shared_ptr<Truck>> trucks;
	map<string, shared_ptr<Chopper>> choppers;
	map<string, shared_ptr<StateTrooper>> stateTroopers;
	// the current "time"
	int time = 0;
};
