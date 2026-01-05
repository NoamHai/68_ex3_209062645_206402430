#pragma once

#include "Geometry.h"

class Model;

#define DEFAULT_MAP_SIZE 25
#define MIN_MAP_SIZE 6
#define MAX_MAP_SIZE 30
#define DEFAULT_ZOOM 2.0
#define ORIGIN_X -10
#define ORIGIN_Y -10
#define ZOOM_FACTOR 3
#define CHARACTERS_PER_CELL 2

// class for the view
class View
{
public:
	View(Model* model);
	// methods for the commands
	void setDefault();
	void setSize(int size);
	void setZoom(double zoom);
	void setPan(double x, double y);
	void show() const;

private:
	Model* _model_ptr;
	int size = DEFAULT_MAP_SIZE;
	double zoom = DEFAULT_ZOOM;
	Point origin = { ORIGIN_X , ORIGIN_Y };
};
