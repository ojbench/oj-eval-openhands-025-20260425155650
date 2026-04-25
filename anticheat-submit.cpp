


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

// Plagiarism detector for anticheat mode
class PlagiarismDetector {
public:
    double detectSimilarity(const string& program1, const string& program2) {
        // Simple similarity detection based on:
        // 1. Token similarity
        // 2. Structure similarity
        // 3. Function name similarity
        
        double tokenSim = calculateTokenSimilarity(program1, program2);
        double structSim = calculateStructuralSimilarity(program1, program2);
        
        return (tokenSim + structSim) / 2.0;
    }
    
private:
    double calculateTokenSimilarity(const string& prog1, const string& prog2) {
        vector<string> tokens1 = extractTokens(prog1);
        vector<string> tokens2 = extractTokens(prog2);
        
        if (tokens1.empty() && tokens2.empty()) return 1.0;
        if (tokens1.empty() || tokens2.empty()) return 0.0;
        
        set<string> set1(tokens1.begin(), tokens1.end());
        set<string> set2(tokens2.begin(), tokens2.end());
        
        set<string> intersection;
        set_intersection(set1.begin(), set1.end(), set2.begin(), set2.end(),
                        inserter(intersection, intersection.begin()));
        
        set<string> unionSet;
        set_union(set1.begin(), set1.end(), set2.begin(), set2.end(),
                 inserter(unionSet, unionSet.begin()));
        
        return static_cast<double>(intersection.size()) / unionSet.size();
    }
    
    double calculateStructuralSimilarity(const string& prog1, const string& prog2) {
        // Count function calls, array operations, etc.
        int funcs1 = countOccurrences(prog1, "function");
        int funcs2 = countOccurrences(prog2, "function");
        
        int arrays1 = countOccurrences(prog1, "array.");
        int arrays2 = countOccurrences(prog2, "array.");
        
        int prints1 = countOccurrences(prog1, "print");
        int prints2 = countOccurrences(prog2, "print");
        
        double funcSim = (funcs1 == funcs2) ? 1.0 : 0.0;
        double arraySim = (min(arrays1, arrays2) == 0) ? 1.0 : 
                         static_cast<double>(min(arrays1, arrays2)) / max(arrays1, arrays2);
        double printSim = (prints1 == prints2) ? 1.0 : 0.0;
        
        return (funcSim + arraySim + printSim) / 3.0;
    }
    
    vector<string> extractTokens(const string& program) {
        vector<string> tokens;
        istringstream iss(program);
        string token;
        
        while (iss >> token) {
            if (token != "endprogram" && token != "(" && token != ")") {
                tokens.push_back(token);
            }
        }
        
        return tokens;
    }
    
    int countOccurrences(const string& text, const string& pattern) {
        int count = 0;
        size_t pos = 0;
        
        while ((pos = text.find(pattern, pos)) != string::npos) {
            count++;
            pos += pattern.length();
        }
        
        return count;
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
    
    // Anticheat mode: detect similarity between two programs
    string program1 = readProgram();
    string program2 = readProgram();
    
    // Read and ignore test input
    string testInput;
    while (getline(cin, testInput)) {
        // Just consume the test input
    }
    
    PlagiarismDetector detector;
    double similarity = detector.detectSimilarity(program1, program2);
    
    // Clamp to [0, 1]
    similarity = max(0.0, min(1.0, similarity));
    
    cout << fixed << setprecision(6) << similarity << endl;
    
    return 0;
}



