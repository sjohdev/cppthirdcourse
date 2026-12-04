#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <typeinfo>

using namespace std;

// Base interface that might be inherited by multiple paths
class Identifiable {
protected:
    string uniqueID;    
public:
    Identifiable(const string& id) : uniqueID(id) {
        cout << "Identifiable created: " << uniqueID << endl;
    }    
    virtual ~Identifiable() {
        cout << "Identifiable destroyed: " << uniqueID << endl;
    }    
    virtual string getID() const { return uniqueID; }
    virtual void displayIdentity() const {
        cout << "Baze ID: " << uniqueID << endl;
    }
};

// Multiple inheritance with virtual inheritance to avoid diamond problem
class NetworkIdentifiable : public virtual Identifiable {
protected:
    string networkAddress;    
public:
    NetworkIdentifiable(const string& id, const string& addr) 
        : Identifiable(id), networkAddress(addr) {
        cout << "Network identity established: " << networkAddress << endl;
    }    
    virtual ~NetworkIdentifiable() {
        cout << "Network identity cleared: " << networkAddress << endl;
    }    
    virtual string getNetworkAddress() const { return networkAddress; }    
    void displayIdentity() const override {
        Identifiable::displayIdentity();
        cout << "Network Address: " << networkAddress << endl;
    }
};

class SecureIdentifiable : public virtual Identifiable {
protected:
    string securityToken;    
public:
    SecureIdentifiable(const string& id, const string& token) 
        : Identifiable(id), securityToken(token) {
        cout << "Security identity established: " << token.substr(0, 8) << "..." << endl;
    }    
    virtual ~SecureIdentifiable() {
        cout << "Security identity cleared" << endl;
    }    
    virtual string getSecurityToken() const { return securityToken; }
    virtual bool validateSecurity() const { return !securityToken.empty(); }    
    void displayIdentity() const override {
        Identifiable::displayIdentity();
        cout << "Security Token: " << securityToken.substr(0, 8) << "..." << endl;
    }
};

// Diamond inheritance resolved with virtual inheritance
class SecureNetworkDevice : public NetworkIdentifiable, public SecureIdentifiable {
private:
    string deviceName;
    bool secureConnectionActive;    
public:
    // Must explicitly call virtual base constructor
    SecureNetworkDevice(const string& id, const string& name, 
                       const string& addr, const string& token)
        : Identifiable(id), // Virtual base constructor
          NetworkIdentifiable(id, addr),
          SecureIdentifiable(id, token),
          deviceName(name), secureConnectionActive(false) {
        cout << "Secure Network Device created: " << deviceName << endl;
    }    
    ~SecureNetworkDevice() {
        cout << "Secure Network Device destroyed: " << deviceName << endl;
    }    
    void displayIdentity() const override {
        cout << "\n--- Secure Network Device Identity ---" << endl;
        cout << "Device Name: " << deviceName << endl;
        Identifiable::displayIdentity();
        cout << "Network Address: " << getNetworkAddress() << endl;
        cout << "Security Status: " << (validateSecurity() ? "VALID" : "INVALID") << endl;
        cout << "Secure Connection: " << (secureConnectionActive ? "ACTIVE" : "INACTIVE") << endl;
    }    
    void establishSecureConnection() {
        if (validateSecurity()) {
            secureConnectionActive = true;
            cout << "🔐 Secure connection established for " << deviceName << endl;
            cout << "Network: " << getNetworkAddress() << endl;
            cout << "Security validated ✓" << endl;
        } else {
            cout << "❌ Secure connection failed - invalid security token" << endl;
        }
    }    
    void terminateConnection() {
        secureConnectionActive = false;
        cout << "🔐 Secure connection terminated for " << deviceName << endl;
    }    
    bool isSecurelyConnected() const {
        return secureConnectionActive && validateSecurity();
    }    
    string getDeviceName() const { return deviceName; }
};

// Demonstration function for virtual inheritance concepts
void demonstrateVirtualInheritance() {
    cout << "\n🔹 Virtual Inheritance Demonstration 🔹" << endl;
    cout << "Resolving diamond problem with virtual inheritance" << endl;    
    // Create secure network device
    SecureNetworkDevice device("DEV001", "Enterprise Router", 
                              "192.168.1.1", "SecureToken123456");    
    cout << "\n--- Testing polymorphic access ---" << endl;    
    // Access through different base class pointers
    Identifiable* identPtr = &device;
    NetworkIdentifiable* networkPtr = &device;
    SecureIdentifiable* securePtr = &device;    
    cout << "\nAccessing through Identifiable pointer:" << endl;
    cout << "ID: " << identPtr->getID() << endl;    
    cout << "\nAccessing through NetworkIdentifiable pointer:" << endl;
    cout << "Network Address: " << networkPtr->getNetworkAddress() << endl;    
    cout << "\nAccessing through SecureIdentifiable pointer:" << endl;
    cout << "Security Valid: " << (securePtr->validateSecurity() ? "Yes" : "No") << endl;    
    cout << "\n--- Testing virtual function dispatch ---" << endl;
    identPtr->displayIdentity();    // Should call most derived version    
    cout << "\n--- Testing secure connection ---" << endl;
    device.establishSecureConnection();
    cout << "Connection Status: " << (device.isSecurelyConnected() ? "Secure" : "Insecure") << endl;    
    device.terminateConnection();
}

int main() {
    demonstrateVirtualInheritance();
    return 0;
}

