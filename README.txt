Advanced Topics in Object-Oriented Programming - Spring 2025
------------------

- Student Name: Noam Hai                   
- Student ID:   209062645 
                 
- Student Name: Adi Batito                   
- Student ID:   206402430 

------------------

This project implements a simulation system using the Model-View-Controller (MVC) architectural pattern. It simulates a world containing various objects such as warehouses, vehicles (trucks and choppers), and state troopers. Users can interact with the system via commands to control object behaviors like movement, delivery, and attacks.

Project Structure:
------------------
The code is organized into several modules:

1. Controller:
   - File: Controller.h
   - Role: Handles user commands and delegates actions to the Model and View.

2. Model:
   - File: Model.h
   - Role: Maintains the state of the simulation, including all world objects, and executes logic such as vehicle movement and attacks.

3. View:
   - File: View.h
   - Role: Responsible for displaying the current state of the world. Supports zooming, panning, and customizing the display grid.

4. World Objects:
   - Base Class: WorldObject.h
   - Subclasses:
     - Warehouse (Warehouse.h): Stores boxes and is a destination for trucks.
     - Vehicle (Vehicle.h): A movable object in the world, subclassed into:
       - Chopper (Chopper.h): Can move and attack trucks.
       - Truck (Truck.h): Can transport boxes.
     - StateTrooper (StateTrooper.h): [Not fully analyzed here.]

5. Utilities:
   - File: Utilities.cpp/h
   - Role: Contains helper functions for parsing input, converting strings, etc.

6. Geometry & Movement:
   - Geometry.h / Segment.h: Likely handle geometric positioning, paths, and distances.

Core Features:
--------------
- Vehicles (Trucks and Choppers) can move to specific locations, warehouses, or directions.
- Choppers can attack trucks when in range.
- Warehouses manage and provide boxes for delivery.
- The View can display a customizable grid map.
- Simulation runs in time steps (see Time.h).