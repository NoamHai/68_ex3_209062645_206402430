#pragma once
#include "Vehicle.h"

class Truck;

#define CHOPPER_MAX_SPEED 170.0
#define INITIAL_ATTACK_RANGE 2.0
#define MAX_ATTACK_RANGE 20.0
#define GAIN_ATTACK_RANGE 1.0
#define DISTANCE_FROM_TRUCK_TO_STATE_TROOPER 10.0

// class for a Choper
class Chopper : public Vehicle
{
public:
	Chopper(const string& name, const Point& location);
	// set attack command
	void attack(shared_ptr<Truck> truck);
	// run a step
	virtual void go(const Model& model);
	// set the speed
	virtual void setSpeed(double speed);

private:
	virtual string getClassName() const;
	virtual void printStatusSpecific() const;
	// perform attack
	void performAttack(const Model& model);
	void increaseAttackRange();

	shared_ptr<Truck> truckToAttack;
	double attackRange = INITIAL_ATTACK_RANGE;
};
