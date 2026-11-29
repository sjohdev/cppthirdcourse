class UserProfile {
        // ... (previous private members and methods) ...
public:
        // ... (previous public methods) ...        
        void setPrivacyStatus(bool isPrivate) {
                isPrivateProfile = isPrivate;
                std::cout << "Profile set to " << (isPrivate ? "private" : "public") << std::endl;
        }        
        bool addFriend(const std::string& friendUsername) {
                if (friendUsername == username) {
                        std::cout << "Error: Cannot add yourself as friend" << std::endl;
                        return false;
                }                
                for (const auto& existing : friends) {
                        if (existing == friendUsername) {
                                std::cout << "Error: Already friends with " << friendUsername << std::endl;
                                return false;
                        }
                }                
                friends.push_back(friendUsername);
                std::cout << "Added " << friendUsername << " as friend" << std::endl;
                return true;
        }        
        void displayPublicProfile() const {
                std::cout << "=== Public Profile ===" << std::endl;
                std::cout << "Username: " << username << std::endl;
                std::cout << "Display Name: " << getDisplayName() << std::endl;
                std::cout << "Verified: " << (isVerified ? "Yes" : "No") << std::endl;
                std::cout << "Friends: " << getFriendCount() << std::endl;
        }
};
class PlatformModerator {
public:
        static void performModeration(const UserProfile& user) {
                std::cout << "\n=== MODERATION REVIEW ===" << std::endl;
                std::cout << "Full access to: " << user.username << std::endl;
                std::cout << "Real name: " << user.fullName << std::endl;
                std::cout << "Email: " << user.email << std::endl;
                std::cout << "Age: " << user.age << std::endl;
                std::cout << "Friend count: " << user.friends.size() << std::endl;
        }
};
void technicalSupport(UserProfile& user, const std::string& issue) {
        std::cout << "Technical Support accessing account: " << user.username << std::endl;
        std::cout << "Issue: " << issue << std::endl;
        std::cout << "Contact email: " << user.email << std::endl;
}
int main() {
        std::cout << "=== User Profile Management System ===" << std::endl;        
        try {
                UserProfile user1("alice123", "alice@email.com", "Alice Johnson");
                user1.setAge(25);
                user1.displayPublicProfile();                
                // Test friend management
                user1.addFriend("bob456");
                user1.addFriend("charlie789");
                user1.addFriend("alice123"); // Should fail                
                // Test privacy controls
                user1.setPrivacyStatus(false);
                user1.displayPublicProfile();                
                // Test friend access
                PlatformModerator::performModeration(user1);
                technicalSupport(user1, "Password reset request");                
        } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << std::endl;
        }        
        return 0;
}
