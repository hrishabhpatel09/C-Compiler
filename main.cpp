#include "./preprocessing.hpp"
using namespace std;

int main(){
    Preprocessor preprocessor("input.cpp", "output.cpp");
    preprocessor.preprocess();
    return 0;
}
