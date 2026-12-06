#include <iostream>
#include <vector>
#include <array> // Modded
#include <memory>
#include <string>
#include <map>
#include <queue>

using namespace std;
        
    // ========================================
    // SCENARIO 3: PROCESSING PIPELINE
    // ========================================
    //cout << "\n=== SCENARIO 3: PROCESSING PIPELINE ===" << endl;
    
    // TODO: Define IProcessorStage interface
    class IProcessorStage {
    public:
        // TODO: Virtual destructor and pure virtual functions
        virtual ~IProcessorStage() = default;
        virtual string process(const string& input) = 0;
        virtual bool canProcess(const string& input) const = 0;
        virtual string getStageType() const = 0;
        virtual int getPriority() const = 0;
    };
    
    // TODO: Define IDataConverter interface
    class IDataConverter {
    public:
        // TODO: Virtual destructor and pure virtual functions
        virtual ~IDataConverter() = default;
        virtual string convert(const string& input) = 0;
        virtual string getSourceFormat() const = 0;
        virtual string getDestinationFormat() const = 0;
        virtual bool canConvert(const string& fromFormat, const string& toFormat) const = 0;
    };
    
    // TODO: Implement NormalizationStage
    // Requirements:
    // - Inherit from IProcessorStage
    // - Implement data normalization logic
    
    class NormalizationStage : public IProcessorStage /* TODO: Add inheritance */ {
    private:
    // TODO: Add normalization-specific members
        int priority;
    public:
        
        // TODO: Constructor and implementations
        NormalizationStage(int prio) : priority(prio) {}
        
        virtual string process(const string& input) {
            string resultStr;
            if (canProcess(input)) {
                for (const char element : input) {
                    // Process each character
                    cout << "Normalizing each character in string" << endl;
                }
            }
            return resultStr;
        }
        
        virtual bool canProcess(const string& input) const {
            if (input.empty()) {
                return false;
            }
            return true;
        }
        
        virtual string getStageType() const {
            return "Normalization";
        }
        
        virtual int getPriority() const {
            return priority;
        }
    };
    
    // TODO: Implement EncodingConverter  
    // Requirements:
    // - Inherit from IDataConverter
    // - Handle text encoding conversions
    
    class EncodingConverter : public IDataConverter, public IProcessorStage /* TODO: Add inheritance */ {
    private:
    // TODO: Add encoding-specific members
        int priority;
        string sourceFormat;
        string destFormat;
        array<string, 3> supportedFormats = {"MP3", "WAV", "AAC"};
    public:
        // TODO: Constructor and implementations
        EncodingConverter(string encoding1, string encoding2, int prio)
         : sourceFormat(encoding1), destFormat(encoding2), priority(prio) {}
        
        virtual string convert(const string& input) {
            if (canConvert(sourceFormat, destFormat)) {
                cout << "\nConverting Encoding of input" << endl;
                return input;
            }
            cout << "\nCannot convert: incompatible formats!!!" << endl;
            return {};
        }
        
        virtual string getSourceFormat() const {
            return sourceFormat;
        }
        virtual string getDestinationFormat() const {
            return destFormat;
        }
        
        virtual bool canConvert(const string& fromFormat, const string& toFormat) const {
            bool toFound = false;
            bool fromFound = false;
            //cout << "Input formats: " << endl;
            //cout << fromFormat << ", " << toFormat << endl;
            for (const string& format : supportedFormats) {
                //cout << "Checking for format: " << format << endl;
                toFound = toFound || (format == toFormat);
                fromFound = fromFound || (format == fromFormat);
            }
            return (toFound && fromFound);
        }
        
        virtual string process(const string& input) {
            return convert(input);
        }
        
        virtual bool canProcess(const string& input) const {
            return canConvert(sourceFormat, destFormat);
        }
        
        virtual string getStageType() const {
            return "Encoding Converter";
        }
        
        virtual int getPriority() const {
            return priority;
        }
    };
    
    // TODO: Implement ProcessingPipeline class
    // Requirements:
    // - Manage multiple IProcessorStage objects
    // - Process data through all stages
    // - Support adding/removing stages dynamically
    
    class ProcessingPipeline {
    private:
        // TODO: Container for stages
        vector<unique_ptr<IProcessorStage>> stages;
    
    public:
        ProcessingPipeline() {}
    // TODO: Methods for pipeline management
    void addStage(unique_ptr<IProcessorStage> stage) {
        // make sure unquePtr points to object: 
        if (!stage) {
            cout << "Error: input stage is empty, cannot add to pipeline. " << endl;
            return;
        }
        // std::move is required for unique_pointers: 
        stages.push_back(move(stage));
        
    }
    void removeStage(const string& stageType) {}
    string processData(const string& input) {}
    
    void displayPipeline() const {
        if (!stages.empty()) {
            cout << "\nPipeline stages: " << endl;
            // stage can also be auto&
            for (const unique_ptr<IProcessorStage>& stage : stages) {
                cout << stage->getStageType() << endl;
                cout << "\t|" << endl;
            }
        }   
        else {
            cout << "Display Pipeline: Pipeline is empty." << endl;
        }
    }
    };
    
    // TODO: Test Processing Pipeline
    //cout << "Testing Processing Pipeline:" << endl;
    // TODO: Create pipeline and demonstrate stage processing
    

int main() {
    cout << "=== Interface-Based System Architecture ===" << endl;
    cout << "Duration: 45-60 minutes" << endl;
    cout << "Choose your scenario and implement interface-based architecture" << endl;
    
    // ========================================
    // STEP 1: Select an Architectural Scenario
    // ========================================
    cout << "\n--- Step 1: Choose Your Scenario ---" << endl;
    cout << "1. Data Persistence Layer" << endl;
    cout << "2. Communication Protocol" << endl; 
    cout << "3. Processing Pipeline" << endl;
    cout << "Select option (1-3): ";
    
    // TODO: Get user input for scenario selection
    // int choice;
    // cin >> choice;
    
    // For this starter, we'll provide templates for all three scenarios
    // Students can uncomment and work on their chosen scenario
    
    // ========================================
    // SCENARIO 1: DATA PERSISTENCE LAYER
    // ========================================
    cout << "\n=== SCENARIO 1: DATA PERSISTENCE LAYER ===" << endl;
    
    // TODO: Define IDataReader interface
    // Requirements:
    // - Pure virtual read() method
    // - Pure virtual hasNext() method  
    // - Pure virtual close() method
    // - Virtual destructor
    
    
    // ========================================
    // STEP 5: Demonstrate Functionality
    // ========================================
    cout << "\n--- Step 5: Comprehensive Demo ---" << endl;
    
    // TODO: Create comprehensive demo based on chosen scenario
    // Requirements:
    // - Show polymorphic behavior
    // - Demonstrate interface flexibility
    // - Test multiple implementations
    // - Handle edge cases
    
    cout << "\nDemo Application:" << endl;
    // TODO: Implement demo that showcases your architecture
    
    // Example demo structure:
    // 1. Create instances of your implementations
    // 2. Store them in containers using interface pointers
    // 3. Process data through the system
    // 4. Show different behaviors from different implementations
    // 5. Demonstrate extensibility by adding new implementations
    
    // ========================================
    // ARCHITECTURE ANALYSIS
    // ========================================
    cout << "\n--- Architecture Analysis ---" << endl;
    
    cout << "Design Principles Applied:" << endl;
    cout << "□ Interface Segregation Principle" << endl;
    cout << "□ Open/Closed Principle" << endl;
    cout << "□ Dependency Inversion Principle" << endl;
    cout << "□ Single Responsibility Principle" << endl;
    
    cout << "\nPolymorphic Benefits Demonstrated:" << endl;
    cout << "□ Runtime behavior selection" << endl;
    cout << "□ Easy extensibility" << endl;
    cout << "□ Loose coupling between components" << endl;
    cout << "□ Testability through interface mocking" << endl;
    
    cout << "\nMultiple Inheritance Considerations:" << endl;
    cout << "□ Diamond problem avoided" << endl;
    cout << "□ Clear interface contracts" << endl;
    cout << "□ Proper virtual destructors" << endl;
    cout << "□ Unambiguous method calls" << endl;
    
    
    // Important: you cannot use a unique_ptr variable as parameter 
    // (probably because the method tries to copy the pointer) 
    // => use literals as parameter instead:   
    // The following line will make pipeline.addStage crash so its commented out:
    //unique_ptr<IProcessorStage> normPtr = make_unique<NormalizationStage>(1);
    
    // Testing polymorphism with ProcessingPipeline: 
    ProcessingPipeline pipeline;
    pipeline.addStage(make_unique<NormalizationStage>(1));
    pipeline.displayPipeline();
    pipeline.addStage(make_unique<EncodingConverter>("MP3", "WAV", 3));
    pipeline.displayPipeline();
    
    // Testing EncodingCOnverter: 
    EncodingConverter myConver = EncodingConverter("MP3", "WAV", 1);
    string myconvertedStr = myConver.convert("myInputStr");
    
    EncodingConverter myConver2 = EncodingConverter("MP3", "BMP", 1);
    string myconvertedStr2 = myConver2.convert("myInputStr2");
    return 0;
}

/*
IMPLEMENTATION GUIDE:

STEP 1: Scenario Selection
□ Choose one of the three scenarios to focus on
□ Understand the core interfaces needed
□ Consider future extensibility requirements

STEP 2: Core Interface Design  
□ Define abstract classes with pure virtual functions
□ Keep interfaces focused and cohesive
□ Include virtual destructors for polymorphic deletion
□ Consider const-correctness for getter methods

STEP 3: Concrete Implementation
□ Implement all pure virtual functions
□ Add class-specific functionality and data members
□ Follow SOLID principles in implementation
□ Use proper error handling and validation

STEP 4: Multiple Inheritance (if applicable)
□ Carefully design inheritance hierarchy
□ Avoid diamond problem through proper design
□ Test all interface method calls
□ Ensure proper virtual destructor chains

STEP 5: Demonstration
□ Create polymorphic containers
□ Show runtime behavior selection
□ Demonstrate extensibility
□ Test error conditions and edge cases

KEY CONCEPTS TO UNDERSTAND:
- Interface segregation keeps contracts focused
- Polymorphism enables runtime flexibility
- Multiple inheritance requires careful design
- Abstract classes define contracts for implementations

COMMON PITFALLS TO AVOID:
□ Overloading interfaces with too many responsibilities
□ Forgetting virtual destructors in base classes
□ Creating diamond inheritance problems
□ Not implementing all pure virtual functions
□ Hard-coding dependencies instead of using interfaces

SUCCESS CRITERIA:
□ Clean, focused interface definitions
□ Proper implementation of all contracts
□ Successful polymorphic behavior demonstration
□ Clear separation of concerns
□ Extensible architecture that supports new implementations
□ Professional code organization and documentation
*/
