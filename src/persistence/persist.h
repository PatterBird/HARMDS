#pragma once //prevents compiler frm using same head in a single file
// windows 19 and on
#ifndef PERSIST_H
#define PERSIST_H


#include <windows.h>
#include <string>
 //assuming we have admin privilges

class Persistence { // class defifning differnt peristence funcsions within persistene class
private:
    HKEY root_key; // the HIVE harmds is going to modify/ point to (put in constructor)
    std::wstring subKey_path; // path of the actual key (//Software/App)
    std::wstring secondary_path;  // path of the second place where we want the key/or application
    HKEY activeHandle = nullptr; // holds open the handle after RegOpenKeyExW/RegCreateKeyExW succeeds

public:
    // Constructor & Destructor 
    Persistence(HKEY root, const std::wstring& path); //starts the constructor
    ~Persistence(); //closes the actual function

    
    bool keyExists(); // checking if our key exists
    bool createKeyIfMissing(); // creates key if missing
    bool setStringValue(const std::wstring& valueName, const std::wstring& data); //makes the actual value string if kjey doesnt exist
    bool ensurePersistence(const std::wstring& valueName, const std::wstring& expectedData); //ensues persistence with the 
        // ensures persistence within the actual
    
        // these dont need active handling or a root key
    static bool pathExists(const std::wstring& filePath); // checks if the path for the 
    static bool createDirectoryIfMissing(const std::wstring& dirPath);
    static bool copyToBackup(const std::wstring& sourcePath, const std::wstring& backupDir);   // creates the path 
};


#endif // PERSISTENCE_H