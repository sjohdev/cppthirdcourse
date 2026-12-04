#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <typeinfo>
using namespace std;

    class Entity {
    protected:
        // TODO: Add protected attributes
        string name;
        int health;
        pair<int, int> position; // x, y coordinates
        
    public:
        // TODO: Constructor with parameters
        Entity(const string& entityName, int hp, int x, int y) 
        : name(entityName), health((hp < 10) ? 10 : hp), position(x, y) {}
        
        // TODO: Virtual destructor (essential for polymorphism)
        virtual ~Entity() = default;
        
        // TODO: Pure virtual function - makes class abstract
        virtual void interact() const = 0;
        
        // TODO: Additional virtual methods
        virtual void displayInfo() const { }
        virtual string getType() const = 0;
        
        // TODO: Getter methods for protected attributes
        virtual int getHealth() const = 0;
        virtual string getName() const = 0;
        virtual pair<int, int> getPos() const = 0;
    };
    
    // TODO: Define Player derived class
    // Requirements:
    // - Inherit from Entity
    // - Override interact() - should show player actions
    // - Override getType() to return "Player"
    // - Add player-specific attributes: level, experience
    // - Add player-specific methods: levelUp(), attack()
    
    class Player : public Entity {
    private:
        // TODO: Add player-specific attributes
        int level;
        int xp;
        
    public:
        // TODO: Constructor calling base constructor
        Player(const string& entityName, int hp, int x, int y, 
                int lvl, int XP) : Entity(entityName, hp, x, y), 
                                   level(lvl), xp(XP) {} 
        
        // TODO: Override pure virtual methods
        void interact() const override { 
            cout << "Player sneezes!" << endl;
        }
        string getType() const override { return "Player"; }
        int getHealth() const override { return health; }
        string getName() const override { return name; }
        pair<int, int> getPos() const override { return position; }
        
        // TODO: Player-specific methods
        void levelUp() {
            //level++;
            cout << "You leveled up (lvl: " << ++level 
            << " reached)!" << endl;
        }
        int attack() {
            int attackDmg = 5*level;
            cout << "Player attacked enemy: " << attackDmg 
            << " damage" << endl;
            
            return attackDmg;
        }
    };
    
    // TODO: Define Enemy derived class
    // Requirements:
    // - Inherit from Entity
    // - Override interact() - should show threatening behavior
    // - Override getType() to return "Enemy" 
    // - Add enemy-specific attributes: damage, aggroRange
    // - Add enemy-specific methods: attack(), patrol()
    
    class Enemy : public Entity {
    private:
        int damage;
        int aggroRange;
        
    public: 
        // TODO: Constructor and method implementations
        Enemy(const string& entityName, int hp, int x, int y, 
                int dmg, int aggro) : Entity(entityName, hp, x, y), 
                                   damage(dmg), aggroRange(aggro) {} 
        
        // TODO: Override pure virtual methods
        void interact() const override { 
            cout << "Enemy taunts you!" << endl;
        }
        
        int getHealth() const override { return health; }
        string getName() const override { return name; }
        pair<int, int> getPos() const override { return position; }
        string getType() const override { return "Enemy"; }
        
        int getDamage() const { return damage; }
        
        // TODO: Player-specific methods
        void patrol() {
            cout << "Enemy is patrolling..." << endl;
        }
        int attack() {
            int attackDmg = 5*aggroRange;
            cout << "Player attacked enemy: " << attackDmg 
            << " damage" << endl;
            
            return attackDmg;
        }
    };

void runGameWorld(const vector<unique_ptr<Entity>>& entities) {
    cout << "\n🎮 Game World Simulation 🎮" << endl;
    // TODO: Iterate through entities and call interact()
    for (const auto& entity : entities) {
        entity->interact();
    }
}

void enhancedInteraction2(shared_ptr<Entity> entity) {
    // TODO: Call base interact() method
    entity->interact(); 
    // TODO: Use dynamic_cast to identify specific types
    if (auto player = dynamic_pointer_cast<Player>(entity)) {
    // TODO: Player-specific operations
        player->levelUp();
    }
    /*else if (auto* enemy = dynamic_cast<Enemy*>(entity)) {
    // TODO: Enemy-specific operations
        enemy->patrol();
    }*/
}

void enhancedInteraction(Entity* entity) {
    // TODO: Call base interact() method
    entity->interact(); 
    // TODO: Use dynamic_cast to identify specific types
    if (auto* player = dynamic_cast<Player*>(entity)) {
    // TODO: Player-specific operations
        player->levelUp();
    }
    else if (auto* enemy = dynamic_cast<Enemy*>(entity)) {
    // TODO: Enemy-specific operations
        enemy->patrol();
    }
}



int main() {
    cout << "=== Polymorphic System Architecture Implementation ===" << endl;
    cout << "Duration: 45-60 minutes" << endl;
    cout << "Scenario: Adventure Game Entity System" << endl;
    
    // ========================================
    // STEP 1: Design Base Class and Interfaces
    // ========================================
    cout << "\n--- Step 1: Abstract Base Class Design ---" << endl;
    
    // x TODO: Define Entity base class
    // Requirements:
    // - Pure virtual function interact()
    // - Virtual destructor
    // - Protected attributes: name, health, position
    // - Cannot be instantiated directly (abstract class)
    

    
    // TODO: Define NPC derived class
    // Requirements:
    // - Inherit from Entity
    // - Override interact() - should show helpful behavior
    // - Override getType() to return "NPC"
    // - Add NPC-specific attributes: dialogue, questGiver
    // - Add NPC-specific methods: giveQuest(), talk()
    
    class NPC /* TODO: Add inheritance */ {
    private:
        // TODO: Add NPC-specific attributes
        
    public:
        // TODO: Constructor and method implementations
    };
    
    // TODO: Test basic inheritance and polymorphism
    cout << "Testing basic entity creation:" << endl;
    // TODO: Create Player, Enemy, and NPC objects
    // TODO: Call interact() on each to verify polymorphism
    unique_ptr<Entity> playerPtr = make_unique<Player>("Magneto", 100, 1, 2, 1, 30);
    unique_ptr<Entity> enemyPtr = make_unique<Enemy>("TigerDragon", 100, 1, 3, 10, 5);
    // ========================================
    // STEP 2: Implement Polymorphic Behavior
    // ========================================
    cout << "\n--- Step 2: Polymorphic System Implementation ---" << endl;
    
    // TODO: Create game world function
    // Requirements:
    // - Take vector of Entity pointers/unique_ptrs
    // - Iterate through entities calling interact()
    // - Demonstrate polymorphic behavior
    vector<unique_ptr<Entity>> gameActors;
    gameActors.push_back(move(playerPtr));
    gameActors.push_back(move(enemyPtr));
    runGameWorld(gameActors);
    
    
    // TODO: Define additional entity types for extensibility
    // Requirements:
    // - Merchant class for trading
    // - Guardian class for protection
    // - Show how system extends without modifying existing code
    
    class Merchant /* TODO: Add inheritance */ {
    private:
        // TODO: Add merchant-specific attributes (inventory, gold)
        
    public:
        // TODO: Implementation
        // TODO: Add sellItem(), buyItem() methods
    };
    
    class Guardian /* TODO: Add inheritance */ {
    private:
        // TODO: Add guardian-specific attributes (protectionArea, alertLevel)
        
    public:
        // TODO: Implementation  
        // TODO: Add protect(), alert() methods
    };
    
    // TODO: Test polymorphic behavior with container
    cout << "Testing polymorphic container:" << endl;
    // TODO: Create vector of unique_ptr<Entity>
    // TODO: Add different entity types to container
    // TODO: Call runGameWorld() function
    
    // ========================================
    // STEP 3: Dynamic Binding and RTTI
    // ========================================
    cout << "\n--- Step 3: Dynamic Binding and RTTI Implementation ---" << endl;
    
    // TODO: Create enhanced interaction function
    // Requirements:
    // - Use RTTI to identify specific entity types
    // - Perform type-specific operations using dynamic_cast
    // - Show safe downcasting techniques
    enhancedInteraction(&(*gameActors[0])); // &(*gameActors[0]) is equivalent to gameActors[0].get()
    enhancedInteraction(&(*gameActors[1]));
    enhancedInteraction(gameActors[0].get());
    
    // Try shared-pointer implementation of enhancedInteraction function: 
    // Transfer PLayer from vector to shared_pointer
    shared_ptr<Entity> playerPtr2 = move(gameActors[0]);
    shared_ptr<Entity> enemyPtr2 = make_shared<Enemy>("TigerDragon", 100, 1, 3, 10, 5);
    
    vector<shared_ptr<Entity>> gameActorsShared;
    gameActorsShared.push_back(playerPtr2);
    gameActorsShared.push_back(enemyPtr2);
    enhancedInteraction2(gameActorsShared[0]);
    
    // Following line results in a crash because the unique_pointer 
    // that gameActors[0] contains has been deallocated due to move(gameActors[0])
    // to shared pointer above
    //enhancedInteraction(&(*gameActors[0]));
    
    // TODO: Create game event system
    // Requirements:
    // - Demonstrate entity interactions
    // - Show combat between Player and Enemy
    // - Show trading between Player and Merchant
    // - Show quest giving by NPC
    
    // void simulateGameEvents(vector<unique_ptr<Entity>>& entities) {
    //     TODO: Find specific entity types in container
    //     TODO: Simulate interactions between different entity types
    //     TODO: Use RTTI where appropriate for type-specific behavior
    // }
    
    // TODO: Test RTTI and dynamic binding
    cout << "Testing RTTI and dynamic interactions:" << endl;
    // TODO: Create diverse set of entities
    // TODO: Test enhancedInteraction() function
    // TODO: Test simulateGameEvents() function
    
    // ========================================
    // ADVANCED: Open/Closed Principle Demonstration
    // ========================================
    cout << "\n--- Advanced: Open/Closed Principle ---" << endl;
    
    // TODO: Add new entity type without modifying existing code
    // Example: Dragon, Treasure, Portal
    
    class Dragon /* TODO: Implement */ {
        // TODO: Powerful enemy with special abilities
    };
    
    // TODO: Show that new entities work with existing polymorphic functions
    // TODO: Demonstrate extensibility without modification
    
    cout << "\n=== Implementation Complete ===" << endl;
    cout << "Architecture principles demonstrated:" << endl;
    cout << "□ Abstract base class with pure virtual functions" << endl;
    cout << "□ Polymorphic behavior through inheritance" << endl;
    cout << "□ Dynamic binding with virtual function tables" << endl;
    cout << "□ RTTI for runtime type identification" << endl;
    cout << "□ Open/Closed Principle - extensible without modification" << endl;
    cout << "□ Smart pointers for automatic memory management" << endl;
    
    return 0;
}

/*
IMPLEMENTATION GUIDE:

STEP 1: Abstract Base Class Design
□ Create Entity base class with pure virtual interact()
□ Add virtual destructor for safe polymorphic deletion
□ Use protected members for derived class access
□ Ensure class cannot be instantiated directly
□ Implement Player, Enemy, and NPC derived classes
□ Override all pure virtual functions in derived classes

STEP 2: Polymorphic System Implementation
□ Create container-based polymorphic functions
□ Use std::unique_ptr for automatic memory management
□ Demonstrate runtime method resolution
□ Add extensible entity types (Merchant, Guardian)
□ Show system extensibility without core modification

STEP 3: Dynamic Binding and RTTI
□ Implement enhanced interaction using dynamic_cast
□ Use typeid for type identification when needed
□ Create entity interaction system
□ Demonstrate safe downcasting techniques
□ Show practical RTTI usage patterns

DESIGN PRINCIPLES:
□ Abstract base class enforces interface contracts
□ Virtual functions enable polymorphic behavior
□ Pure virtual functions create abstract classes
□ Virtual destructors ensure proper cleanup
□ Open/Closed Principle allows extension without modification

SUCCESS CRITERIA:
□ Abstract Entity class compiles and cannot be instantiated
□ All derived classes properly override pure virtual functions
□ Polymorphic containers work with all entity types
□ RTTI correctly identifies entity types at runtime
□ New entity types integrate seamlessly
□ Memory management is automatic with smart pointers
□ Code demonstrates professional game architecture patterns

COMMON PITFALLS TO AVOID:
□ Forgetting virtual destructor in base class
□ Not making interact() pure virtual
□ Overusing dynamic_cast (performance cost)
□ Memory leaks with raw pointers
□ Violating Open/Closed Principle
□ Confusing overriding vs overloading
*/
