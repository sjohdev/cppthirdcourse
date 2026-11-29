#include <iostream>
#include <string>
#include <vector>
#include <regex>
#include <algorithm>

/*
Complete the implementation by adding:
    x Privacy control methods (setPrivacyStatus, togglePrivacy)
    x Friend management methods (addFriend, removeFriend, with validation)
    - A friend class PlatformModerator that can access private information for moderation
    - A friend function technicalSupport for customer service access
    x Test all validation and access control features.
    
Key Points
    Data Protection: Private members prevent unauthorized access and maintain data integrity
    Validation Logic: Setters should enforce business rules and prevent invalid data states
    Controlled Access: Getters can implement different access levels based on user permissions
    Friend Relationships: Should be used sparingly and only for legitimate business requirements
    
    Common Mistakes to Avoid
    Making data members public just for convenience, breaking encapsulation
    Creating getters and setters for every private member without considering if they're needed
    Not implementing validation in setter methods, allowing invalid data
    Overusing friend relationships, which can weaken encapsulation benefits
*/

class UserProfile {
private:
    std::string username;
    std::string email;
    std::string passwordHash;
    std::string fullName;
    int age;
    std::vector<std::string> friends;
    bool isPrivateProfile;
    bool isVerified;
    std::string phoneNumber;
    // Private validation helpers
    bool isValidEmail(const std::string& email) const {
        std::regex emailPattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
        return std::regex_match(email, emailPattern);
    }    
    bool isValidUsername(const std::string& username) const {
        return username.length() >= 3 && username.length() <= 20;
    }
public:
    // Constructor with comprehensive validation
    UserProfile(const std::string& user, const std::string& mail, const std::string& name) 
        : isPrivateProfile(true), isVerified(false), age(0) {        
        if (!setUsername(user)) {
            throw std::invalid_argument("Invalid username");
        }
        if (!setEmail(mail)) {
            throw std::invalid_argument("Invalid email address");
        }
        if (!setFullName(name)) {
            throw std::invalid_argument("Invalid full name");
        }
    }    
    // Getters for public information
    std::string getUsername() const { return username; }
    std::string getEmail() const { return email; }
    std::string getDisplayName() const { 
        return isPrivateProfile ? username : fullName; 
    }
    bool isProfilePrivate() const { return isPrivateProfile; }
    bool isUserVerified() const { return isVerified; }
    int getFriendCount() const { return friends.size(); }    
    // Secured setters with validation
    void setPrivacyStatus(bool isPrivate) {
        isPrivateProfile = isPrivate;
    }
    void togglePrivacy() {
        isPrivateProfile = !isPrivateProfile;
    }
    bool addFriend(const std::string& friendName) {
        if (isValidUsername(friendName)) {
            // Check if friendName is already in the friends vector:
            auto iterator = std::find(friends.begin(), friends.end(), friendName);
            if (iterator != friends.end()) {
                std::cout << "Error: You are already friends with " << friendName << std::endl;
                return false;
            }
            friends.push_back(friendName);
            std::cout << "Friend named " << friendName 
                << " was added to friendslist" << std::endl;
            return true;
        }
        std::cout << "Error: friend name must be 3-20 characters long" << std::endl;
        return false;
    }
    bool removeFriend(const std::string& friendName) {
        if (isValidUsername(friendName)) {
            // Check if friendName is in friends vector: 
            auto iterator = std::find(friends.begin(), friends.end(), friendName);
            if (iterator != friends.end()) {
                friends.erase(iterator);
                return true;
            } else {
                std::cout << "Error: No friend was found named " << friendName << std::endl;
                return false;
            }
        }
        std::cout << "Error: friend name must be 3-20 characters long" << std::endl;
        return false;
    }
    
    bool setUsername(const std::string& newUsername) {
        if (isValidUsername(newUsername)) {
            username = newUsername;
            return true;
        }
        std::cout << "Error: Username must be 3-20 characters long" << std::endl;
        return false;
    }    
    bool setEmail(const std::string& newEmail) {
        if (isValidEmail(newEmail)) {
            email = newEmail;
            return true;
        }
        std::cout << "Error: Invalid email format" << std::endl;
        return false;
    }    
    bool setFullName(const std::string& name) {
        if (!name.empty() && name.length() <= 100) {
            fullName = name;
            return true;
        }
        std::cout << "Error: Full name cannot be empty or exceed 100 characters" << std::endl;
        return false;
    }    
    bool setAge(int newAge) {
        if (newAge >= 13 && newAge <= 120) {
            age = newAge;
            return true;
        }
        std::cout << "Error: Age must be between 13 and 120" << std::endl;
        return false;
    }    
    // Your implementation here: Add methods for privacy settings, friend management, etc.    
    // Friend declarations for platform administration
    friend class PlatformModerator;
    friend void technicalSupport(UserProfile& user, const std::string& issue);
};
// Complete this implementation
class PlatformModerator {
    
};

void technicalSupport(UserProfile& user, const std::string& issue) {
    
}

int main() {
    // Your code here: Create UserProfile objects and demonstrate encapsulation 
    UserProfile usr("johny", "johny.w@gmail.com", "Johny Johnson");
    usr.setAge(55);
    std::cout << "User '" << usr.getUsername() << "' has #" << usr.getFriendCount() 
    << " friends." << std::endl;
    usr.addFriend("Bob");
    std::cout << "User '" << usr.getUsername() << "' has #" << usr.getFriendCount() 
    << " friends." << std::endl;
    usr.addFriend("Bob");
    usr.removeFriend("Margaret");
    usr.removeFriend("Bob");
    std::cout << "User '" << usr.getUsername() << "' has #" << usr.getFriendCount() 
    << " friends." << std::endl;
    
    std::cout << "User's full name is: " << usr.getDisplayName() << std::endl;
    usr.setPrivacyStatus(false);
    std::cout << "User's full name is: " << usr.getDisplayName() << std::endl;
    usr.togglePrivacy();
    std::cout << "User's full name is: " << usr.getDisplayName() << std::endl;
    
    return 0;
}
