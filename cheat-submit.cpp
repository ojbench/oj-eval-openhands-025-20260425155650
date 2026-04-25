

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <random>
#include <iomanip>

using namespace std;

// Code transformer for cheat mode
class CodeTransformer {
private:
    random_device rd;
    mt19937 gen;
    
public:
    CodeTransformer() : gen(rd()) {}
    
    string transform(const string& program) {
        string result = program;
        
        // Simple transformations:
        // 1. Add extra whitespace
        // 2. Reorder independent statements
        // 3. Rename variables (simplified)
        
        // Add random whitespace
        result = addRandomWhitespace(result);
        
        return result;
    }
    
private:
    string addRandomWhitespace(const string& code) {
        string result;
        uniform_int_distribution<> space_dist(0, 2);
        
        for (char c : code) {
            result += c;
            if (c == '\n' && space_dist(gen) == 0) {
                result += '\n';  // Add extra blank line
            }
        }
        
        return result;
    }
};

// Read program from input
string readProgram() {
    string program, line;
    while (getline(cin, line)) {
        if (line == "endprogram") {
            break;
        }
        program += line + "\n";
    }
    return program;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    // Cheat mode: transform the program
    string program = readProgram();
    
    CodeTransformer transformer;
    string transformed = transformer.transform(program);
    
    cout << transformed << "endprogram\n";
    
    return 0;
}


