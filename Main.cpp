#include <string>
#include <vector>
#include <iostream>
#include "Model.h"
#include "Controller.h"
#include "View.h"

using namespace std;


int main(int argc, char* argv[])
{
	cout.precision(2);
	cout << std::fixed;

	string depotName;
	vector<string> truckFiles;
	for (int i = 1; i < argc; i++)
	{
		string arg(argv[i]);
		if (arg == "-t")
		{
			i++;
			while (i < argc)
			{
				arg = argv[i];
				if (arg == "-w")
				{
					i--;
					break;
				}
				truckFiles.push_back(argv[i]);
				i++;
			}
		}
		else if (arg == "-w")
		{
			if (i < argc)
			{
				i++;
				depotName = argv[i];
			}
			else
			{
				cerr << "Nothing after -o" << endl;
			}
		}
	}
	Model model(depotName, truckFiles);
	View view(&model);
	Controller controller(&model, &view);
	controller.run();
	return 0;
}
