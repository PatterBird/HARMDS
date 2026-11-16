#pragma once //prevents compiler frm using same head in a single file
// windows 19 and on
#ifndef PERSIST_H
#define PERSIST_H

 //assuming we have admin privilges

class Persistence { // class defifning differnt peristence funcsions within persistene class
private:
    HKEY root_key; //
    std::wstring subKey_path; // path of the actual key
    std::nullptr_t secondary_path; // path of the 
    HKEY activeHandle; // checks if we are actively handling key values  

public:
    // Constructor & Destructor 
    Persistence(HKEY root, const std::wstring& path); //starts the constructor
    ~Persistence(); //closes the actual function

    
    bool keyExists(); // checking if our key exists
    bool createKeyIfMissing(); // creates key if missing
    bool setStringValue(const std::wstring& valueName, const std::wstring& data); //makes the actual value string
    bool ensurePersistence(const std::wstring& valueName, const std::wstring& expectedData); //ensues persistence with the 
        // ensures persistence within the actual
    
    static bool pathExists(const std::wstring& filePath); // checks if the path for the 
    static bool createDirectoryIfMissing(const std::wstring& dirPath);
        // creates the path 
};


#endif // PERSISTENCE_H