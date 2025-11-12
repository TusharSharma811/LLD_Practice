#include<iostream>
#include<fstream>
#include<string>
#include<map>
using namespace std ;

int main(){
    string filePath ;
    cout << "Enter JSON file path: ";
    cin >> filePath ;
    ifstream jsonFile(filePath);
    if (!jsonFile.is_open()) {
        cerr << "Error opening file: " << filePath << endl;
        return 1;
    }
    string line;
    cout << "Contents of the JSON file:\n";
    while (getline(jsonFile, line)) {
        cout << line << endl;
        

    }
    jsonFile.close();
    return 0 ;
}