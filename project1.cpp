#include <iostream>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <bitset>
#include <unordered_map>
#include <unordered_set>
#include <set>
#include <iomanip>
#include <cctype>

using namespace std;

const int MAX_BITS = 255;

// Reads the file and extracts minterms/maxterms, don't cares, and the number of bits
void filereader(const string& filename, vector<int>& minterms, vector<int>& dontcares, int& numBits, bool& isMaxterm) {
    ifstream f(filename);

    if (!f) {
        cerr << "Error opening the file: " << filename << endl;
        return;
    }

    f >> numBits; f.ignore();
    string line, inital;
    isMaxterm = false; // Initialize the maxterm flag
    
    for (int i = 0; i < 2 && getline(f, line); i++) {
        stringstream ss(line);
        while (getline(ss, inital, ',')) {
            if (inital[0] == 'm') minterms.push_back(stoi(inital.substr(1))); // Check if it starts with 'm' and then extracts the number
            else if (inital[0] == 'M') {
                isMaxterm = true; // Set the flag if we find a maxterm
                minterms.push_back(stoi(inital.substr(1))); // Store maxterms as minterms for computation
            }
            else if (inital[0] == 'd') dontcares.push_back(stoi(inital.substr(1))); // Check if it starts with 'd' and then extracts the number
        }
    }
    f.close();
}

// Counts the number of '1's in the binary representation
int countOnes(int num) {
    return bitset<MAX_BITS>(num).count();
}

// Converts a decimal number to a binary string with padding
string decimalToBinary(int number, int bits) {
    return bitset<MAX_BITS>(number).to_string().substr(MAX_BITS - bits);
}

// Checks if two minterms differ by exactly one bit
bool differByOneBit(const string& a, const string& b) {
    int differences = 0;
    for (int i = 0; i < a.size(); ++i) {
        if (a[i] != b[i]) {
            ++differences;
            if (differences > 1) return false;
        }
    }
    return differences == 1;
}

// Combines two minterms differing by one bit
string combineMinterms(const string& a, const string& b) {
    string result = a;
    for (int i = 0; i < a.size(); ++i) {
        if (a[i] != b[i]) result[i] = '-';
    }
    return result;
}


// Prints the grouping table
void printTable(const vector<vector<pair<string, vector<int>>>>& table, int iteration) {
    cout << "\n======= Table " << iteration+1 << " =======:\n" << endl;
    
    for (size_t i = 0; i < table.size(); ++i) {
        cout << "Group " << i + 1 << endl;

        for (size_t j = 0; j < table[i].size(); ++j) {
            const auto& term = table[i][j];

            // Create a formatted minterm list string
            string mintermStr = "{ ";
            for (size_t k = 0; k < term.second.size(); k++) {
                mintermStr += to_string(term.second[k]);
                if (k < term.second.size() - 1) mintermStr += ", ";
            }
            mintermStr += " }";
            
            // Print with consistent width for alignment
            cout << "   " << setw(25) << left << mintermStr;
            cout << term.first << endl;         
        }
    }
}

// Prints the Prime Implicant Chart
void printPIChart(const vector<pair<string, vector<int>>>& primeImplicants, const vector<int>& minterms, int numBits) {  
    // Determine column width dynamically based on the largest minterm
    int colWidth = 5; // Minimum column width
    for (int m : minterms) {
        int digits = to_string(m).size();
        colWidth = max(colWidth, digits + 2); // Add padding
    }

    // Print header row
    cout << "\n======= Prime Implicant Chart =======:\n" << endl;
    cout << setw(14) << "PIs \\ Minterms";

    for (int m : minterms) {
        cout << setw(colWidth) << m;
    }

    // Print variable names dynamically (A, B, C, ..., T for up to 20 variables)
    cout << "   ";
    for (int i = 0; i < numBits; i++) {
        cout << char('A' + i);
    }
    cout << endl;

    // Print separator line
    cout << string(14 + minterms.size() * colWidth + numBits + 3, '-') << endl;

    // Print each prime implicant row
    for (const auto& implicant : primeImplicants) {
        cout << setw(14);
        
        // Print the list of minterms covered by this prime implicant
        string mintermList;
        for (size_t i = 0; i < implicant.second.size(); i++) {
            mintermList += to_string(implicant.second[i]);
            if (i < implicant.second.size() - 1) mintermList += " ";
        }
        cout << mintermList;

        // Print X marks for covered minterms
        for (int m : minterms) {
            cout << setw(colWidth) << (find(implicant.second.begin(), implicant.second.end(), m) != implicant.second.end() ? "X" : "");
        }

        // Print the binary representation with dashes
        cout << "   " << implicant.first << endl;
    }
}

// Merges groups that differ by exactly one bit
void mergeGroups(vector<vector<pair<string, vector<int>>>>& groups, vector<vector<pair<string, vector<int>>>>& newGroups, unordered_map<string, bool>& checked, bool& hasCombination) {
    for (int i = 0; i < groups.size() - 1; ++i) { // Iterate through all adjacent groups
        for (const auto& a : groups[i]) { // Iterate over each term in the current group
            for (const auto& b : groups[i + 1]) { // Compare it with each term in the next group
                if (differByOneBit(a.first, b.first)) {
                    string combined = combineMinterms(a.first, b.first); // Generate the new combined term by replacing the differing bit with '-'
                    vector<int> mergedMinterms = a.second;
                    mergedMinterms.insert(mergedMinterms.end(), b.second.begin(), b.second.end());

                    bool exists = false;
                    for (const auto& term : newGroups[i]) { // Check if the new term already exists in the new group
                        if (term.first == combined) {
                            exists = true;
                            break;
                        }
                    }

                    if (!exists) { // If the new term is unique, add it to the new group
                        newGroups[i].push_back({combined, mergedMinterms});
                    }

                    // Mark both original terms as "checked" since they were used in merging
                    checked[a.first] = checked[b.first] = true;
                    hasCombination = true;
                }
            }
        }
    }
}

// Quine-McCluskey algorithm 
vector<pair<string, vector<int>>> quineMcCluskey(const vector<int>& minterms, const vector<int>& dontcares, int numBits) {
    vector<int> allTerms = minterms;
    allTerms.insert(allTerms.end(), dontcares.begin(), dontcares.end());

    // First, determine the range of "ones" counts in all minterms
    int minOnes = numBits + 1;  // Initialize to a value higher than possible
    int maxOnes = -1;           // Initialize to a value lower than possible

    // Find the min and max number of ones in all terms
    for (int num : allTerms) {
        int ones = countOnes(num);
        minOnes = min(minOnes, ones);
        maxOnes = max(maxOnes, ones);
    }

    // Create groups based on the range found
    int numGroups = maxOnes - minOnes + 1;
    vector<vector<pair<string, vector<int>>>> groups(numGroups);
    unordered_map<string, bool> checked;
    vector<pair<string, vector<int>>> primeImplicants;

    // Step 1: Group minterms by the number of 1s
    for (int num : allTerms) {
        string binary = decimalToBinary(num, numBits);
        int groupIndex = countOnes(num) - minOnes;  // Adjust group index to be zero-based
        groups[groupIndex].push_back({binary, {num}});
        checked[binary] = false; // Mark as unchecked initially
    }
    
    printTable(groups, 0); // Print the initial table
    bool hasCombination;
    int iteration = 1;

    // Step 2: Combine minterms differing by one bit
    do {
        hasCombination = false;
        vector<vector<pair<string, vector<int>>>> newGroups(groups.size() - 1);

        mergeGroups(groups, newGroups, checked, hasCombination);

        // Step 3: Identify prime implicants
        for (int i = 0; i < groups.size(); ++i) {
            for (const auto& term : groups[i]) {
                if (!checked[term.first]) { // If term was never merged, it is a prime implicant
                    primeImplicants.push_back(term);
                }
            }
        }

        // If new groups were formed and merging happened, print the next iteration
        if (!newGroups.empty() && hasCombination) {
            printTable(newGroups, iteration); 
            iteration++;
        }

        groups = newGroups; // Move to the next stage of simplification
    } while (hasCombination);

    return primeImplicants;
}

// Converts the binary representation to a Boolean algebra expression
string binaryToBoolean(const string& binary, int numBits) {
    string result = "";
    
    for (int i = 0; i < binary.size(); i++) {
        if (binary[i] == '1') {
            // Add the variable
            result += char('A' + i);
        } else if (binary[i] == '0') {
            // Add the variable with the complement
            result += char('A' + i);
            result += '\'';
        }
        // Skip '-' as they don't matter
    }
    
    return result.empty() ? "1" : result;  // Return "1" for an empty result (all don't cares)
}


// Prints the prime implicants in a Boolean algebra format
void printPrimeImplicantsBoolean(const vector<pair<string, vector<int>>>& primeImplicants, int numBits) {
    cout << "\nPrime Implicants (Boolean Expression):\n";
    
    string expression = "";
    for (int i = 0; i < primeImplicants.size(); i++) {
        // Convert binary to a Boolean term
        string term = binaryToBoolean(primeImplicants[i].first, numBits);
        
        // Add to the expression
        expression += term;
        
        // Add + between the terms
        if (i < primeImplicants.size() - 1) {
            expression += " + ";
        }
    }
    
    cout << expression << endl;
}

// Find essential prime implicants and perform chart reduction
vector<pair<string, vector<int>>> findEssentialPrimeImplicants(const vector<pair<string, vector<int>>>& primeImplicants, const vector<int>& minterms, int numBits) {
    vector<pair<string, vector<int>>> essentialPIs;
    unordered_set<int> coveredMinterms;
    
    // Create the coverage map: which PIs cover which minterms
    unordered_map<int, vector<int>> mintermCoverage;
    
    // Iterate through all prime implicants and minterms
    for (int m : minterms) {
        mintermCoverage[m] = vector<int>();
    }
    
    for (int i = 0; i < primeImplicants.size(); i++) {
        for (int m : primeImplicants[i].second) {
            // Step 1: Only consider minterms (disregard the don't cares)
            if (find(minterms.begin(), minterms.end(), m) != minterms.end()) {
                mintermCoverage[m].push_back(i);
            }
        }
    }
    
    cout << "\nMinterm Coverage Analysis:" << endl;
    cout << "------------------------" << endl;
    
    // Step 2: Find essential prime implicants
    bool foundEssential = false;
    int iteration = 1;
    
    do {
        foundEssential = false;
        vector<int> essentialPIIndices;
        
        cout << "\nIteration " << iteration << ":" << endl;
        
        // Check for essential prime implicants
        for (const auto& entry : mintermCoverage) {
            int minterm = entry.first;
            const vector<int>& coveringPIs = entry.second;
            
            if (coveringPIs.size() == 1 && coveredMinterms.find(minterm) == coveredMinterms.end()) {
                int piIndex = coveringPIs[0];
                
                // Format the PI for display
                string booleanPI = binaryToBoolean(primeImplicants[piIndex].first, numBits);
                string mintermList;
                for (size_t i = 0; i < primeImplicants[piIndex].second.size(); i++) {
                    mintermList += to_string(primeImplicants[piIndex].second[i]);
                    if (i < primeImplicants[piIndex].second.size() - 1) mintermList += ", ";
                }
                
                cout << "  Minterm " << minterm << " is uniquely covered by PI: " << booleanPI 
                     << " (covers minterms: " << mintermList << ")" << endl;
                
                // Check if this PI is already selected
                if (find(essentialPIIndices.begin(), essentialPIIndices.end(), piIndex) == essentialPIIndices.end()) {
                    essentialPIIndices.push_back(piIndex);
                    foundEssential = true;
                }
            }
        }
        
        // Process the essential PIs found in this iteration
        if (foundEssential) {
            for (int piIndex : essentialPIIndices) {
                // Add to essential PI list if not already there
                if (find_if(essentialPIs.begin(), essentialPIs.end(), 
                      [&](const pair<string, vector<int>>& pi) { 
                          return pi.first == primeImplicants[piIndex].first; 
                      }) == essentialPIs.end()) {
                    
                    essentialPIs.push_back(primeImplicants[piIndex]);
                    
                    // Mark all minterms covered by this PI
                    for (int m : primeImplicants[piIndex].second) {
                        if (find(minterms.begin(), minterms.end(), m) != minterms.end()) {
                            coveredMinterms.insert(m);
                        }
                    }
                }
            }
            
            // Print summary of covered minterms
            cout << "  Minterms covered so far: ";
            for (int m : coveredMinterms) {
                cout << m << " ";
            }
            cout << endl;
            
            // Update the coverage map by removing already covered minterms
            auto it = mintermCoverage.begin();
            while (it != mintermCoverage.end()) {
                if (coveredMinterms.find(it->first) != coveredMinterms.end()) {
                    it = mintermCoverage.erase(it);
                } else {
                    ++it;
                }
            }
        }
        
        iteration++;
    } while (foundEssential && !mintermCoverage.empty());
    
    // Step 3: If there are still uncovered minterms, perform additional selection
    if (!mintermCoverage.empty()) {
        cout << "\nRemaining uncovered minterms: ";
        for (const auto& entry : mintermCoverage) {
            cout << entry.first << " ";
        }
        cout << endl;
        
        // For simplicity, just select remaining PIs that cover most uncovered minterms
        while (!mintermCoverage.empty()) {
            // Find PI that covers most uncovered minterms
            int bestPIIndex = -1;
            int maxCoverage = 0;
            
            for (size_t i = 0; i < primeImplicants.size(); i++) {
                // Skip PIs already in essentialPIs
                if (find_if(essentialPIs.begin(), essentialPIs.end(), 
                      [&](const pair<string, vector<int>>& pi) { 
                          return pi.first == primeImplicants[i].first; 
                      }) != essentialPIs.end()) {
                    continue;
                }
                
                // Count how many uncovered minterms this PI covers
                int coverage = 0;
                for (int m : primeImplicants[i].second) {
                    if (mintermCoverage.find(m) != mintermCoverage.end()) {
                        coverage++;
                    }
                }
                
                if (coverage > maxCoverage) {
                    maxCoverage = coverage;
                    bestPIIndex = i;
                }
            }
            
            if (bestPIIndex == -1 || maxCoverage == 0) break;
            
            // Format the PI for display
            string booleanPI = binaryToBoolean(primeImplicants[bestPIIndex].first, numBits);
            string mintermList;
            for (size_t i = 0; i < primeImplicants[bestPIIndex].second.size(); i++) {
                mintermList += to_string(primeImplicants[bestPIIndex].second[i]);
                if (i < primeImplicants[bestPIIndex].second.size() - 1) mintermList += ", ";
            }
            
            cout << "Selected additional PI: " << booleanPI << " (covers minterms: " << mintermList << ")" << endl;
            
            // Add this PI to the solution
            essentialPIs.push_back(primeImplicants[bestPIIndex]);
            
            // Mark all minterms covered by this PI
            for (int m : primeImplicants[bestPIIndex].second) {
                if (mintermCoverage.find(m) != mintermCoverage.end()) {
                    mintermCoverage.erase(m);
                }
            }
        }
    }
    
    return essentialPIs;
}

// Function to complement a boolean minterm expression to a maxterm expression
string complementExpression(const string& expression) {
    string result = "";
    
    // Split by +
    vector<string> terms;
    stringstream ss(expression);
    string term;
    while (getline(ss, term, '+')) {
        // Remove leading/trailing spaces
        term.erase(0, term.find_first_not_of(" "));
        term.erase(term.find_last_not_of(" ") + 1);
        terms.push_back(term);
    }
    
    // For each term (product), create a sum term
    for (size_t i = 0; i < terms.size(); i++) {
        result += "(";
        string productTerm = terms[i];
        string sumTerm = "";
        
        // Process each variable in the product term
        for (size_t j = 0; j < productTerm.length(); j++) {
            if (isalpha(productTerm[j])) {
                char var = productTerm[j];
                bool complemented = (j+1 < productTerm.length() && productTerm[j+1] == '\'');
                
                if (!sumTerm.empty()) {
                    sumTerm += " + ";
                }
                
                // If variable was NOT complemented, it becomes complemented in the sum term
                // If it WAS complemented, the complement is removed
                sumTerm += var;
                if (!complemented) {
                    sumTerm += '\'';
                }
                
                // Skip the complement symbol if present
                if (complemented) j++;
            }
        }
        
        result += sumTerm + ")";
        if (i < terms.size() - 1) {
            result += " * ";
        }
    }
    
    return result;
}

// Prints the final minimized boolean expression
void printMinimizedExpression(const vector<pair<string, vector<int>>>& essentialPIs, int numBits, bool isMaxterm) {
    cout << "\nMinimized Boolean Expression:\n";
    
    string expression = "";
    for (int i = 0; i < essentialPIs.size(); i++) {
        // Convert binary to a Boolean term
        string term = binaryToBoolean(essentialPIs[i].first, numBits);
        
        // Add to the expression
        expression += term;
        
        // Add + between the terms
        if (i < essentialPIs.size() - 1) {
            expression += " + ";
        }
    }
    
    // If this is a maxterm problem, complement the expression
    if (isMaxterm) {
        expression = complementExpression(expression);
    }
    
    cout << (isMaxterm ? "Maxterm expression: " : "") << expression << endl;
}

//Generate the Verilog module for the function using Verilog Primitives based on the boolean expression
void generateVerilog(const vector<pair<string, vector<int>>>& finalImplicants, int numVars, bool isMaxterm) {
    vector<char> varNames = { 'A', 'B', 'C', 'D', 'E', 'F', 'G','H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T' }; // Supports up to 20 variables

    cout << "\n======= Verilog Module =======\n";
    cout << "module simplified_function (\n";
    for (int i = 0; i < numVars; ++i) {
        cout << "    input " << varNames[i] << ",\n";
    }
    cout << "    output F\n);\n\n";

    if (isMaxterm) {
        // For maxterms, we'll need a more complex structure based on the complemented expression
        cout << "    // Note: Implementation for maxterms requires additional logic based on De Morgan's Law\n";
        cout << "    // This would be based on the complemented expression shown above\n\n";
    }

    for (int i = 0; i < numVars; ++i) {
        bool needNot = false;
        for (const auto& pair : finalImplicants) {
            const string& term = pair.first;
            if (term[i] == '0') {
                needNot = true;
                break;
            }
        }
        if (needNot) {
            cout << "    wire " << varNames[i] << "_not;\n";
            cout << "    not (" << varNames[i] << "_not, " << varNames[i] << ");\n";
        }
    }

    cout << endl;
    vector<string> andTerms;
    int andCount = 0;
    for (const auto& pair : finalImplicants) {
        const string& term = pair.first;
        string andWire = "pi" + to_string(andCount++);
        andTerms.push_back(andWire);

        vector<string> inputs;
        for (int i = 0; i < numVars; ++i) {
            if (term[i] == '1') inputs.push_back(string(1, varNames[i]));
            else if (term[i] == '0') inputs.push_back(string(1, varNames[i]) + "_not");
        }

        cout << "    wire " << andWire << ";\n";
        cout << "    and (" << andWire;
        for (const string& in : inputs) cout << ", " << in;
        cout << ");\n";
    }

    cout << endl;
    
    if (isMaxterm) {
        cout << "    // For maxterm implementation, we would use NOR gates instead of OR\n";
        cout << "    // or implement the complemented expression directly\n";
    }
    
    cout << "    or (F";
    for (const string& andTerm : andTerms) cout << ", " << andTerm;
    cout << ");\n";

    cout << "endmodule\n";
}

int main() {
    string filename;
    cout << "Enter filename in the following format (tests/TestCase.txt):\n";
    cin >> filename;

    vector<int> minterms, dontcares;
    int numBits;
    bool isMaxterm = false;  // To track if we're dealing with maxterms
    
    filereader(filename, minterms, dontcares, numBits, isMaxterm);
    
    if (isMaxterm) {
        cout << "\nDetected maxterm notation. Will solve using minterms and then complement the final expression.\n";
    }

    vector<pair<string, vector<int>>> primeImplicants = quineMcCluskey(minterms, dontcares, numBits);
    printPIChart(primeImplicants, minterms, numBits);
    
    // Print all prime implicants in Boolean form
    cout << "\n======= All Prime Implicants =======" << endl;
    printPrimeImplicantsBoolean(primeImplicants, numBits);
    
    // Find essential prime implicants and perform chart reduction
    cout << "\n======= Simplifying Prime Implicant Chart =======" << endl;
    vector<pair<string, vector<int>>> essentialPIs = findEssentialPrimeImplicants(primeImplicants, minterms, numBits);
    
    // Print the final minimized expression
    cout << "\n======= Final Result =======" << endl;
    printMinimizedExpression(essentialPIs, numBits, isMaxterm);

    // Generate Verilog code
    generateVerilog(essentialPIs, numBits, isMaxterm);
    
    return 0;
}