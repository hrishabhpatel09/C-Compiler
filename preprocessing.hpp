#ifndef PREPROCESSING_HPP
#define PREPROCESSING_HPP

#include <string>
#include <fstream>

class Preprocessor {
    std::ifstream inputStream;
    std::ofstream outputStream;
    bool isMultilineCommentActive = false;
public:
    Preprocessor(std::string inputFile, std::string outputFile) {
        this->inputStream.open(inputFile);
        this->outputStream.open(outputFile);
    }

public:
    void removeComments() {
        std::string line;
        while (getline(inputStream, line)) {
            size_t pos = line.find("//");
            if (pos != std::string::npos) {
                line.erase(pos);
            }
            else{
                for(int i=0;i<line.length();i++){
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
            }
            outputStream << "\n";
        }
    }
};

#endif // PREPROCESSING_HPP