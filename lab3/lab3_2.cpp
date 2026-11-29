#include <iostream>
#include <string>
#include <memory>
class DatabaseConnection {
private:
    std::string connectionString;
    std::string databaseName;
    bool isConnected;
    int connectionId;
    static int nextId;    
    // Simulate connection establishment
    bool establishConnection() {
        std::cout << "Establishing connection to " << databaseName << "..." << std::endl;
        // Simulate connection logic
        isConnected = true;
        return true;
    }    
    // Simulate connection cleanup
    void closeConnection() {
        if (isConnected) {
            std::cout << "Closing database connection [ID: " << connectionId << "]" << std::endl;
            isConnected = false;
        }
    }
public:
    // Default constructor
    DatabaseConnection() : connectionString("localhost:5432"), databaseName("default_db"), 
                          isConnected(false), connectionId(++nextId) {
        std::cout << "Creating default database connection [ID: " << connectionId << "]" << std::endl;
        establishConnection();
    }    
    // Parameterized constructor
    DatabaseConnection(const std::string& connStr, const std::string& dbName) 
        : connectionString(connStr), databaseName(dbName), isConnected(false), connectionId(++nextId) {
        std::cout << "Creating database connection [ID: " << connectionId << "] to " << databaseName << std::endl;
        establishConnection();
    }    
    // Copy constructor (creates new connection)
    DatabaseConnection(const DatabaseConnection& other) 
        : connectionString(other.connectionString), databaseName(other.databaseName + "_copy"), 
          isConnected(false), connectionId(++nextId) {
        std::cout << "Creating copied database connection [ID: " << connectionId 
                  << "] based on connection " << other.connectionId << std::endl;
        establishConnection();
    }    
    // Destructor
    ~DatabaseConnection() {
        std::cout << "Destroying database connection [ID: " << connectionId << "]" << std::endl;
        closeConnection();
    }    
    // Member functions
    void executeQuery(const std::string& query) {
        if (isConnected) {
            std::cout << "Executing on " << databaseName << ": " << query << std::endl;
        } else {
            std::cout << "Cannot execute - connection not established" << std::endl;
        }
    }    
    bool getConnectionStatus() const {
        return isConnected;
    }    
    int getId() const {
        return connectionId;
    }
};
// Initialize static member
int DatabaseConnection::nextId = 0;
// Complete the main function
int main() {
    std::cout << "=== Database Connection Manager ===" << std::endl;    
    // Your code here: Create different types of database connections
    // Test all three constructor types and demonstrate their usage  
    
    // 1. Create database connections using all three constructor types
    DatabaseConnection dbconn1; // default constructor
    DatabaseConnection dbconn2("My connection string", "My second Database"); // parameterized constructor
    DatabaseConnection dbconn3(dbconn1); // copy constructor style #1
    DatabaseConnection dbconn4 = dbconn1; // copy constructor style #2
    
    // 2. Execute some sample queries to demonstrate functionality
    if (dbconn1.getConnectionStatus() == true) {
        std::cout<<"Connection with ID = "<< dbconn1.getId() << " is active. "<<std::endl;
        std::cout<<"Sending Query 'My first query': "<<std::endl;
        dbconn1.executeQuery("My first query");
    }
    else { 
        std::cout<<"Connection with ID = "<< dbconn1.getId() << " is NOT active. "<<std::endl; 
    }
    // 3. Use scoped blocks to trigger destructors and observe cleanup
    {
        DatabaseConnection dbconn5 = dbconn2; // copy constructor style #2
    }
    std::cout<<"Testing that original connection (connection 2) still works: "<<std::endl;
    dbconn2.executeQuery("My second query");
    //std::cout<<"What happens if I try to query destroued connection? (connection 5): "<<std::endl;
    //dbconn5.executeQuery("My third query"); // compilation error!
     
    std::cout<<"Line before return 0!"<<std::endl;
    return 0;
}
