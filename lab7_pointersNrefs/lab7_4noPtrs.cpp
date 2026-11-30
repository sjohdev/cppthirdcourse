#include <iostream>
#include <vector>
#include <memory>
#include <string>
/*
    Key Points
    - References are aliases that cannot be null or reassigned, 
    making them safer for parameter passing

    - Pointers provide flexibility for dynamic allocation and reassignment but 
    require careful null checking

    - Always initialize pointers to nullptr or a valid address to prevent 
    undefined behavior

    - Use const references for read-only access to avoid unnecessary copying

    - Implement RAII (Resource Acquisition Is Initialization) patterns for 
    automatic cleanup


    Common Mistakes to Avoid
    - Dereferencing null pointers without safety checks

    - Forgetting to delete dynamically allocated memory, 
    causing memory leaks

    - Attempting to reassign references (which actually modifies the original variable)

    - Using uninitialized pointers that contain garbage values

    - Not setting pointers to nullptr after deletion, creating dangling pointers
*/

using namespace std;
struct SensorData {
    string sensorId;
    double reading;
    int batteryLevel;
};
class DataManager {
private:
    vector<SensorData> sensors;   
    
    // Find sensor by ID using safe pointer handling
    // Modded: added to private encapsulation for restricted access
    SensorData* findSensor(const string& id) {
        // Modded: replaced pointers with references. Maybe replace return type later
        for (SensorData& sensor : sensors) {
            if (sensor.sensorId == id) {
                return &sensor;
            }
        }
        return nullptr;  // Not found
    }
public:
    // Modded: added constructor to pre-initialize vector:
    DataManager() { 
        // Pre-allocate heap-memory for vector
        sensors.reserve(20);
    }
    
    // Modded: New function to fetch a data reading:
    // Update sensor reading with reference for efficiency
    double getSensorReading(const string& id) {
        SensorData* sensor = findSensor(id);
        if (sensor != nullptr) {
            return sensor->reading;
        }
        cout << "Sensor " << id << " not found" << endl;
        return false;
    }

    // Add sensor with safety checks
    bool addSensor(const string& id, double reading, int battery) {
        if (id.empty() || battery < 0 || battery > 100) {
            cout << "Invalid sensor data provided" << endl;
            return false;
        }        
        // Modded: use reference instead of pointer:
        sensors.push_back(SensorData{id, reading, battery});
        cout << "Added sensor: " << id << endl;
        return true;
    }      
    // Update sensor reading with reference for efficiency
    bool updateSensorReading(const string& id, const double newReading) {
        SensorData* sensor = findSensor(id);
        if (sensor != nullptr) {
            sensor->reading = newReading;
            cout << "Updated " << id << " reading to " << newReading << endl;
            return true;
        }
        cout << "Sensor " << id << " not found" << endl;
        return false;
    }
    // Display all sensors using const references for read-only access
    void displayAllSensors() const {
        cout << "\n=== All Sensors ===" << endl;
        for (const SensorData& sensor : sensors) {
            cout << "ID: " << sensor.sensorId 
                 << " | Reading: " << sensor.reading 
                 << " | Battery: " << sensor.batteryLevel << "%" << endl;
        }
    }    
    // Destructor ensures no memory leaks
    ~DataManager() {
        cout << "Cleaning up DataManager..." << endl;
        sensors.clear();
    }
};
int main() {
    DataManager manager;    
    // Add sensors to the system
    manager.addSensor("TEMP001", 23.5, 85);
    manager.addSensor("HUM001", 60.2, 92);
    manager.addSensor("", 15.0, 50);  // Invalid - empty ID
    manager.addSensor("PRESS001", 1013.25, 105);  // Invalid - battery > 100    
    manager.displayAllSensors();    
    // Update sensor readings
    manager.updateSensorReading("TEMP001", 24.8);
    manager.updateSensorReading("NONEXISTENT", 0.0);  // Should handle gracefully    
    manager.displayAllSensors();    
    // Demonstrate safe pointer usage
    string sensorId = "TEMP001";
    cout << "\n" << sensorId << " sensor reading: " << manager.getSensorReading(sensorId) 
        << "°C" << endl;
        
    return 0;  // Destructor automatically cleans up memory
}

