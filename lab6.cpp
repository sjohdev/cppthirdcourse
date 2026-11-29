#include <iostream>
#include <string>

/*
    Success Checklist
    - Data members are private.
    - Getters and setters implement validation.
    - Friend function modifies attributes as planned.
    - Main function verifies encapsulation improvements.

    Key Points
    - Encapsulation is crucial for maintaining class security.
    - Access modifiers restrict unauthorized data manipulation.
    - Properly designed getters and setters enhance data integrity.
*/

class Character {
    std::string name;
    int hitPoints;
    int attackStrength;
public:
    Character(const std::string& charName, unsigned int hp = 100, unsigned int attack = 10) 
        : name(charName), hitPoints(hp), attackStrength(attack) { 
            if (charName.empty()) {
                throw std::invalid_argument("Character name cannot be empty");
            }
    }
    
    int getHP() const { return hitPoints; }
    
    void takeDmg(const int dmg) {
        if (dmg > 0) { // Don't allow negative damage
            hitPoints -= dmg;
            std::cout << name << " took " << dmg << " damage!" << std::endl;
        }
    }
    
    void drinkHealingPotion(const int healing) {
        if (healing > 0) { // Don't allow negative healing
            hitPoints += healing;
            std::cout << name << " drank a health potion gaining " << healing << " HP" << std::endl;
        }
    }

    void displayInfo() {
        std::cout << "Name: " << name << ", HP: " << hitPoints 
                  << ", Attack: " << attackStrength << std::endl;
    }
    
    friend void wizardHealing(Character& player, const int healing);
};

void wizardHealing(Character& player, const int healing) {
    if (healing > 0) { // Don't allow negative healing
        player.hitPoints += healing;
        std::cout << "A wizard appeares from the sky and heals " 
            << player.name << " with " << healing << " extra HP!" << std::endl;
    }
}

int main() {
    //Character zeroman(""); // Should generate error: invalid_argument
    Character dan("Daniel");
    //dan.hitPoints = 10000;
    //dan.attackStrength = 5000000;
    dan.displayInfo();
    std::cout<<"Characters current HP = " << dan.getHP() << std::endl;
    dan.takeDmg(20);
    std::cout<<"Characters current HP = " << dan.getHP() << std::endl;
    dan.drinkHealingPotion(8);
    std::cout<<"Characters current HP = " << dan.getHP() << std::endl;
    wizardHealing(dan, 10);
    std::cout<<"Characters current HP = " << dan.getHP() << std::endl;
    return 0;
}
