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
        system("rm temp.cpp"); // Remove the temporary file after processing
        inputStream.close();
        outputStream.close();
    }

private:
    void expandHeader() {
        inputStream.clear(); // what does this do
        inputStream.seekg(0, std::ios::beg); // Reset the input stream to the beginning
        std::ofstream tempOutputStream("temp.cpp");
        if (!tempOutputStream.is_open()) {
            throw std::runtime_error("Failed to open temporary output file.");
        }
        tempOutputStream.clear(); // Clear any error flags on the temporary output stream
        tempOutputStream.seekp(0, std::ios::beg); // Reset the output
        std::string line;
        while (getline(inputStream, line)) {
            if (line.find("#include") != std::string::npos) {
                if(line.find("<") == std::string::npos){
                    std::string headerFile = line.substr(line.find("\"") + 1, line.find("\"", line.find("\"") + 1) - line.find("\"") - 1);
                    std::ifstream headerStream(headerFile);
                    if (!headerStream.is_open()) {
                        throw std::runtime_error("Failed to open header file: " + headerFile);
                    }
                    tempOutputStream<< headerStream.rdbuf(); // Copy the contents of the header file to the output stream
                    headerStream.close();
                    continue; // Skip to the next line after processing the header file
                }
                std::string headerFile = line.substr(line.find("<") + 1, line.find(">") - line.find("<") - 1);

                std::cout<<"name of header file: "<<headerFile<<std::endl;
                std::ifstream headerStream(headerFile);
                if (!headerStream.is_open()) {
                    throw std::runtime_error("Failed to open header file: " + headerFile);
                }
                tempOutputStream<< headerStream.rdbuf(); // Copy the contents of the header file to the output stream
                headerStream.close();
            }
            else {
                tempOutputStream << line << "\n"; // Write the line to the output stream if it's not an include directive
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
                outputStream << "\n"; // Write the processed line to the output stream
                isSingleLineCommentActive = false; // Reset single-line comment flag for the next line
          }
    }
};

#endif // PREPROCESSING_HPP