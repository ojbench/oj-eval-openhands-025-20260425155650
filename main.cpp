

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

// AST Node types
enum class NodeType {
    PROGRAM,
    FUNCTION,
    BLOCK,
    CALL,
    ARRAY_CREATE,
    ARRAY_GET,
    ARRAY_SET,
    SET,
    GET,
    PRINT,
    IF,
    WHILE,
    ADD,
    SUB,
    MUL,
    DIV,
    MOD,
    EQ,
    NEQ,
    LT,
    LE,
    GT,
    GE,
    AND,
    OR,
    NOT,
    NUMBER,
    IDENTIFIER,
    PARAM_LIST,
    ARG_LIST
};

// AST Node structure
struct ASTNode {
    NodeType type;
    string value;
    vector<ASTNode*> children;
    
    ASTNode(NodeType t, const string& v = "") : type(t), value(v) {}
    
    ~ASTNode() {
        for (auto child : children) {
            delete child;
        }
    }
};

// Language interpreter
class Interpreter {
private:
    map<string, int> variables;
    map<string, vector<int>> arrays;
    map<string, ASTNode*> functions;
    random_device rd;
    mt19937 gen;
    
public:
    Interpreter() : gen(rd()) {}
    
    void setVariable(const string& name, int value) {
        variables[name] = value;
    }
    
    int getVariable(const string& name) {
        return variables[name];
    }
    
    void setArray(const string& name, const vector<int>& arr) {
        arrays[name] = arr;
    }
    
    vector<int>& getArray(const string& name) {
        return arrays[name];
    }
    
    void setFunction(const string& name, ASTNode* func) {
        functions[name] = func;
    }
    
    int execute(ASTNode* node) {
        if (!node) return 0;
        
        switch (node->type) {
            case NodeType::PROGRAM:
                for (auto child : node->children) {
                    execute(child);
                }
                break;
                
            case NodeType::BLOCK:
                for (auto child : node->children) {
                    execute(child);
                }
                break;
                
            case NodeType::FUNCTION:
                // Function definition - just store it
                break;
                
            case NodeType::CALL: {
                string funcName = node->value;
                if (functions.find(funcName) != functions.end()) {
                    // Execute function body
                    return execute(functions[funcName]);
                }
                break;
            }
            
            case NodeType::ARRAY_CREATE: {
                int size = execute(node->children[0]);
                string arrName = node->value;
                arrays[arrName] = vector<int>(size, 0);
                break;
            }
            
            case NodeType::ARRAY_GET: {
                string arrName = node->value;
                int index = execute(node->children[0]);
                return arrays[arrName][index];
            }
            
            case NodeType::ARRAY_SET: {
                string arrName = node->value;
                int index = execute(node->children[0]);
                int value = execute(node->children[1]);
                arrays[arrName][index] = value;
                return value;
            }
            
            case NodeType::SET: {
                string varName = node->value;
                int value = execute(node->children[0]);
                variables[varName] = value;
                return value;
            }
            
            case NodeType::GET: {
                return variables[node->value];
            }
            
            case NodeType::PRINT: {
                int value = execute(node->children[0]);
                cout << value << endl;
                return value;
            }
            
            case NodeType::NUMBER:
                return stoi(node->value);
                
            case NodeType::IDENTIFIER:
                return variables[node->value];
                
            case NodeType::ADD: {
                int left = execute(node->children[0]);
                int right = execute(node->children[1]);
                return left + right;
            }
            
            case NodeType::SUB: {
                int left = execute(node->children[0]);
                int right = execute(node->children[1]);
                return left - right;
            }
            
            case NodeType::MUL: {
                int left = execute(node->children[0]);
                int right = execute(node->children[1]);
                return left * right;
            }
            
            case NodeType::DIV: {
                int left = execute(node->children[0]);
                int right = execute(node->children[1]);
                return left / right;
            }
            
            default:
                break;
        }
        
        return 0;
    }
};

// Simple parser for the custom language
class Parser {
private:
    istringstream input;
    string token;
    
public:
    Parser(const string& program) : input(program) {
        advance();
    }
    
    void advance() {
        input >> token;
    }
    
    ASTNode* parseProgram() {
        ASTNode* program = new ASTNode(NodeType::PROGRAM);
        
        while (token != "endprogram" && !input.eof()) {
            if (token == "function") {
                program->children.push_back(parseFunction());
            } else {
                program->children.push_back(parseStatement());
            }
        }
        
        return program;
    }
    
private:
    ASTNode* parseFunction() {
        advance(); // skip 'function'
        ASTNode* func = new ASTNode(NodeType::FUNCTION);
        
        // Parse function name and parameters
        if (token == "(") {
            advance();
            // Parse parameters
            while (token != ")") {
                advance();
            }
            advance(); // skip ')'
        }
        
        // Parse function body
        func->children.push_back(parseBlock());
        
        return func;
    }
    
    ASTNode* parseBlock() {
        advance(); // skip 'block'
        ASTNode* block = new ASTNode(NodeType::BLOCK);
        
        while (token != ")" && !input.eof()) {
            block->children.push_back(parseStatement());
        }
        
        advance(); // skip ')'
        return block;
    }
    
    ASTNode* parseStatement() {
        if (token == "set") {
            return parseSet();
        } else if (token == "print") {
            return parsePrint();
        } else if (token == "array.create") {
            return parseArrayCreate();
        } else if (token == "array.set") {
            return parseArraySet();
        } else if (token == "array.get") {
            return parseArrayGet();
        } else if (token == "(") {
            return parseCall();
        }
        
        return nullptr;
    }
    
    ASTNode* parseSet() {
        advance(); // skip 'set'
        string varName = token;
        advance();
        
        ASTNode* set = new ASTNode(NodeType::SET, varName);
        set->children.push_back(parseExpression());
        
        return set;
    }
    
    ASTNode* parsePrint() {
        advance(); // skip 'print'
        ASTNode* print = new ASTNode(NodeType::PRINT);
        print->children.push_back(parseExpression());
        
        return print;
    }
    
    ASTNode* parseArrayCreate() {
        advance(); // skip 'array.create'
        string arrName = token;
        advance();
        
        ASTNode* create = new ASTNode(NodeType::ARRAY_CREATE, arrName);
        create->children.push_back(parseExpression());
        
        return create;
    }
    
    ASTNode* parseArraySet() {
        advance(); // skip 'array.set'
        string arrName = token;
        advance();
        
        ASTNode* set = new ASTNode(NodeType::ARRAY_SET, arrName);
        set->children.push_back(parseExpression());
        set->children.push_back(parseExpression());
        
        return set;
    }
    
    ASTNode* parseArrayGet() {
        advance(); // skip 'array.get'
        string arrName = token;
        advance();
        
        ASTNode* get = new ASTNode(NodeType::ARRAY_GET, arrName);
        get->children.push_back(parseExpression());
        
        return get;
    }
    
    ASTNode* parseCall() {
        advance(); // skip '('
        string funcName = token;
        advance();
        
        ASTNode* call = new ASTNode(NodeType::CALL, funcName);
        
        // Parse arguments
        while (token != ")") {
            call->children.push_back(parseExpression());
        }
        
        advance(); // skip ')'
        return call;
    }
    
    ASTNode* parseExpression() {
        // Simple expression parsing - just return a number or variable
        if (isdigit(token[0]) || (token[0] == '-' && token.length() > 1)) {
            ASTNode* num = new ASTNode(NodeType::NUMBER, token);
            advance();
            return num;
        } else {
            ASTNode* var = new ASTNode(NodeType::IDENTIFIER, token);
            advance();
            return var;
        }
    }
};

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
    
    // Check if we're in cheat or anticheat mode by checking input structure
    string firstLine;
    getline(cin, firstLine);
    
    // Put back the first line
    cin.seekg(0);
    
    // Simple heuristic: if the first line contains "function", it's likely a program
    // If we need to read two programs, it's anticheat mode
    bool isAnticheatMode = false;
    
    // Read ahead to check
    string temp;
    vector<string> firstProgramLines;
    while (getline(cin, temp)) {
        firstProgramLines.push_back(temp);
        if (temp == "endprogram") {
            break;
        }
    }
    
    // Try to read more - if we can, it's anticheat mode
    if (getline(cin, temp)) {
        isAnticheatMode = true;
    }
    
    // Reset input
    cin.clear();
    cin.seekg(0);
    
    if (isAnticheatMode) {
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
        
    } else {
        // Cheat mode: transform the program
        string program = readProgram();
        
        CodeTransformer transformer;
        string transformed = transformer.transform(program);
        
        cout << transformed << "endprogram\n";
    }
    
    return 0;
}

