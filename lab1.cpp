#include <iostream>
#include <string>
#include <vector>

/* Introduction to C++ class system
KEYPOINTS
- Encapsulation: Private data members protect object integrity while public methods provide controlled access
- Constructors: Ensure objects are properly initialized when created, preventing undefined states
- Member Functions: Define object behavior and enable controlled interaction with object data
- Const Methods: Getter methods should be marked const since they don't modify object state

COMMON MISTAKES
- Making data members public, breaking encapsulation principles
- Forgetting to validate input in setter methods 
- Not using initializer lists in constructors for better performance
- Creating getters/setters for every data member when they're not needed 
*/
class Student {
    private:
        std::string name;
        int studentId;
        std::vector<double> grades;
    public:
        // Constructor
        Student(std::string studentName, int id) : name(studentName), studentId(id) {
            std::cout << "Student " << name << " enrolled with ID: " << studentId << std::endl;
        }
        // Add a grade
        void addGrade(double grade) {
            if (grade >= 0.0 && grade <= 100.0) {
                grades.push_back(grade);
                std::cout << "Grade " << grade << " added for " << name << std::endl;
            } else {
                std::cout << "Invalid grade. Must be between 0 and 100." << std::endl;
            }
        }
        // Calculate average grade
        double calculateAverage() const {
            if (grades.empty()) return 0.0;
            double sum = 0.0;
            for (double grade : grades) {
                sum += grade;
            }
            return sum / grades.size();
        }
        // Display student information
        void displayStudent() const {
        std::cout << "Student: " << name << " (ID: " << studentId << ")" << std::endl;
        std::cout << "Number of grades: " << grades.size() << std::endl;
        std::cout << "Average grade: " << calculateAverage() << std::endl;
        }
};
// Complete this implementation
int main() {
    // Your code here: Create student objects and demonstrate functionality
    Student stud("Lucifer", 666);
    stud.addGrade(66.6);
    stud.addGrade(66.6);
    stud.addGrade(66.6);
    stud.displayStudent();
    return 0;
}
