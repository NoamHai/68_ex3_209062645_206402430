#pragma once

#include "WorldObject.h"
#include <memory>

class Warehouse;
class Model;

// enum for the state of a vehicle
enum class VehicleState
{
	Stopped,
	Parked,
	OffRoad,
	MovingToLocation,
	MovingToWarehouse,
	MovingToDirection
};

// class for a vehicle
class Vehicle : public WorldObject
{
public:
	Vehicle(const string& name, const Point& location, unsigned int boxes);
	VehicleState getState() const;
	void setState(VehicleState state);
	virtual void setDestination(shared_ptr<Warehouse> warehouse);
	virtual void setSpeed(double speed);
	double getSpeed() const;
	void setDirection(double direction);
	virtual void stop();
	void setMoveTo(const Point& location);
	virtual void go(const Model& model) = 0;

protected:
	virtual void printStatusSpecific() const;
	void goToLocation();
	void goToDirection();
	void printSpeed() const;
	void setWarehouse(shared_ptr<Warehouse> warehouse);
	shared_ptr<Warehouse> getWarehouse() const;

private:
	VehicleState state = VehicleState::Stopped;
	double speed = 0; // in km/h
	double direction = 0; // in degrees
	Point moveToLocation; // location to move to
	shared_ptr<Warehouse> warehouse; // warehouse to move to
};
