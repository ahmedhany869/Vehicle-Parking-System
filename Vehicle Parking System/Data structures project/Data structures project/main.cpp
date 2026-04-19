#include <iostream>
#include "Header.h"                  // Link definitions
using namespace std;

int main() {
    // Initialize parking lot with 2 Car slots, 1 Truck slot, and 2 Motorcycle slots
    ParkingLot lot(2, 1, 2);

    // Instantiate vehicles using polymorphism (Vehicle pointers to Derived objects)
    Vehicle* v1 = new Car("C123", "Toyota", "Corolla");
    Vehicle* v2 = new Truck("T456", "Ford", "F150");
    Vehicle* v3 = new Motorcycle("M789", "Kawasaki", "H2R");
    Vehicle* v4 = new Car("C999", "BMW", "M8");
    Vehicle* v5 = new Car("C123", "Honda", "Civic");         // Duplicate plate for testing
    Vehicle* v6 = new Car("B120", "Porsche", "911 GT3RS");   // Used to test full slot capacity

    // Create a database of vehicles to allow the lot to find objects by plate string
    Vehicle* vehicles[6] = { v1, v2, v3, v4, v5, v6 };

    // Attempt to queue vehicles for entry
    lot.enter(v1);
    lot.enter(v2);
    lot.enter(v3);
    lot.enter(v4);
    lot.enter(v5); // Should fail/warn because C123 already exists
    lot.enter(v6);

    // Process the entry queue (one by one)
    lot.processEntry(vehicles, 6);
    lot.processEntry(vehicles, 6);
    lot.processEntry(vehicles, 6);
    lot.processEntry(vehicles, 6);
    lot.processEntry(vehicles, 6);
    lot.processEntry(vehicles, 6);

    // Show initial state
    lot.display();

    // Test exit logic
    lot.exit("C123");
    lot.display();

    // Test re-entry after a slot is freed
    lot.enter(v6);
    lot.processEntry(vehicles, 6);

    // Test error case: trying to exit a vehicle not in the lot
    lot.exit("X000");
    lot.display();

    // Clean up dynamic memory to avoid leaks
    delete v1;
    delete v2;
    delete v3;
    delete v4;
    delete v5;
    delete v6;

    return 0;
}