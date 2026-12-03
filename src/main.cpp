#include "Day1.hpp"

int main() {
    
    
    const char *filename = DATA_DIR "/Day1.txt";
    std::vector<int> numbers = txt_to_int_array(filename);
    std::cout << "ID: " << findID(numbers) << std::endl;
    return 0;
}