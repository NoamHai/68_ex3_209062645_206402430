#include "View.h"
#include "Exception.h"
#include "Model.h"
#include "WorldObject.h"
#include <vector>

using namespace std;

View::View(Model* model) :
	_model_ptr(model)
{
}

void View::setDefault()
{
	size = DEFAULT_MAP_SIZE;
}

void View::setSize(int size)
{
	if (size < MIN_MAP_SIZE)
	{
		throw Exception("ERROR: New map size is too small.");
	}
	if (size > MAX_MAP_SIZE)
	{
		throw Exception("ERROR: New map size is too big.");
	}
	this->size = size;
}

void View::setZoom(double zoom)
{
	if (zoom <= 0)
	{
		throw Exception("ERROR: New map scale must be positive.");
	}
	this->zoom = zoom;
}

void View::setPan(double x, double y)
{
	origin = Point(x, y);
}

void View::show() const
{
	int start = int(zoom * (size - 1) + origin.y);
	// create the matrix of strings for printing
	vector<vector<string>> matrix(size, vector<string>(size, ". "));
	vector <shared_ptr<WorldObject>> worldObjects;
	_model_ptr->fillAllWorldObjects(worldObjects);
	// update the matrix for each world object according to its location
	for (auto element : worldObjects)
	{
		const Point& location = element->getLocation();
		Point newLocation = Point((location.x - origin.x) / zoom, size - (location.y - origin.y) / zoom - 1);
		if ((newLocation.x >= 0) && (newLocation.x < size) &&
			(newLocation.y >= 0) && (newLocation.y < size))
		{
			matrix[int(newLocation.y)][int(newLocation.x)] = element->getName().substr(0, CHARACTERS_PER_CELL);
		}
	}
	// print the header
	cout << "Display size: " << size << ", scale: " << zoom << ", origin: (" << origin.x << ", " << origin.y << ")" << endl;
	// print the matrix and the begining of each line
	for (int i = 0; i < size; i++)
	{
		if (i % ZOOM_FACTOR == 0)
		{
			cout << setw(4) << start << " ";
			start -= int(zoom * ZOOM_FACTOR);
		}
		else
		{
			cout << "     ";
		}
		for (int j = 0; j < size; j++)
		{
			cout << matrix[i][j];
		}
		cout << endl;
	}

	// print the last line
	start = int(origin.x);
	cout << "   ";
	for (int i = 0; i < size; i++)
	{
		if (i % ZOOM_FACTOR == 0)
		{
			cout << setw(3) << start;
			start += int(zoom * ZOOM_FACTOR);
			for (int j = 0; j < ZOOM_FACTOR; j++)
			{
				cout << " ";
			}
		}
	}
	cout << endl;
}
