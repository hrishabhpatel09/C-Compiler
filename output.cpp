#ifndef PREPROCESSING_HPP
#define PREPROCESSING_HPP

#include <string>
#include <fstream>
#include <iostream>
#include <cstdlib> 
#include <regex>

class Preprocessor {
    std::ifstream inputStream;
    std::ofstream outputStream;
    bool isMultilineCommentActive = false;
    bool isSingleLineCommentActive = false;
public:
    Preprocessor(std::string inputFile, std::string outputFile) {
        this->inputStream.open(inputFile);
        this->outputStream.open(outputFile);
    }

    void preprocess(){
        if (!inputStream.is_open() || !outputStream.is_open()) {
            throw std::runtime_error("Failed to open input or output file.");
        }
        expandHeader();
        removeComments();
        system("rm temp.cpp"); 
        inputStream.close();
        outputStream.close();
    }

private:
    void expandHeader() {
        inputStream.clear(); 
        inputStream.seekg(0, std::ios::beg); 
        std::ofstream tempOutputStream("temp.cpp");
        if (!tempOutputStream.is_open()) {
            throw std::runtime_error("Failed to open temporary output file.");
        }
        tempOutputStream.clear(); 
        tempOutputStream.seekp(0, std::ios::beg); 
        std::string line;
        while (getline(inputStream, line)) {
            if (line.find("#include") != std::string::npos) {
                if(line.find("<") == std::string::npos){
                    std::string headerFile = line.substr(line.find("\"") + 1, line.find("\"", line.find("\"") + 1) - line.find("\"") - 1);
                    std::ifstream headerStream(headerFile);
                    if (!headerStream.is_open()) {
                        throw std::runtime_error("Failed to open header file: " + headerFile);
                    }
                    tempOutputStream<< headerStream.rdbuf(); 
                    headerStream.close();
                    continue; 
                }
                std::string headerFile = line.substr(line.find("<") + 1, line.find(">") - line.find("<") - 1);

                std::cout<<"name of header file: "<<headerFile<<std::endl;
                std::ifstream headerStream(headerFile);
                if (!headerStream.is_open()) {
                    throw std::runtime_error("Failed to open header file: " + headerFile);
                }
                tempOutputStream<< headerStream.rdbuf(); 
                headerStream.close();
            }
            else {
                tempOutputStream << line << "\n"; 
            }
        }
    }
    void removeComments(const std::string& tempFile = "temp.cpp") {
        std::string line;
        std::ifstream tempInputStream(tempFile);
        if (!tempInputStream.is_open()) {
            throw std::runtime_error("Failed to open temporary input file.");
        }
        while (getline(tempInputStream, line)) {
                for(int i=0;i<line.length();i++){
                    if(line[i]=='/' && i+1<line.length() && line[i+1]=='/'){
                        isSingleLineCommentActive = true;
                        break;
                    }
                    if(line[i]=='/' && i+1<line.length() && line[i+1]=='*'){
                        isMultilineCommentActive = true;
                    }
                    else if(isMultilineCommentActive && line[i]=='*' && i+1<line.length() && line[i+1]=='/'){
                        isMultilineCommentActive = false;
                        i = i+2;
                    }
                    else if(!isMultilineCommentActive){
                        outputStream << line[i];
                    }
                }
                outputStream << "\n"; 
                isSingleLineCommentActive = false; 
          }
    }
};

#endif 
int main(){
    int x = 10; 
    

    return 0;
}
